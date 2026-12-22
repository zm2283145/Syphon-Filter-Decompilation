"""Audit and count forced C matches (owner decision 2026-12-13).

A forced match is a byte-exact C row that only matches with a construct that steers the compiler rather than
expressing the original program: register hints, empty asm barriers or keep-lives, shaping/dummy locals,
`volatile` on ordinary variables, duplicate externs/aliases used to steer, hand-computed offset arithmetic or
dummy call arguments. Such rows are allowed as a last resort, but they must say so:

* the ps1_matching.json or overlay_matching.json row carries "forced_match": [construct, ...] using the
  vocabulary below (`block_barrier` is an empty `do { } while (0)`, loop or block used as a scheduling
  barrier), and
* the source has a `FORCED:` comment in or immediately before the function.

This audit validates the field, requires the comment, fails when a row that is not grandfathered uses a
mechanically detectable construct (empty asm statement, register asm hint, `volatile`, empty
`do { } while (0)` or empty `for` loop) without declaring it, and prints clean/forced/asm totals for MAIN and the US 1.0 overlays. Rows credited
before the decision are listed in GRANDFATHERED and are not relabelled here. See docs/BYTEMATCH.md.

C with original inline asm (orchestrator ruling 2026-12-13): C cannot move $sp, so the scratchpad stack switch
(lui at,0x1f80; sw sp,0(at); lui sp,0x1f80; ori sp,sp,0x3e0 ... lui sp,0x1f80; lw sp,0(sp)) was inline asm in the
original. A row may emit exactly those instructions (SF_SPAD_STACK_ENTER/LEAVE/LEAVE_WAIT, or an equivalent template)
when it declares "original_inline_asm": "scratchpad_stack_switch" with "original_inline_asm_ranges":
[["0xSTART", "0xEND"], ...] (retail addresses, end exclusive, inside the row); such rows are counted on their own line
("C original-inline-asm"). Putting the argument moves and the jal inside the asm as well (SF_SPAD_CALL0/CALL1/
CALL0_WAIT) is NOT original inline asm: it is the forced construct scratch_call_asm (forced_match, FORCED: comment,
counted as forced C). Every asm template in the body is checked instruction by instruction against the allowlist of
its declaration. Instruction-emitting inline asm in a row with neither declaration is an error, except in the MAIN
rows listed in config/inline_asm_grandfathered.json (credited before the ruling; not relabelled).

Debug-assert asm (owner ruling 2026-12-13): "original_inline_asm": "debug_assert_asm" allows only the stack-pointer sign test
(bgez/bltz $29 with its unfilled delay-slot nop: SF_SP_TEST_BGEZ/BLTZ) and break words (SF_BREAK or .word of a break
encoding); its ranges must cover exactly those words, and with the retail executable present every word in them is checked.
Load-delay nop (orchestrator ruling 2026-12-13): SF_LOAD_DELAY() outside the grandfathered rows needs the forced kind
load_delay_asm and "load_delay_sites" (one retail address per use; each must be a nop when the retail executable is present).

Pane extent (owner approval 2026-12-15): gte_lzc_asm permits one existing SF_GTE_LZC invocation at
0x80052460 in ParticleRangeMask only. It is counted as forced C and has no effect on the grandfather list.

Variable shifts (owner-approved PS1 SRAV semantics): srav_asm permits SF_SRAV only in the US terrain sorter
sub_800D3100, once at each of its "srav_sites" (0x800D3170 and 0x800D32AC), and in the US object sorter
sub_800CDE88 (SortGs), once at 0x800CDF20 for the fog count. It is counted as forced C.

Usage: python tools/audit_forced_matches.py [--list]
"""
import argparse
import hashlib
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from organize_xport import functions  # noqa: E402
import source_units  # noqa: E402
from overlay_inventory import load_inventory  # noqa: E402

ASM_KEYWORD = r'(?:__asm__|__asm|asm)\s*(?:__volatile__|__volatile|volatile)?'
# An asm statement whose template is one or more string literals that emit no instruction: empty, whitespace,
# \n/\t escapes or assembler comments ("# keep"). With or without volatile (an asm with no outputs is
# implicitly volatile), these are barriers or keep-lives, never original code.
ASM_STATEMENT = re.compile(r'\b' + ASM_KEYWORD + r'\s*\(\s*((?:"(?:[^"\\]|\\.)*"\s*)+)')


def empty_template(literals):
    text = ''.join(re.findall(r'"((?:[^"\\]|\\.)*)"', literals)).replace('\\n', '\n').replace('\\t', ' ')
    return re.sub(r'#[^\n]*', '', text).strip() == ''


class _EmptyAsm:
    """Detector for empty-template asm statements (barriers), plus the SF_PS_BARRIER macro."""
    macro = re.compile(r'\bSF_PS_BARRIER\b')

    def search(self, text):
        if self.macro.search(text):
            return True
        return any(empty_template(m.group(1)) and re.match(r'\s*[:)]', text[m.end():]) for m in ASM_STATEMENT.finditer(text))


