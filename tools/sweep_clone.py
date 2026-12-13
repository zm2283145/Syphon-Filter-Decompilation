"""Port matched donor C onto SF1 retail slots with the same normalized shape.

Probe-only discovery for the bulk sweep. A donor body (SF1, SF2 or SF3 source
that already compiles to exact bytes in its own executable) is recompiled with
the SF1 header and pinned toolchain. Relocated instruction fields are masked,
every other word must equal the SF1 retail slot, and each relocated symbol is
bound to the single SF1 address the retail bytes reference. Consistent results
are re-verified by tools/probe_matching.py with an ordinary full link. Nothing
here edits source, configuration or progress; outputs stay in ignored local/.
Run on Linux/WSL.
"""
from pathlib import Path
import argparse, hashlib, json, re, struct, subprocess, sys, tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from organize_xport import functions  # noqa: E402
from matching_config import read_config  # noqa: E402

GP_REGISTER = 28
R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16 = 2, 4, 5, 6, 7
WIDTH = {0x20: 1, 0x24: 1, 0x28: 1, 0x21: 2, 0x25: 2, 0x29: 2}
PROFILES = [(compiler, [], asflags) for compiler in ('gcc-2.7.2-psx', 'gcc-2.7.2-cdk')
            for asflags in ([], ['--dont-force-G0'], ['-G8', '--dont-force-G0'], ['--expand-div'])]


def sext16(value):
    return value - 0x10000 if value & 0x8000 else value


def load_exe(path):
    data = Path(path).read_bytes()
    return dict(data=data, load=struct.unpack_from('<I', data, 0x18)[0])


def slice_exe(image, address, size):
    offset = address - image['load'] + 0x800
    return image['data'][offset:offset + size]


