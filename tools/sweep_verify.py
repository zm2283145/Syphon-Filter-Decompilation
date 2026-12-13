"""Re-verify sweep_clone alignments with an ordinary full probe link.

Input rows come from tools/sweep_clone.py plus a reviewed final name and a
symbol policy. Donor symbol names are kept only when the slot's own name was
independently confirmed as the donor routine ('donor'); otherwise unnamed
bindings get neutral authored names ('neutral'). Existing SF1 names always win.
Each row gets a private probe configuration and candidate under local/sweep and
is checked by tools/probe_matching.py (probe only: nothing is promoted).
Run on Linux/WSL.
"""
from pathlib import Path
import argparse, copy, json, re, sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import probe_matching  # noqa: E402
from matching_config import read_config  # noqa: E402

NEUTRAL = {1: 'SfByte_{:08X}', 2: 'SfHalf_{:08X}', 4: 'SfWord_{:08X}'}


def final_symbols(row, config):
    """Return (renames, new_externals, new_globals) for one aligned row."""
    by_address = {}
    for group in ('functions', 'external_functions', 'global_symbols'):
        for entry in config.get(group, []):
            by_address.setdefault(int(entry['address'], 16), entry['name'])
    configured = {e['name']: int(e['address'], 16) for g in ('functions', 'external_functions', 'global_symbols') for e in config.get(g, [])}
    renames, externals, globals_ = {}, [], []
    for binding in row['bindings']:
        donor = next((k for k, v in row['renames'].items() if v == binding['name']), binding['name'])
        address = int(binding['address'], 16)
        existing = by_address.get(address)
        if existing:
            name = existing
        elif row['policy'] == 'donor' and configured.get(donor, address) == address:
            name = donor
        else:
            name = ('sub_{:08X}' if binding['function'] else NEUTRAL.get(binding['width'], 'SfByte_{:08X}')).format(address)
        if name != donor:
            renames[donor] = name
        if existing:
            continue
        if binding['function']:
            externals.append(dict(name=name, address=f'0x{address:08X}', identity_evidence='Shape-clone port binding: '
                                  + ('donor routine name' if name == donor else 'unnamed retail call target'),
                                  inferred_type='unverified dependency'))
        else:
            width = binding['width'] if address % binding['width'] == 0 else 1
            globals_.append(dict(name=name, address=f'0x{address:08X}', size=width, **({} if width == 4 else {'access_width': width}),
                                 identity_evidence=('Donor routine global name' if name == donor else 'Authored name (no SIPHON.MAP counterpart)')
                                 + '; retail address binding only (shape-clone port)',
                                 inferred_type='Authored access view only; no original declaration, allocation or data matching claim'))
    return renames, externals, globals_


def apply_renames(source, renames, old_function, new_function):
    renames = dict(renames, **{old_function: new_function})
    pattern = re.compile(r'\b(' + '|'.join(map(re.escape, sorted(renames, key=len, reverse=True))) + r')\b')
    return pattern.sub(lambda m: renames[m.group(1)], source)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('rows', help='JSON list of aligned rows with final_name and policy')
    parser.add_argument('--out', default='local/sweep/verified.json')
    args = parser.parse_args(argv)
    config = read_config(ROOT / 'config/ps1_matching.json')
    work = ROOT / 'local/sweep/verify'
    work.mkdir(parents=True, exist_ok=True)
    results = []
    for row in json.loads(Path(args.rows).read_text()):
        name = row['final_name']
        renames, externals, globals_ = final_symbols(row, config)
        source = apply_renames(row['source'], renames, row['sf1_name'], name)
        for symbol in globals_:
            # A donor global declared by a shared header needs a block-scope
            # declaration once it carries a neutral authored name.
            if not re.search(r'\bextern\b[^;]*\b' + symbol['name'] + r'\b', source):
                kind = {1: 'uint8_t', 2: 'uint16_t'}.get(symbol['size'], 'uint32_t')
                source = source.replace('{\n', '{\n    extern ' + kind + ' ' + symbol['name'] + ';\n', 1)
        probe_config = copy.deepcopy(config)
        probe_config['functions'] = [f for f in probe_config['functions'] if f['name'] != name]
        probe_config['external_functions'] = [f for f in probe_config['external_functions'] if f['name'] != name] + externals
        probe_config['global_symbols'] = probe_config['global_symbols'] + globals_
        if row.get('rodata'):
            probe_config['functions'].append(dict(name=name, address=f"0x{row['address']:08X}", size=row['size'], rodata=row['rodata']))
        (work / (name + '.json')).write_text(json.dumps(probe_config, indent=1))
        (work / (name + '.c')).write_text(source + '\n')
        compiler, extra, asflags = row['profile']
        matrix = work / (name + '.matrix.json')
        matrix.write_text(json.dumps(dict(schema_version=1, trials=[dict(id='port', compiler=compiler, compiler_extra_flags=extra, assembler_flags=asflags)])))
        out_label = 'sweep-' + name + '-' + str(len(list((ROOT / 'local/probes').glob('sweep-' + name + '*'))))
        request = probe_matching.prepare(probe_matching.parser().parse_args([
            name, '--config', str(work / (name + '.json')), '--candidate', str(work / (name + '.c')),
            '--address', f"0x{row['address']:08X}", '--size', str(row['size']), '--matrix', str(matrix), '--out', out_label]))
        report = probe_matching.probe(request)
        trial = report['trials'][0]
        exact = trial.get('exact', False)
        print(f"{'EXACT' if exact else 'DIFF ':5} {name} 0x{row['address']:08X} {row['size']} {trial.get('status')} {trial.get('error', '')}", flush=True)
        results.append(dict(row, final_source=source, renames=renames, new_externals=externals, new_globals=globals_,
                            exact=exact, probe=report['output_dir'], trial=trial))
    Path(args.out).write_text(json.dumps(results, indent=1) + '\n')


if __name__ == '__main__':
    main()