VOCABULARY = {'register_hint', 'asm_barrier', 'block_barrier', 'shaping_local', 'volatile', 'duplicate_alias',
              'offset_arithmetic', 'dummy_argument', 'scratch_call_asm', 'spelled_arithmetic', 'dummy_case',
              'load_delay_asm', 'gte_lzc_asm', 'srav_asm', 'inline_nop'}
# Owner-approved PS1 SRAV semantics for negative fog shifts: name -> (address, size, target sha256, sites).
SRAV_ROWS = {
    'sub_800D3100': ('0x800D3100', 1704, '5021f88a097caf910cc1cf8b045abd8a2bc91815ae4f303a299bbc686bfbb9f8',
                     ('0x800D3170', '0x800D32AC')),
    'sub_800CDE88': ('0x800CDE88', 3868, '9f5404521d501b34f5024f9ce82a4672ae20d6701ac1e91fe3ce31c227e859b3',
                     ('0x800CDF20',)),
}
DETECTORS = {
    'asm_barrier': _EmptyAsm(),
    'register_hint': re.compile(r'\bregister\b[^;{}]*\b(?:__asm__|asm)\s*\(\s*"\$'),
    'volatile': re.compile(r'\bvolatile\b'),
    'block_barrier': re.compile(r'\bdo\s*\{\s*\}\s*while\s*\(\s*0\s*\)|\bfor\s*\([^()]*\)\s*;'),
}
# Instruction-emitting inline asm: an asm statement with a non-empty template, or a psx_inline.h macro.
INLINE_ASM = re.compile(r'(?:^|[;{}]|^[ \t]*#[ \t]*define[ \t]+\w+(?:\([^)]*\))?)\s*'
                        r'(?:__asm__|__asm|asm)\s*(?:__volatile__|__volatile|volatile)?\s*\(\s*"[^"]'
                        r'|\bSF_SPAD_[A-Z0-9_]+\s*\(|\bSF_LOAD_DELAY\s*\(|\bSF_GTE_[A-Z0-9_]+\s*\('
                        r'|\bSF_SP_TEST_[A-Z]+\s*\(|\bSF_BREAK\s*\(|\bSF_SRAV\s*\(', re.M)
ASM_TEMPLATE = re.compile(r'(?:__asm__|__asm|asm)\s*(?:__volatile__|__volatile|volatile)?\s*\(\s*((?:"(?:[^"\\]|\\.)*"\s*|#\s*\w+\s*)+)')
SWITCH_INSNS = [r'\.set (?:no)?at', r'lui \$1, ?0x1f80', r'sw \$29, ?0\(\$1\)', r'lui \$29, ?0x1f80',
                r'ori \$29, ?\$29, ?0x3e0', r'lw \$29, ?0\(\$29\)']
# A nop is part of a template only as the load-delay slot after the sp restore or the delay slot after a jal.
NOP_AFTER = re.compile(r'lw \$29, ?0\(\$29\)|jal \S+', re.I)
CALL_INSNS = SWITCH_INSNS + [r'move \$[4-7], ?%\d', r'jal [A-Za-z_][A-Za-z0-9_]*', r'\.set (?:no)?reorder']
SWITCH_MACROS = re.compile(r'SF_SPAD_STACK_(?:ENTER|LEAVE|LEAVE_WAIT)\Z')
CALL_MACROS = re.compile(r'SF_SPAD_(?:STACK_(?:ENTER|LEAVE|LEAVE_WAIT)|CALL0|CALL1|CALL0_WAIT)\Z')
ORIGINAL_INLINE_ASM = {'scratchpad_stack_switch', 'debug_assert_asm'}
# debug_assert_asm (owner ruling 2026-12-13): only the stack-pointer sign test (bgez/bltz $29 + its unfilled delay-slot
# nop) and break words. The ranges hold exactly those words; with the retail executable present they are checked
# word by word.
DEBUG_ASSERT_INSNS = [r'b(?:gez|ltz) \$29, ?(?:%\d+|[A-Za-z_.$][\w.$]*)', r'break(?: (?:0x[0-9a-f]+|\d+)(?:, ?(?:0x[0-9a-f]+|\d+))?)?',
                      r'\.word (?:%\d+|0x[0-9a-f]+|\d+)']
DEBUG_ASSERT_MACROS = re.compile(r'SF_SP_TEST_(?:BGEZ|BLTZ)\Z|SF_BREAK\Z')
SP_BRANCH = re.compile(r'b(?:gez|ltz) \$29\b', re.I)
RETAIL_EXE = ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40'
INLINE_ASM_GRANDFATHERED = frozenset(json.loads((ROOT / 'config/inline_asm_grandfathered.json').read_text())['rows'])
# Credited rows whose bodies already tripped a detector when the forced_match field was introduced.
# They are not relabelled by this audit (owner decision 2026-12-13); see local survey notes in the PR.
COMMENTS = re.compile(r'//[^\n]*|/\*.*?\*/', re.S)
GRANDFATHERED = frozenset(json.loads((ROOT / 'config/forced_match_grandfathered.json').read_text())['rows'])