def read_object(path):
    """Minimal ELF32 little-endian REL reader: sections, symbols, .rel.* entries."""
    data = Path(path).read_bytes()
    shoff, = struct.unpack_from('<I', data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 0x2E)
    sections = []
    for i in range(shnum):
        name, kind, flags, _, offset, size, link, info, _, entsize = struct.unpack_from('<10I', data, shoff + i * shentsize)
        sections.append(dict(name_offset=name, type=kind, flags=flags, offset=offset, size=size, link=link, info=info, entsize=entsize))
    strtab = sections[shstrndx]
    for s in sections:
        start = strtab['offset'] + s['name_offset']
        s['name'] = data[start:data.index(b'\0', start)].decode()
    symtab = next(s for s in sections if s['type'] == 2)
    names = sections[symtab['link']]
    symbols = []
    for i in range(symtab['size'] // 16):
        name, value, size, info, _, shndx = struct.unpack_from('<IIIBBH', data, symtab['offset'] + i * 16)
        start = names['offset'] + name
        symbols.append(dict(name=data[start:data.index(b'\0', start)].decode(), value=value, size=size,
                            bind=info >> 4, type=info & 15, shndx=shndx))
    relocations = {}
    for s in sections:
        if s['type'] == 9:
            rows = []
            for i in range(s['size'] // 8):
                offset, info = struct.unpack_from('<II', data, s['offset'] + i * 8)
                rows.append(dict(offset=offset, type=info & 255, symbol=symbols[info >> 8]))
            relocations[sections[s['info']]['name']] = rows
    return dict(data=data, sections=sections, symbols=symbols, relocations=relocations)


def section_bytes(obj, name):
    section = next((s for s in obj['sections'] if s['name'] == name), None)
    return b'' if section is None or section['type'] == 8 else obj['data'][section['offset']:section['offset'] + section['size']]


def bind(obj, function, target, address, gp):
    """Return (bindings, rodata_base, problems) after comparing masked words."""
    text = section_bytes(obj, '.text')
    symbol = next((s for s in obj['symbols'] if s['name'] == function and s['type'] == 2), None)
    if symbol is None:
        return None, None, ['function symbol missing']
    start, size = symbol['value'], symbol['size'] or len(text) - symbol['value']
    code = text[start:start + size]
    if len(code) != len(target):
        return None, None, [f'size {len(code)} != {len(target)}']
    word = lambda blob, offset: struct.unpack_from('<I', blob, offset)[0]
    masks, bindings, problems, rodata_base = {}, {}, [], None
    pending_hi = {}

    def record(sym, value, width):
        nonlocal rodata_base
        if sym['bind'] == 0 and sym['type'] == 3:
            section = obj['sections'][sym['shndx']]['name'] if sym['shndx'] < len(obj['sections']) else ''
            if section == '.text':
                # Local jump/label inside this object: must land at the same function-relative place.
                if value != address - start:
                    problems.append('local text target differs')
                return
            if section in ('.rodata', '.rdata'):
                if rodata_base not in (None, value):
                    problems.append('inconsistent rodata base')
                rodata_base = value
            else:
                problems.append('local data ' + section)
            return
        if sym['bind'] == 0:
            problems.append('local symbol ' + sym['name'])
            return
        old = bindings.get(sym['name'])
        if old and old[0] != value:
            problems.append('inconsistent ' + sym['name'])
        bindings[sym['name']] = (value, min(width, old[1]) if old else width, sym['type'] == 2 or width == 0)

    for rel in obj['relocations'].get('.text', []):
        offset = rel['offset'] - start
        if not 0 <= offset < size:
            continue
        ow, tw = word(code, offset), word(target, offset)
        kind, sym = rel['type'], rel['symbol']
        opcode = ow >> 26
        if kind == R_MIPS_26:
            masks[offset] = 0xFC000000
            destination = ((address + offset + 4) & 0xF0000000) | ((tw & 0x3FFFFFF) << 2)
            record(sym, destination - ((ow & 0x3FFFFFF) << 2), 0)
        elif kind == R_MIPS_HI16:
            masks[offset] = 0xFFFF0000
            pending_hi.setdefault(sym['name'], []).append((tw & 0xFFFF, ow & 0xFFFF))
        elif kind == R_MIPS_LO16:
            masks[offset] = 0xFFFF0000
            his = pending_hi.get(sym['name'])
            if not his:
                problems.append('unpaired LO16 ' + sym['name'])
                continue
            thi, ohi = his[-1]
            value = ((thi << 16) + sext16(tw & 0xFFFF)) - ((ohi << 16) + sext16(ow & 0xFFFF))
            record(sym, value & 0xFFFFFFFF, WIDTH.get(opcode, 4 if opcode in (0x23, 0x2B) else 1))
        elif kind == R_MIPS_GPREL16:
            masks[offset] = 0xFFFF0000
            value = gp + sext16(tw & 0xFFFF) - sext16(ow & 0xFFFF)
            record(sym, value & 0xFFFFFFFF, WIDTH.get(opcode, 4 if opcode in (0x23, 0x2B) else 1))
        else:
            problems.append(f'relocation type {kind}')
    for offset in range(0, size, 4):
        mask = masks.get(offset, 0xFFFFFFFF)
        if word(code, offset) & mask != word(target, offset) & mask:
            problems.append(f'word +0x{offset:X} differs')
            break
    for name in obj['relocations']:
        if name not in ('.text', '.pdr'):
            problems.append('relocations in ' + name)
    for s in obj['sections']:
        if s['size'] and s['flags'] & 2 and s['flags'] & 1:
            problems.append('writable data section ' + s['name'])
    return bindings, rodata_base, problems


PREAMBLE_STATEMENT = re.compile(r'(?:extern|typedef|struct|union|enum)\b')


def split_preamble(text, name):
    """Return the named body plus file-scope declarations as block-scope text."""
    found = functions(text)
    target = next((f for f in found if f['name'] == name), None)
    if target is None:
        raise ValueError('donor body not found: ' + name)
    rest = text
    for f in sorted(found, key=lambda f: -f['start']):
        rest = rest[:f['start']] + rest[f['end']:]
    rest = re.sub(r'/\*.*?\*/', ' ', rest, flags=re.S)
    rest = re.sub(r'//[^\n]*', ' ', rest)
    defines, statements = [], []
    lines = []
    for line in rest.split('\n'):
        if line.lstrip().startswith('#'):
            if re.match(r'\s*#\s*(define|undef)\b', line):
                defines.append(line.strip())
            continue
        lines.append(line)
    depth, current = 0, ''
    for ch in '\n'.join(lines):
        current += ch
        depth += ch == '{'
        depth -= ch == '}'
        if ch == ';' and depth == 0:
            statement = ' '.join(current.split())
            if PREAMBLE_STATEMENT.match(statement) or re.match(r'[A-Za-z_][\w\s\*]*\(', statement):
                if not PREAMBLE_STATEMENT.match(statement):
                    statement = 'extern ' + statement
                statements.append(statement)
            current = ''
    return text[target['start']:target['end']], defines, statements


def compose(body, defines, statements, old, new):
    """Insert block-scope declarations after the opening brace; rename the function."""
    body = re.sub(r'\b' + re.escape(old) + r'\b', new, body)
    brace = body.index('{')
    inner = ''.join('\n' + d for d in defines) + ''.join('\n    ' + s for s in statements)
    return body[:brace + 1] + inner + body[brace + 1:]


def alias_conflicts(source, log):
    """GCC 2.7 reports conflicting block externs; alias each through __asm__."""
    changed = False
    for name in sorted(set(re.findall(r"conflicting types for `(\w+)'", log))):
        local = name + '_l'
        pattern = re.compile(r'(extern[^;{}]*?)\b' + re.escape(name) + r'\b([^;{}]*);')
        match = pattern.search(source)
        if not match or '__asm__' in match.group(0):
            continue
        replacement = match.group(1) + local + match.group(2) + f' __asm__("{name}");'
        source = source[:match.start()] + replacement + source[match.end():]
        tail_start = match.start() + len(replacement)
        source = source[:tail_start] + re.sub(r'(?<![\w"])' + re.escape(name) + r'\b', local, source[tail_start:])
        changed = True
    return source, changed


class Toolchain:
    def __init__(self, root, config, workdir):
        self.root, self.config, self.work = root, config, Path(workdir)
        self.flags = config['compiler_flags']
        self.version = config['assembler_version']
        self.defines = ['-DSF_PS1_MATCHING'] + ['-D' + d for d in config.get('preprocessor_defines', [])]

    def compile(self, source, profile, function, donor_tree=None):
        compiler, extra, asflags = profile
        stem = self.work / (function + '-' + '_'.join([compiler[-3:], *extra, *asflags]).replace('-', ''))
        c, i, s, o = [stem.with_suffix(x) for x in ('.c', '.i', '.s', '.o')]
        tree = Path(donor_tree) if donor_tree else self.root
        c.write_text(source + '\n' if donor_tree else '#include "sf/recovered.h"\n' + source + '\n')
        run = lambda cmd, **kw: subprocess.run(cmd, cwd=self.root, capture_output=True, text=True, **kw)
        r = run(['cpp', '-P', *self.defines, '-nostdinc', '-I' + str(tree / 'tools/ps1_compat'),
                 '-I' + str(tree / 'include'), '-I' + str(self.root / 'tools/ps1_compat'), str(c), '-o', str(i)])
        if r.returncode:
            return None, 'cpp: ' + r.stderr
        r = run([str(self.root / 'local/toolchain' / compiler / 'cc1'), *self.flags, *extra, str(i), '-o', str(s)])
        if r.returncode or not s.is_file():
            return None, r.stderr
        with s.open('rb') as handle:
            r = subprocess.run([sys.executable, str(self.root / 'tools/maspsx_adapter.py'), '--aspsx-version=' + self.version,
                                '--run-assembler', *asflags, '-o', str(o)], cwd=self.root, stdin=handle, capture_output=True, text=True)
        if r.returncode:
            return None, 'as: ' + r.stderr
        return o, ''


def known_names(config, inventory):
    by_address, by_name = {}, {}
    for group in ('functions', 'external_functions', 'global_symbols'):
        for entry in config.get(group, []):
            address = int(entry['address'], 16)
            by_address.setdefault(address, entry['name'])
            by_name.setdefault(entry['name'], address)
    for entry in inventory['entries']:
        address = int(entry['address'], 16)
        if not re.match(r'(sub|unidentified_code)_', entry['name']):
            by_address.setdefault(address, entry['name'])
            by_name.setdefault(entry['name'], address)
    return by_address, by_name


def port(job, toolchain, image, names, profiles):
    """Try one donor body on one SF1 slot; return a result row."""
    by_address, by_name = names
    text = Path(job['donor_file']).read_text(encoding='utf-8')
    body, defines, statements = split_preamble(text, job['donor_name'])
    if job.get('donor_game') == 'sf1':
        defines, statements = [], []  # The SF1 matcher already compiles these bodies alone.
    sf1_name = job['sf1_name']
    if re.match(r'(sub|unidentified_code)_', sf1_name) and job['donor_name'] not in by_name:
        sf1_name = job['donor_name']
    target = slice_exe(image, job['address'], job['size'])
    variants = [('sf1-header', compose(body, defines, statements, job['donor_name'], sf1_name), None)]
    if job.get('donor_tree'):
        variants.append(('donor-header', re.sub(r'\b' + re.escape(job['donor_name']) + r'\b', sf1_name, text), job['donor_tree']))
    attempts = []
    for variant, source, tree in variants:
      for profile in profiles:
        for _ in range(4):
            obj, log = toolchain.compile(source, profile, sf1_name, tree)
            if obj:
                break
            source, changed = alias_conflicts(source, log)
            if not changed:
                break
        label = f"{variant}:{profile[0][-3:]}{''.join(' ' + f for f in profile[1] + profile[2])}"
        if not obj:
            attempts.append(dict(profile=label, status='compile-error', log=log[-600:]))
            break  # Other profiles share the same front end; a compile error repeats.
        parsed = read_object(obj)
        bindings, rodata_base, problems = bind(parsed, sf1_name, target, job['address'], image['gp'])
        if bindings is None or problems:
            attempts.append(dict(profile=label, status='mismatch', problems=problems[:6]))
            continue
        renames, entries = {}, []
        for name, (value, width, is_function) in sorted(bindings.items()):
            existing = by_address.get(value)
            if existing and existing != name:
                renames[name] = existing
            elif not existing and by_name.get(name, value) != value:
                renames[name] = f'{name}_{value:08X}'
            entries.append(dict(name=renames.get(name, name), address=f'0x{value:08X}', function=bool(is_function), width=width or 4))
        rodata = None
        if rodata_base is not None:
            size = (len(section_bytes(parsed, '.rodata')) + 3) & ~3
            data = slice_exe(image, rodata_base, size)
            rodata = dict(address=f'0x{rodata_base:08X}', size=size, target_sha256=hashlib.sha256(data).hexdigest())
        return dict(job, sf1_name=sf1_name, status='aligned', variant=variant, profile=list(profile), source=source, renames=renames,
                    bindings=entries, rodata=rodata, attempts=attempts)
    return dict(job, sf1_name=sf1_name, status='failed', attempts=attempts, source=variants[0][1])


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('jobs', help='JSON list of {sf1_name,address,size,donor_name,donor_file,donor_profile,donor_tree}')
    parser.add_argument('--out', required=True)
    args = parser.parse_args(argv)
    config = read_config(ROOT / 'config/ps1_matching.json')
    inventory = json.loads((ROOT / config['function_inventory']).read_text())
    image = load_exe(ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40')
    image['gp'] = int(config['global_pointer'], 16)
    names = known_names(config, inventory)
    results = []
    with tempfile.TemporaryDirectory(prefix='sf1-sweep-') as work:
        toolchain = Toolchain(ROOT, config, work)
        for job in json.loads(Path(args.jobs).read_text()):
            job['address'] = int(job['address'], 16) if isinstance(job['address'], str) else job['address']
            donor = tuple(job['donor_profile']) if job.get('donor_profile') else None
            order = ([(donor[0], list(donor[1]), list(donor[2]))] if donor else []) + [p for p in PROFILES if not donor or p != (donor[0], list(donor[1]), list(donor[2]))]
            try:
                row = port(job, toolchain, image, names, order)
            except (ValueError, OSError) as exc:
                row = dict(job, status='error', error=str(exc))
            label = ' '.join([row['variant'], *map(str, row['profile'])]) if row['status'] == 'aligned' else '-'
            print(f"{row['status']:8} {job['sf1_name']} 0x{job['address']:08X} {job['size']} {label}", flush=True)
            results.append(row)
    Path(args.out).write_text(json.dumps(results, indent=1) + '\n')


if __name__ == '__main__':
    main()