def detect(body):
    clean = COMMENTS.sub(' ', body)
    return sorted(name for name, rx in DETECTORS.items() if rx.search(clean))


def inline_asm_uses(body):
    clean = COMMENTS.sub(' ', body)
    uses = []
    for m in INLINE_ASM.finditer(clean):
        keyword = re.search(r'(?:__asm__|__asm|asm)\b', m.group(0))
        if keyword and not m.group(0).lstrip(' \t\n;{}').startswith('SF_'):
            template = ASM_TEMPLATE.match(clean, m.start() + keyword.start())
            if template and is_asm_label(clean, template):
                continue  # an asm label on its own line after a multi-line declarator
            statement = ASM_STATEMENT.match(clean, m.start() + keyword.start())
            if statement and empty_template(statement.group(1)):
                continue  # whitespace/comment-only template: an asm_barrier, not instruction-emitting asm
        uses.append(m.group(0).strip(' \t\n;{}'))
    return uses


# An asm label renames a declared object or function (`extern T x_ __asm__("symbol");`, `register T r asm("$16")`):
# it follows a declarator, holds one symbol name and emits no instruction.
ASM_LABEL_NAME = re.compile(r'"[A-Za-z_.$][\w.$]*"\s*')
CONTROL_WORDS = {'if', 'else', 'while', 'for', 'do', 'switch', 'return', 'case', 'default', 'goto'}


def is_asm_label(text, m):
    """True when the asm template match `m` in `text` is an asm label on a declaration rather than an asm statement."""
    if not ASM_LABEL_NAME.fullmatch(m.group(1)) or re.match(r'\s*\)', text[m.end(1):]) is None:
        return False
    prefix = re.split(r'[;{}]', text[:m.start()])[-1]
    # Preprocessor lines (#ifdef, #define ... with continuations) between statements are not part of the declaration.
    prefix = re.sub(r'^[ \t]*#(?:[^\n\\]|\\.|\\\n)*$', ' ', prefix, flags=re.M).strip()
    if not prefix or not re.search(r'[\w\])]\Z', prefix) or ':' in prefix:
        return False
    first = re.match(r'\w+', prefix)
    if first is None or first.group(0) in CONTROL_WORDS:
        return False
    # `extern T f(args) asm("sym")` is a declarator; `g(x) asm(...)` is not a declaration.
    return ')' not in prefix or first.group(0) in {'extern', 'static'}


def asm_instructions(body):
    """Instruction lists of the asm templates written out in the body (macro uses are checked by name).

    Asm labels on declarations (symbol aliases, register variables) are skipped: they emit no instructions."""
    clean = COMMENTS.sub(' ', body)
    out = []
    for m in ASM_TEMPLATE.finditer(clean):
        if is_asm_label(clean, m):
            continue
        parts = re.findall(r'"((?:[^"\\]|\\.)*)"|#\s*(\w+)', m.group(1))
        text = ''.join(lit if lit or not arg else 'sym_' + arg for lit, arg in parts)  # an empty literal emits nothing
        out.append([i.strip() for i in re.split(r'\\n|\\t|;', text) if i.strip()])
    return out


PAL_SWITCHES = {'SF_VERSION_PAL_' + c for c in 'EFGIS'}
RELEASE_TEST = re.compile(r'(?:defined\(SF_VERSION_\w+\)|SF_PAL_VIDEO|[()!&|\s])+\Z')


def select_build(text, switch=None, matching=False):
    """The source text that one build compiles: switch is its SF_VERSION_ name, None for the US build.

    Only conditions made of release tests are resolved. Every other conditional stays as written.
    With matching set, `#ifdef SF_PS1_MATCHING` is resolved too, so code for other compilers is left out."""
    def holds(condition):
        value = re.sub(r'defined\((SF_VERSION_\w+)\)', lambda m: str(m.group(1) == switch), condition)
        value = value.replace('SF_PAL_VIDEO', str(switch in PAL_SWITCHES))
        value = value.replace('&&', ' and ').replace('||', ' or ').replace('!', ' not ')
        return eval(value, {'__builtins__': {}})  # only True, False, and, or, not and parentheses are left
    out, stack = [], []  # stack: [resolved here, this branch is on, an earlier branch was on, outer text is on]
    for line in text.split('\n'):
        m = re.match(r'[ \t]*#[ \t]*(if|ifdef|ifndef|elif|else|endif)\b[ \t]*(.*)', line)
        live = all(s[1] for s in stack)
        word, rest = (m.group(1), re.sub(r'/\*.*?\*/', '', m.group(2)).strip()) if m else (None, '')
        if word == 'if' and RELEASE_TEST.match(rest):
            on = holds(rest)
            stack.append([True, on, on])
        elif matching and word in ('ifdef', 'ifndef') and rest == 'SF_PS1_MATCHING':
            stack.append([True, word == 'ifdef', word == 'ifdef'])
        elif word in ('if', 'ifdef', 'ifndef'):
            if live:
                out.append(line)
            stack.append([False, True, True])
        elif word in ('elif', 'else') and stack and stack[-1][0]:
            top = stack[-1]
            if word == 'elif' and not RELEASE_TEST.match(rest):
                raise ValueError('A release conditional mixes in another test: ' + line.strip())
            top[1] = not top[2] and (word == 'else' or holds(rest))
            top[2] = top[2] or top[1]
        elif word == 'endif' and stack:
            top = stack.pop()
            if not top[0] and all(s[1] for s in stack):
                out.append(line)
        elif live:
            out.append(line)
    return '\n'.join(out)


def check_regional_labels(root, main_bodies, overlay_bodies):
    """Constructs that a release's own source text uses must be declared on its ledger or overlay bank row.

    The approved nops have their own two-way check, check_regional_nops."""
    errors = []
    for version in json.loads((root / 'regional/versions.json').read_text(encoding='utf-8'))['versions']:
        switch, key = version.get('preprocessor_define'), version['version']
        ledger = json.loads((root / 'regional/functions' / (key + '.json')).read_text(encoding='utf-8'))
        rows = [(row, main_bodies.get(row['name'], [])) for row in ledger['functions'] if not row.get('asm_source')]
        for path in sorted((root / 'regional/overlays/banks' / key).glob('*.json')):
            rows += [(entry['function'], overlay_bodies(entry['function']['name']))
                     for entry in json.loads(path.read_text(encoding='utf-8'))['entries']]
        for row, variants in rows:
            found = {c for body, _ in variants for c in detect(select_build(regional_nops(body)[0], switch, matching=True))}
            missing = found - set(row.get('forced_match') or [])
            if missing and row['name'] not in GRANDFATHERED:
                errors.append(f"{key} {row['name']}: uses {sorted(missing)} without a forced_match label")
    return errors


# inline_nop (owner decision 2026-12-22): one bare `__asm__ volatile("nop");` that a single regional build needs. It
# must stand inside `#if defined(SF_VERSION_X)` ... `#endif`, so no other build compiles it, and that build's ledger
# row carries forced_match inline_nop with one inline_nop_sites address per nop.
REGIONAL_BLOCK = re.compile(r'^[ \t]*#[ \t]*if[ \t]+defined\((SF_VERSION_\w+)\)[ \t]*\n((?:(?![ \t]*#).*\n)*?)[ \t]*#[ \t]*endif', re.M)
BARE_NOP = re.compile(r'__asm__ volatile\("nop"\);')


def regional_nops(body):
    """(body without its regional bare nops, {build switch: number of nops}). Any other asm stays for the usual checks."""
    found = {}
    clean = COMMENTS.sub(' ', body)

    def strip(m):
        text, n = BARE_NOP.subn('', m.group(2))
        if n:
            found[m.group(1)] = found.get(m.group(1), 0) + n
        return m.group(0).replace(m.group(2), text) if n else m.group(0)
    clean = REGIONAL_BLOCK.sub(strip, clean)
    return (clean if found else body), found


def check_regional_nops(root, bodies):
    """Match every guarded nop with a labelled regional row, and every label with a guarded nop."""
    errors, rows, credited = [], [], {}
    for version in json.loads((root / 'regional/versions.json').read_text(encoding='utf-8'))['versions']:
        ledger = json.loads((root / 'regional/functions' / (version['version'] + '.json')).read_text(encoding='utf-8'))
        for row in ledger['functions']:
            credited[version.get('preprocessor_define'), row['name']] = row
    for name, variants in bodies.items():
        for body, lead in variants:
            for switch, count in regional_nops(body)[1].items():
                row = credited.get((switch, name))
                if row is None:
                    errors.append(f'{name}: {switch} has a bare nop but no credited row')
                elif 'inline_nop' not in row.get('forced_match', []) or len(row.get('inline_nop_sites', [])) != count:
                    errors.append(f'{name}: {switch} needs forced_match inline_nop and one site per nop')
                if 'FORCED:' not in body and 'FORCED:' not in lead:
                    errors.append(f'{name}: inline_nop without a FORCED: source comment')
    for (switch, name), row in credited.items():
        if 'inline_nop' in row.get('forced_match', []) or 'inline_nop_sites' in row:
            if not any(regional_nops(body)[1].get(switch) for body, _ in bodies.get(name, [])):
                errors.append(f'{name}: {switch} declares inline_nop without a bare nop in its source')
            rows.append((switch, name, row['size']))
    return errors, rows


def check_pane_lzc(row, variants, scope):
    """Only the forced US pane extent helper may use this one four-instruction GTE site."""
    name = row['name']
    required = {'asm_barrier', 'register_hint', 'spelled_arithmetic', 'gte_lzc_asm'}
    if (scope != 'MAIN' or name != 'ParticleRangeMask' or row.get('address') != '0x80052448'
            or row.get('size') != 56 or row.get('gte_lzc_range') != ['0x80052460', '0x80052470']
            or row.get('target_sha256') != '7e00c4388b182f20bd3651d33e56d9c36b62eb1d4b3dcde74f6ae07add4a27e2'
            or not isinstance(row.get('forced_match'), list)
            or sorted(row['forced_match']) != sorted(required)
            or any(k in row for k in ('original_inline_asm', 'original_inline_asm_ranges', 'load_delay_sites', 'inline_helpers'))):
        return [f'{name}: gte_lzc_asm requires the exact forced MAIN pane row and its single 16-byte range']
    header = (ROOT / 'include/sf/psx_inline.h').read_text(encoding='utf-8')
    macro = asm_macros(header).get('SF_GTE_LZC', '')
    if (asm_instructions(macro) != [['mtc2 %1, $30', 'nop', 'nop', 'mfc2 %0, $31']]
            or not macro.startswith('#define SF_GTE_LZC(out, in) __asm__ volatile(')
            or not macro.endswith(': "=r"(out) : "r"(in), "0"(out))')):
        return [f'{name}: expected the existing GTE LZC template and tied output']
    if len(variants) != 1:
        return [f'{name}: expected one pane extent body']
    body = COMMENTS.sub(' ', variants[0][0])
    if (inline_asm_uses(body) != ['SF_GTE_LZC('] or any(asm_instructions(body))
            or not re.search(r'\bSF_GTE_LZC\(\s*leadingBits\s*,\s*extent\s*\)\s*;', body)):
        return [f'{name}: only the approved SF_GTE_LZC(leadingBits, extent) is permitted']
    if RETAIL_EXE.is_file():
        image = RETAIL_EXE.read_bytes()
        offset = 0x800 + 0x80052460 - int.from_bytes(image[0x18:0x1C], 'little')
        if (offset < 0x800 or offset + 16 > len(image)
                or hashlib.sha256(image[offset:offset + 16]).hexdigest()
                != '4181087c05e5e10a1cb9475a1c08d60e9f1c4ec84ca5a906eec58b20e7634e70'):
            return [f'{name}: retail GTE transfer differs at 0x80052460']
    return []


def check_srav(row, variants, scope):
    """Only the forced US terrain and object sorters may use SF_SRAV, once at each of their approved retail sites."""
    name = row['name']
    address, size, digest, sites = SRAV_ROWS.get(name, (None, None, None, ()))
    if (scope != 'MAIN' or address is None or row.get('address') != address
            or row.get('size') != size or row.get('srav_sites') != list(sites)
            or row.get('target_sha256') != digest
            or not isinstance(row.get('forced_match'), list) or 'srav_asm' not in row['forced_match']
            or any(k in row for k in ('original_inline_asm', 'original_inline_asm_ranges', 'load_delay_sites',
                                      'gte_lzc_range', 'inline_helpers'))
            or {'scratch_call_asm', 'load_delay_asm', 'gte_lzc_asm'} & set(row['forced_match'])):
        return [f'{name}: srav_asm requires an approved forced MAIN sorter row and its srav_sites']
    header = (ROOT / 'include/sf/psx_inline.h').read_text(encoding='utf-8')
    macro = asm_macros(header).get('SF_SRAV', '')
    if (asm_instructions(macro) != [['srav %0, %1, %2']]
            or macro != '#define SF_SRAV(out, value, amount) __asm__("srav %0, %1, %2" : "=r"(out) : "r"(value), "r"(amount))'):
        return [f'{name}: expected the single-instruction SF_SRAV template']
    if len(variants) != 1:
        return [f'{name}: expected one sorter body']
    body = COMMENTS.sub(' ', variants[0][0])
    if inline_asm_uses(body) != ['SF_SRAV('] * len(sites) or any(asm_instructions(body)):
        return [f'{name}: only the {len(sites)} approved SF_SRAV uses are permitted']
    if RETAIL_EXE.is_file():
        image = RETAIL_EXE.read_bytes()
        base = int.from_bytes(image[0x18:0x1C], 'little')
        for site in sites:
            offset = 0x800 + int(site, 16) - base
            if offset < 0x800 or offset + 4 > len(image) or (int.from_bytes(image[offset:offset + 4], 'little') & 0xFC00003F) != 0x07:
                return [f'{name}: retail word at {site} is not srav']
    return []


def check_original_inline_asm(row, variants, scope='OVERLAY'):
    """Errors for a row's instruction-emitting inline asm against its original_inline_asm / scratch_call_asm declaration."""
    name, kind = row['name'], row.get('original_inline_asm')
    if 'gte_lzc_range' in row or 'gte_lzc_asm' in (row.get('forced_match') or []):
        return check_pane_lzc(row, variants, scope)
    if 'srav_sites' in row or 'srav_asm' in (row.get('forced_match') or []):
        return check_srav(row, variants, scope)
    forced_call = 'scratch_call_asm' in (row.get('forced_match') or [])
    load_delay = 'load_delay_asm' in (row.get('forced_match') or [])
    uses = [u for body, _ in variants for u in inline_asm_uses(body)]
    errors = []
    if 'load_delay_sites' in row and not load_delay:
        errors.append(f'{name}: load_delay_sites requires forced load_delay_asm')
    if load_delay:
        if scope != 'MAIN':
            return [f'{name}: load_delay_asm needs MAIN executable evidence']
        errors += check_load_delay_sites(row, variants)
        # SF_LOAD_DELAY is accounted for by the forced load_delay_asm declaration; the rest is checked as usual.
        uses = [u for u in uses if not u.startswith('SF_LOAD_DELAY')]
    if kind is not None:
        if kind not in ORIGINAL_INLINE_ASM:
            return [f'{name}: original_inline_asm must be one of {sorted(ORIGINAL_INLINE_ASM)}']
        ranges = row.get('original_inline_asm_ranges')
        start, end = int(row['address'], 16), int(row['address'], 16) + row['size']
        try:
            spans = [(int(a, 16), int(b, 16)) for a, b in ranges]
        except (TypeError, ValueError):
            spans = None
        if not ranges or spans is None or any(a % 4 or b % 4 or not start <= a < b <= end for a, b in spans):
            errors.append(f'{name}: original_inline_asm_ranges must list word-aligned retail [start, end) spans inside the row')
    elif not forced_call:
        if uses and not (scope == 'MAIN' and name in INLINE_ASM_GRANDFATHERED):
            errors.append(f'{name}: instruction-emitting inline asm without original_inline_asm or forced scratch_call_asm')
        return errors
    if not uses:
        errors.append(f'{name}: declares inline asm but the source emits none')
    if kind == 'debug_assert_asm' and not forced_call:
        return errors + check_debug_assert_asm(row, variants, uses, spans or [])
    macros, insns = (CALL_MACROS, CALL_INSNS) if forced_call else (SWITCH_MACROS, SWITCH_INSNS)
    macro_uses = sorted({u.split('(')[0].strip() for u in uses if u.startswith('SF_')})
    if any(not macros.match(u) for u in macro_uses):
        errors.append(f'{name}: inline asm macros not allowed by its declaration: {[u for u in macro_uses if not macros.match(u)]}')
    bad = sorted({i for body, _ in variants for template in asm_instructions(body) for k, i in enumerate(template)
                  if not any(re.fullmatch(p, i, re.I) for p in insns)
                  and not (i.lower() == 'nop' and k and NOP_AFTER.fullmatch(template[k - 1]))})
    if bad:
        errors.append(f'{name}: inline asm template has instructions outside its declaration: {bad}')
    return errors


def load_delay_uses(body):
    return len(re.findall(r'\bSF_LOAD_DELAY\s*\(', COMMENTS.sub(' ', body)))


def check_load_delay_sites(row, variants, image=None):
    """load_delay_asm (orchestrator ruling 2026-12-13): each SF_LOAD_DELAY() is a listed retail nop (load_delay_sites)."""
    name, errors = row['name'], []
    sites = row.get('load_delay_sites')
    start, end = int(row['address'], 16), int(row['address'], 16) + row['size']
    try:
        addresses = [int(a, 16) for a in sites]
    except (TypeError, ValueError):
        addresses = None
    if (not isinstance(sites, list) or not addresses or len(set(addresses)) != len(addresses)
            or any(a % 4 or not start <= a <= end - 4 for a in addresses)):
        return [f'{name}: load_delay_asm needs load_delay_sites: distinct word-aligned retail addresses inside the row']
    counts = {load_delay_uses(body) for body, _ in variants}
    if counts != {len(addresses)}:
        errors.append(f'{name}: load_delay_sites lists {len(addresses)} sites but the source has {sorted(counts)} SF_LOAD_DELAY() uses')
    if image is None and RETAIL_EXE.is_file():
        image = RETAIL_EXE.read_bytes()
    if image is not None:
        load = int.from_bytes(image[0x18:0x1C], 'little')
        for a in addresses:
            offset = 0x800 + a - load
            if offset < 0x800 or offset + 4 > len(image):
                errors.append(f'{name}: load_delay_sites address 0x{a:08X} outside retail image')
                continue
            word = int.from_bytes(image[offset:offset + 4], 'little')
            if word != 0:
                errors.append(f'{name}: retail word 0x{word:08X} at 0x{a:08X} is not a nop (load_delay_sites)')
    return errors


def is_break_word(word):
    return word & 0xFC00003F == 0x0D


def is_sp_branch_word(word):
    return word >> 26 == 1 and (word >> 21) & 31 == 29 and (word >> 16) & 31 in (0, 1)


def check_debug_assert_asm(row, variants, uses, spans, image=None):
    """debug_assert_asm: sp sign tests (bgez/bltz $29 + delay-slot nop) and break words only, exactly covering the ranges."""
    name, errors = row['name'], []
    macro_uses = [u.split('(')[0].strip() for u in uses if u.startswith('SF_')]
    if any(not DEBUG_ASSERT_MACROS.match(u) for u in macro_uses):
        errors.append(f'{name}: inline asm macros not allowed by debug_assert_asm: {sorted(set(u for u in macro_uses if not DEBUG_ASSERT_MACROS.match(u)))}')
    branches = sum(1 for u in macro_uses if u.startswith('SF_SP_TEST_'))
    breaks = sum(1 for u in macro_uses if u == 'SF_BREAK')
    bad = []
    templates = [template for body, _ in variants[:1] for template in asm_instructions(body)]
    for body, _ in variants:
        for template in asm_instructions(body):
            for k, insn in enumerate(template):
                word = re.fullmatch(r'\.word (0x[0-9a-f]+|\d+)', insn, re.I)
                if not any(re.fullmatch(p, insn, re.I) for p in DEBUG_ASSERT_INSNS) and not (
                        insn.lower() == 'nop' and k and SP_BRANCH.match(template[k - 1])):
                    bad.append(insn)
                elif word and not is_break_word(int(word.group(1), 0)):
                    bad.append(insn)
    if bad:
        errors.append(f'{name}: inline asm template has instructions outside debug_assert_asm: {sorted(set(bad))}')
    for template in templates:
        branches += sum(1 for insn in template if SP_BRANCH.match(insn))
        breaks += sum(1 for insn in template if re.match(r'break\b|\.word', insn, re.I))
    if not branches:
        errors.append(f'{name}: debug_assert_asm needs at least one stack-pointer test')
    if sum(b - a for a, b in spans) != 8 * branches + 4 * breaks:
        errors.append(f'{name}: original_inline_asm_ranges must cover exactly the sp tests (8 bytes each) and break words (4 bytes each)')
    if image is None and RETAIL_EXE.is_file():
        image = RETAIL_EXE.read_bytes()
    if image is not None:
        load = int.from_bytes(image[0x18:0x1C], 'little')
        for a, b in spans:
            words = [int.from_bytes(image[0x800 + x - load:0x804 + x - load], 'little') for x in range(a, b, 4)]
            k = 0
            while k < len(words):
                if is_sp_branch_word(words[k]) and k + 1 < len(words) and words[k + 1] == 0:
                    k += 2
                elif is_break_word(words[k]):
                    k += 1
                else:
                    errors.append(f'{name}: retail word 0x{words[k]:08X} at 0x{a + 4 * k:08X} is not an sp test + nop or a break')
                    break
    return errors


DEFINE = re.compile(r'^[ \t]*#[ \t]*define[ \t]+(\w+)\((?:[^\\\n]|\\\n|\\.)*', re.M)


STRING_DEFINE = re.compile(r'^[ \t]*#[ \t]*define[ \t]+([A-Za-z_]\w*)[ \t]+((?:"(?:[^"\\\n]|\\.)*"[ \t]*(?:\\\n[ \t]*)?)+)$', re.M)


def string_macros(text):
    """Object-like macros of a source file whose replacement is only string literals (asm template pieces)."""
    return {m.group(1): re.sub(r'\\\n', ' ', m.group(2)).strip() for m in STRING_DEFINE.finditer(text)}


def expand_strings(text, strings):
    for name, value in strings.items():
        text = re.sub(r'\b' + name + r'\b', lambda _: value, text)
    return text


def asm_macros(text):
    """Function-like macros of a source file whose replacement emits asm (a non-empty template)."""
    strings = string_macros(text)
    return {m.group(1): expand_strings(m.group(0), strings) for m in DEFINE.finditer(text)
            if re.search(r'(?:__asm__|asm)\s*(?:__volatile__|volatile)?\s*\(\s*"[^"]', expand_strings(m.group(0), strings))}


def bodies_in(texts):
    """Map each function to its (body, lead) variants within whole compiler unit texts."""
    found = {}
    for text in texts:
        macros = asm_macros(text)
        strings = string_macros(text)
        previous = 0
        for fn in sorted(functions(text), key=lambda item: item['start']):
            body = text[fn['start']:fn['end']]
            # A file-level asm macro used in the body is audited as part of it (its definition is appended).
            used = [d for name, d in macros.items() if d not in body and re.search(r'\b' + name + r'\s*\(', body)]
            if used:
                body = body + '\n' + '\n'.join(used) + '\n'
            # String macros used as asm template pieces are expanded so the templates can be checked.
            body = expand_strings(body, strings)
            # The lead is the text between the previous function and this one (its header comment).
            found.setdefault(fn['name'], []).append((body, text[previous:fn['start']]))
            previous = fn['end']
    return found


def audit(root=ROOT):
    errors, totals, forced_rows = [], {}, []
    main = json.loads((root / 'config/ps1_matching.json').read_text(encoding='utf-8'))
    unit_texts = source_units.units(root)
    main_bodies = bodies_in(unit_texts[stem] for stem in sorted(unit_texts))
    unit_of = {name: stem for name, (_, stem, _) in source_units.function_sources(root).items()}
    groups = [('MAIN', row, main_bodies.get(row['name'], [])) for row in main['functions'] if 'asm_source' not in row]
    for row in main['functions']:
        if 'asm_source' in row:
            if 'gte_lzc_range' in row or 'gte_lzc_asm' in (row.get('forced_match') or []):
                errors.append(f"{row['name']}: gte_lzc_asm is a forced C declaration only")
            t = totals.setdefault('MAIN asm', [0, 0]); t[0] += 1; t[1] += row['size']
    overlay = load_inventory('config/overlay_matching.json', root)
    cache = {}
    for units in overlay['versions'].values():
        for unit in units:
            for row in unit['functions']:
                if not (root / row['native_source']).is_file():
                    errors.append(f"{row['name']}: native_source {row['native_source']} is missing")
                src = unit_of.get(row['name'])
                if src not in cache:
                    cache[src] = bodies_in([unit_texts[src]] if src else [])
                variants = cache[src].get(row['name'], [])
                # Row-supplied static inline helpers (inline_helpers) are audited as part of the row.
                for helper in row.get('inline_helpers', []):
                    extra = '\n'.join(body for body, _ in cache[src].get(helper.get('name'), []))
                    variants = [(body + '\n' + extra + '\n', lead) for body, lead in variants]
                groups.append(('OVERLAY', row, variants))

    def overlay_bodies(name):
        src = unit_of.get(name)
        if src not in cache:
            cache[src] = bodies_in([unit_texts[src]] if src else [])
        return cache[src].get(name, [])
    if (root / 'regional/versions.json').is_file():
        nop_errors, nop_rows = check_regional_nops(root, main_bodies)
        errors.extend(nop_errors)
        errors.extend(check_regional_labels(root, main_bodies, overlay_bodies))
        if nop_rows:
            totals['REGIONAL C forced inline_nop'] = [len(nop_rows), sum(size for _, _, size in nop_rows)]
    for scope, row, variants in groups:
        name, flag = row['name'], row.get('forced_match')
        # The regional branches are audited with their own labels (check_regional_labels, check_regional_nops).
        variants = [(select_build(body), lead) for body, lead in variants]
        found = sorted({c for body, _ in variants for c in detect(body)})
        errors.extend(check_original_inline_asm(row, variants, scope))
        if flag is not None:
            if not isinstance(flag, list) or not flag or len(set(flag)) != len(flag) or not set(flag) <= VOCABULARY:
                errors.append(f'{name}: forced_match must be a non-empty list drawn from {sorted(VOCABULARY)}')
                continue
            if not any('FORCED:' in body or 'FORCED:' in lead for body, lead in variants):
                errors.append(f'{name}: forced row without a FORCED: source comment')
            if set(found) - set(flag):
                errors.append(f'{name}: forced_match omits detected constructs {sorted(set(found) - set(flag))}')
            forced_rows.append((scope, name, row['size'], flag))
        elif found and name not in GRANDFATHERED:
            errors.append(f'{name}: uses {found} without a forced_match flag')
        if flag is not None:
            key = f'{scope} C forced'
        elif row.get('original_inline_asm') is not None:
            key = f'{scope} C original-inline-asm'
        else:
            key = f'{scope} C clean'
        t = totals.setdefault(key, [0, 0]); t[0] += 1; t[1] += row['size']
    return errors, totals, forced_rows


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument('--list', action='store_true', help='list every forced row')
    args = parser.parse_args()
    errors, totals, forced_rows = audit()
    if args.list:
        for scope, name, size, flag in forced_rows:
            print(f'{scope} {name} {size} B forced: {", ".join(flag)}')
    for key in sorted(totals):
        print(f'{key}: {totals[key][0]} rows, {totals[key][1]} bytes')
    for error in errors:
        print('ERROR', error)
    print(f'{len(forced_rows)} forced rows; {len(errors)} errors')
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main())
