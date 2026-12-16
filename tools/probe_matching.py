"""Compare one authored C candidate across pinned PS1 compiler trials.

Probe only: outputs stay in ignored local/probes; no report staging, progress
updates, bootstrap, target-byte exports, or automatic source promotion.
Run on Linux/WSL so all trials share one invocation and preprocessed input.
"""
import argparse
import copy
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import tarfile

# Works both at tools/probe_matching.py and at this private handoff location.
ROOT = next(p for p in Path(__file__).resolve().parents if (p / 'config/ps1_matching.json').is_file())
sys.path.insert(0, str(ROOT / 'tools'))
from compare_builds import exe_info
from elf32 import function_bytes, read_elf
from matching import compiler_flags_for, linker_script, preprocessor_defines, rodata_status
from organize_xport import functions
import matching_config

PINNED_COMPILERS = ('gcc-2.7.2-cdk', 'gcc-2.7.2-psx')
SAFE_COMPILER_FLAGS = frozenset({
    '-mmips-as', '-mgas', '-O0', '-O1', '-O2', '-O3', '-G0', '-G8', '-G16',
    '-fdelayed-branch', '-fno-delayed-branch',
    '-fschedule-insns', '-fno-schedule-insns',
    '-fschedule-insns2', '-fno-schedule-insns2',
    '-fpeephole', '-fno-peephole',
    '-fomit-frame-pointer', '-fno-omit-frame-pointer',
    '-fstrength-reduce', '-fno-strength-reduce',
    '-fcse-follow-jumps', '-fno-cse-follow-jumps',
})
BASE_COMPILER_FLAGS = SAFE_COMPILER_FLAGS | {'-quiet', '-mips1', '-mcpu=3000', '-msoft-float'}
ASSEMBLER_FLAGS = frozenset({'-G0', '-G8', '--dont-force-G0', '--expand-div', '--absolute-la'})
# maspsx_adapter --absolute-la: ASPSX < 2.80 la never uses GP; expand small-extern la absolutely.
# maspsx_adapter --absolute-externs=NAME[,NAME...] (symbols the original reached with lui).
ABSOLUTE_EXTERNS_FLAG = re.compile(r'--absolute-externs=[A-Za-z_][A-Za-z_0-9]*(?:,[A-Za-z_][A-Za-z_0-9]*)*')
IDENTIFIER = re.compile(r'[A-Za-z_][A-Za-z_0-9]*\Z')
FINGERPRINT = re.compile(r'[0-9a-f]{64}\Z')


def sha(data):
    return hashlib.sha256(data).hexdigest()


def file_sha(path):
    digest = hashlib.sha256()
    with Path(path).open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def integer(value):
    if isinstance(value, bool) or not isinstance(value, (int, str)):
        raise ValueError('Addresses/sizes require an integer or numeric string')
    return int(value, 0) if isinstance(value, str) else int(value)


def checked_hash(value, label):
    if not isinstance(value, str) or not FINGERPRINT.fullmatch(value):
        raise ValueError(label + ' needs a lowercase SHA256 fingerprint')
    return value


def reviewed_flags(values, allowed, label):
    if not isinstance(values, list) or any(not isinstance(x, str) or (x not in allowed and not (allowed is ASSEMBLER_FLAGS and ABSOLUTE_EXTERNS_FLAG.fullmatch(x))) for x in values):
        raise ValueError('Unreviewed ' + label + ' flag')
    if len(values) != len(set(values)):
        raise ValueError('Duplicate ' + label + ' flag')
    families = [{'-O0', '-O1', '-O2', '-O3'}, {'-G0', '-G8', '-G16'}, {'-mmips-as', '-mgas'}]
    families += [{f, '-fno-' + f[2:]} for f in SAFE_COMPILER_FLAGS if f.startswith('-f') and not f.startswith('-fno-')]
    if any(len(set(values) & group) > 1 for group in families):
        raise ValueError('Conflicting ' + label + ' flags')
    return list(values)


def reviewed_compiler_extras(values):
    if not isinstance(values, list) or any(not isinstance(x, str) for x in values):
        raise ValueError('Unreviewed compiler-extra flag')
    try:
        return compiler_flags_for({'compiler_flags': []}, {'compiler_extra_flags': values})
    except ValueError as exc:
        raise ValueError('Unreviewed or duplicate compiler-extra flag') from exc


def parse_trials(matrix, compilers, extras, assembler_flags, inherited_assembler, inherited_compiler=None):
    if matrix is not None:
        if compilers or extras or assembler_flags is not None:
            raise ValueError('Matrix settings cannot be combined with per-trial CLI settings')
        if not isinstance(matrix, dict) or set(matrix) != {'schema_version', 'trials'} or type(matrix['schema_version']) is not int or matrix['schema_version'] != 1:
            raise ValueError('Trial matrix must use schema_version1 and trials only')
        rows = matrix['trials']
    else:
        selected = compilers or list(PINNED_COMPILERS)
        if len(selected) != len(set(selected)):
            raise ValueError('Duplicate compiler; use a matrix for multiple settings')
        rows = [dict(id=compiler, compiler=compiler, compiler_extra_flags=(inherited_compiler or []) if extras is None else extras,
                     assembler_flags=inherited_assembler if assembler_flags is None else assembler_flags)
                for compiler in selected]
    if not isinstance(rows, list) or not rows:
        raise ValueError('Trial list must be nonempty')
    result, seen = [], set()
    for row in rows:
        if not isinstance(row, dict) or set(row) - {'id', 'compiler', 'compiler_extra_flags', 'assembler_flags'}:
            raise ValueError('Unknown trial field')
        identity, compiler = row.get('id'), row.get('compiler')
        if not isinstance(identity, str) or not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9_.-]{0,63}', identity) or identity in seen:
            raise ValueError('Trial ids must be unique safe path components')
        if compiler not in PINNED_COMPILERS:
            raise ValueError('Compiler must identify a supported pinned toolchain')
        seen.add(identity)
        result.append(dict(id=identity, compiler=compiler,
                           compiler_extra_flags=reviewed_compiler_extras(row.get('compiler_extra_flags', inherited_compiler or [])),
                           assembler_flags=reviewed_flags(row.get('assembler_flags', inherited_assembler), ASSEMBLER_FLAGS, 'assembler')))
    return result


def choose_body(root, name, candidate=None):
    if not candidate:
        import source_units
        found = source_units.function_sources(root).get(name)
        if found is None:
            raise ValueError('Expected exactly one named C body; use --candidate for an unintegrated function')
        return root / found[0], found[2]
    matches = []
    for path in [Path(candidate).resolve()]:
        if not path.is_file():
            raise ValueError('Candidate source is not a regular file')
        text = path.read_text()
        for fn in functions(text):
            if fn['name'] == name:
                matches.append((path, text[fn['start']:fn['end']]))
    if len(matches) != 1:
        raise ValueError('Expected exactly one named C body; use --candidate for an unintegrated function')
    return matches[0]


def slice_original(image, address, size, label):
    address, size = integer(address), integer(size)
    offset = address - image['load']
    if address % 4 or size <= 0 or size % 4 or offset < 0 or offset + size > len(image['data']):
        raise ValueError(label + ' is unaligned, empty, or outside the hash-checked executable')
    return image['data'][offset:offset + size]


def prototype_bindings(config, manifest):
    """Use explicit reviewed identities only; never guess a uniform displacement."""
    result = copy.deepcopy(config)
    mapped = {f['name']: f for f in manifest.get('functions', [])}
    omitted = []
    for group in ['functions', 'external_functions']:
        remapped = []
        for entry in result.get(group, []):
            prototype = entry.get('prototype') or mapped.get(entry['name'], {}).get('prototype')
            if prototype is None:
                omitted.append(entry['name'])
                continue
            entry['address'] = prototype
            remapped.append(entry)
        result[group] = remapped
    globals_ = []
    for entry in result.get('global_symbols', []):
        if not entry.get('prototype'):
            omitted.append(entry['name'])
            continue
        entry['address'] = entry['prototype']
        entry['size'] = entry.get('prototype_view_size', entry['size'])
        globals_.append(entry)
    result['global_symbols'] = globals_
    if result.get('global_pointer') and not result.get('prototype_global_pointer'):
        raise ValueError('Prototype GP requires an explicit reviewed binding')
    result['global_pointer'] = result.get('prototype_global_pointer')
    return result, sorted(set(omitted))


def prepare(args, root=ROOT):
    root = Path(root).resolve()
    if not IDENTIFIER.fullmatch(args.name):
        raise ValueError('Function name must be a C identifier')
    config_path = Path(args.config or root / 'config/ps1_matching.json').resolve()
    config_bytes = config_path.read_bytes()
    config = matching_config.expand(json.loads(config_bytes), config_path)
    required = {'compiler_flags', 'assembler_version', 'text_start', 'text_end_exclusive', 'functions', 'original_executable_sha256'}
    if not isinstance(config, dict) or required - config.keys():
        raise ValueError('Matching configuration lacks required fields')
    for group in ['functions', 'external_functions', 'global_symbols']:
        if not isinstance(config.get(group, []), list) or any(not isinstance(f, dict) or not isinstance(f.get('name'), str) or not IDENTIFIER.fullmatch(f['name']) or 'address' not in f for f in config.get(group, [])):
            raise ValueError('Invalid named binding list: ' + group)
    baseline = reviewed_flags(config['compiler_flags'], BASE_COMPILER_FLAGS, 'base compiler')
    version = config['assembler_version']
    if not isinstance(version, str) or not re.fullmatch(r'\d+\.\d+', version):
        raise ValueError('Invalid assembler version')
    manifest_path = root / 'config/recovered_functions.json'
    manifest_bytes = manifest_path.read_bytes() if manifest_path.exists() else b'{}'
    manifest = json.loads(manifest_bytes)
    selected = [f for f in config.get('functions', []) if f['name'] == args.name]
    if len(selected) > 1:
        raise ValueError('Duplicate configured function')
    fallback = [f for f in config.get('external_functions', []) if f['name'] == args.name]
    specification = copy.deepcopy((selected or fallback or [{}])[0])
    prototype = args.build == 'prototype-1998-11-11'
    inferred = next((f for f in manifest.get('functions', []) if f['name'] == args.name), {})
    address = args.address if args.address is not None else (specification.get('prototype') or inferred.get('prototype') if prototype else specification.get('address'))
    size = args.size if args.size is not None else (specification.get('prototype_size', inferred.get('prototype_size', specification.get('size', inferred.get('size')))) if prototype else specification.get('size'))
    if address is None or size is None:
        raise ValueError('Unknown target slot requires --address and --size')
    address, size = integer(address), integer(size)
    executable = Path(args.exe or root / 'analysis' / args.build / 'extracted/SCUS_942.40').resolve()
    expected_exe = args.exe_sha256 or (manifest.get('prototype_exe_sha256') if prototype else config['original_executable_sha256'])
    checked_hash(expected_exe, 'Original executable')
    image = exe_info(executable)
    if image['sha256'] != expected_exe:
        raise ValueError('Original executable SHA256 mismatch')
    target = slice_original(image, address, size, 'Target code')
    # Configured fingerprints remain binding unless a target location/size is
    # explicitly overridden. An exploratory override is never a promotion.
    declared_code = args.target_sha256
    if declared_code is None and args.address is None and args.size is None:
        declared_code = (specification.get('prototype_target_sha256') if prototype else specification.get('target_sha256'))
    if declared_code is not None and sha(target) != checked_hash(declared_code, 'Target code'):
        raise ValueError('Target code fingerprint mismatch')
    overrides = [args.rodata_address, args.rodata_size, args.rodata_sha256]
    if any(x is not None for x in overrides):
        if not all(x is not None for x in overrides):
            raise ValueError('Read-only override requires address, size and SHA256 together')
        rodata = dict(address=f'0x{integer(args.rodata_address):08X}', size=integer(args.rodata_size), target_sha256=checked_hash(args.rodata_sha256, 'Read-only slot'))
    else:
        rodata = copy.deepcopy(specification.get('rodata'))
        if prototype and 'prototype_rodata' in specification:
            if rodata and any(key in rodata for key in ['prototype_address', 'prototype_target_sha256']):
                raise ValueError('Conflicting prototype read-only metadata')
            rodata = copy.deepcopy(specification['prototype_rodata'])
            if rodata is not None and not isinstance(rodata, dict):
                raise ValueError('Prototype read-only slot must be an object or explicit null')
        elif prototype and rodata:
            if not rodata.get('prototype_address') or not rodata.get('prototype_target_sha256'):
                raise ValueError('Prototype read-only slot requires explicit reviewed metadata')
            rodata['address'], rodata['target_sha256'] = rodata['prototype_address'], rodata['prototype_target_sha256']
    if rodata:
        original_rodata = slice_original(image, rodata['address'], rodata['size'], 'Read-only slot')
        if sha(original_rodata) != checked_hash(rodata['target_sha256'], 'Read-only slot'):
            raise ValueError('Original read-only fingerprint mismatch')
    cfg, omitted = prototype_bindings(config, manifest) if prototype else (copy.deepcopy(config), [])
    if not prototype and config.get('text_sha256'):
        text = slice_original(image, config['text_start'], config['text_size'], 'Configured text')
        if sha(text) != checked_hash(config['text_sha256'], 'Configured text'):
            raise ValueError('Configured text fingerprint mismatch')
    if prototype:
        # These are configured research validation bounds, not guessed image
        # boundaries. The loaded image includes rodata before code. Widening
        # scope to the whole image would incorrectly reject reviewed tables.
        cfg['text_start'] = config.get('prototype_text_start', config['text_start'])
        cfg['text_end_exclusive'] = config.get('prototype_text_end_exclusive', config['text_end_exclusive'])
    if cfg.get('global_pointer') and integer(cfg['global_pointer']) != image['gp']:
        raise ValueError('Configured GP differs from executable startup')
    if not integer(cfg['text_start']) <= address < address + size <= integer(cfg['text_end_exclusive']):
        raise ValueError('Target code is outside the configured main executable code scope')
    own = dict(name=args.name, address=f'0x{address:08X}', size=size)
    if 'linker_sizes' in specification:
        own['linker_sizes'] = specification['linker_sizes']
    if 'overlay_calls' in specification:
        own['overlay_calls'] = specification['overlay_calls']
    if rodata:
        own['rodata'] = rodata
    cfg['functions'] = [own] + [f for f in cfg.get('functions', []) if f['name'] != args.name]
    cfg['external_functions'] = [f for f in cfg.get('external_functions', []) if f['name'] != args.name]
    script = linker_script(cfg, address)  # Validate every named/global/GP binding before writing.
    candidate = Path(args.candidate).resolve() if args.candidate else None
    source_path, body = choose_body(root, args.name, candidate)
    header_path = Path(args.header or root / 'include/sf/recovered.h').resolve()
    if not header_path.is_file() or any(c in header_path.as_posix() for c in ['"', '\n', '\r']):
        raise ValueError('Header must be a regular safely includable file')
    inherited = specification.get('assembler_flags', [])
    explicit_assembler = [] if args.clear_assembler_flags else args.assembler_flag
    if args.clear_assembler_flags and args.assembler_flag is not None:
        raise ValueError('Do not combine clear-assembler-flags with assembler-flag')
    matrix = json.loads(Path(args.matrix).read_text()) if args.matrix else None
    inherited_compiler = compiler_flags_for(config, specification)[len(config['compiler_flags']):]
    trials = parse_trials(matrix, args.compiler, args.compiler_extra, explicit_assembler, inherited, inherited_compiler)
    return dict(root=root, name=args.name, build=args.build, config_path=config_path,
                config_sha256=matching_config.config_sha256(config_path), manifest_sha256=sha(manifest_bytes), config=config,
                linker_config=cfg, script=script, image=image, executable=executable,
                target=target, target_address=address, rodata=rodata,
                source_path=source_path, source_body=body, header_path=header_path,
                header_bytes=header_path.read_bytes(), baseline=baseline, assembler_version=version,
                trials=trials, omitted=omitted, out=args.out,
                defines=[d[2:] for d in preprocessor_defines(config)] + (['SF_PROTOTYPE_19981111'] if prototype else []))


def verify_pinned_tools(root, compilers):
    """Read-only pin checks; never bootstrap/download/chmod or update a checkout."""
    config = json.loads((root / 'config/matching_toolchain.json').read_text())
    pins = {p['version']: p for p in [config['gcc'], *config.get('additional_compilers', [])]}
    result = dict(compilers={}, maspsx_commit=config['maspsx']['commit'],
                  maspsx_adapter_sha256=file_sha(root / 'tools/maspsx_adapter.py'))
    for name in sorted(set(compilers)):
        if name not in PINNED_COMPILERS or name not in pins:
            raise ValueError('Missing pinned compiler metadata')
        pin = pins[name]
        archive = root / 'local/toolchain' / (name + '.tar.gz')
        executable = root / 'local/toolchain' / name / 'cc1'
        if file_sha(archive) != checked_hash(pin['sha256'], 'Compiler archive'):
            raise ValueError('Pinned compiler archive fingerprint mismatch')
        with tarfile.open(archive) as tar:
            members = [m for m in tar.getmembers() if m.name.removeprefix('./') == 'cc1' and m.isfile()]
            if len(members) != 1:
                raise ValueError('Pinned compiler archive needs one regular cc1')
            expected = sha(tar.extractfile(members[0]).read())
        actual = file_sha(executable)
        if actual != expected:
            raise ValueError('Compiler cc1 differs from its pinned archive')
        result['compilers'][name] = dict(archive_sha256=pin['sha256'], cc1_sha256=actual)
    maspsx = root / 'local/toolchain/maspsx'
    head = subprocess.check_output(['git', '--no-optional-locks', '-C', str(maspsx), 'rev-parse', 'HEAD'], text=True).strip()
    dirty = subprocess.check_output(['git', '--no-optional-locks', '-C', str(maspsx), 'status', '--porcelain'], text=True).strip()
    if head != config['maspsx']['commit'] or dirty:
        raise ValueError('maspsx must be the pinned unmodified checkout')
    for binary in ['cpp', 'mipsel-linux-gnu-as', 'mipsel-linux-gnu-ld']:
        if shutil.which(binary) is None:
            raise ValueError('Missing Linux build dependency: ' + binary)
    return result


def output_directory(root, name, requested=None):
    base = root / 'local/probes'
    if base.resolve() != base:
        raise ValueError('Probe output base must not redirect through symlinks')
    label = requested or name + '-' + datetime.now(timezone.utc).strftime('%Y%m%dT%H%M%S%fZ')
    parts = Path(label).parts
    if Path(label).is_absolute() or not parts or any(p in {'.', '..'} or not re.fullmatch(r'[A-Za-z0-9_-][A-Za-z0-9_.-]*', p) for p in parts):
        raise ValueError('Output name must stay beneath ignored local/probes')
    target = base.joinpath(*parts)
    if target.resolve() != target or not target.is_relative_to(base) or target == base:
        raise ValueError('Probe output must stay beneath ignored local/probes without symlinks')
    if target.exists():
        raise ValueError('Probe run output already exists; choose a fresh name')
    target.mkdir(parents=True, exist_ok=False)
    return target


def compare_words(target, compiled):
    if not target or len(target) % 4 or not compiled or len(compiled) % 4:
        raise ValueError('Comparison requires nonempty aligned instruction words')
    positions = max(len(target), len(compiled)) // 4
    differences = [i * 4 for i in range(positions) if target[i*4:i*4+4] != compiled[i*4:i*4+4]]
    equal = positions - len(differences)
    return dict(target_size=len(target), compiled_size=len(compiled), target_sha256=sha(target),
                compiled_sha256=sha(compiled), exact=target == compiled,
                equal_words=equal, total_word_positions=positions,
                word_match_percent=round(100 * equal / positions, 4),
                word_difference_offsets=differences)


class StageFailure(RuntimeError):
    def __init__(self, stage, returncode):
        self.stage, self.returncode = stage, returncode
        super().__init__(f'{stage} failed with exit code {returncode}')


def run_command(command, *, cwd, log, input_path=None):
    with Path(log).open('wb') as output:
        if input_path is None:
            result = subprocess.run(command, cwd=cwd, stdout=output, stderr=subprocess.STDOUT)
        else:
            with Path(input_path).open('rb') as source:
                result = subprocess.run(command, cwd=cwd, stdin=source, stdout=output, stderr=subprocess.STDOUT)
    return result.returncode


def inspect_artifact(path, name, address):
    try:
        elf = read_elf(path)
        symbols = [s for s in elf['symbols'] if s['name'] == name and s['type'] == 2]
        if len(symbols) != 1 or symbols[0]['value'] != address:
            raise ValueError('Linker moved or omitted the requested named function')
        code = function_bytes(path, name)
    except (IndexError, struct.error) as exc:
        raise ValueError('Malformed compiled ELF') from exc
    for section in elf['sections']:
        if section['size'] and section['flags'] & 2 and section['flags'] & 1:
            raise ValueError('Candidate emitted writable allocated data without an original slot')
    return code, elf['sections']


def summary(trials):
    valid = [t for t in trials if t['status'] == 'compared']
    ranked = sorted(valid, key=lambda t: (t['exact'], t['code']['word_match_percent'], -abs(t['code']['compiled_size']-t['code']['target_size'])), reverse=True)
    return dict(trials=len(trials), compared=len(valid), failed=sum(t['status']=='failed' for t in trials),
                invalid=sum(t['status']=='invalid' for t in trials), exact=sum(t['exact'] for t in trials),
                best_trial=ranked[0]['id'] if ranked else None)


def probe(request, *, runner=run_command, verifier=verify_pinned_tools, artifact_reader=inspect_artifact):
    root = request['root']
    pinning = verifier(root, [t['compiler'] for t in request['trials']])
    out = output_directory(root, request['name'], request['out'])
    relative = lambda p: p.relative_to(root).as_posix()
    header = out / 'probe_header.h'
    header.write_bytes(request['header_bytes'])
    source, preprocessed = out / 'candidate.c', out / 'candidate.i'
    source.write_text('#include "probe_header.h"\n' + request['source_body'] + '\n')
    preprocess_command = ['cpp', '-P', *['-D'+d for d in request['defines']], '-nostdinc',
                          '-I'+str(root/'tools/ps1_compat'), '-I'+str(root/'include'),
                          '-I'+str(request['header_path'].parent), str(source), '-o', str(preprocessed)]
    report = dict(schema_version=1, mode='probe-only', complete=False, trials_requested=len(request['trials']),
                  function=request['name'], build=request['build'],
                  output_dir=relative(out), input=dict(executable=str(request['executable']), sha256=request['image']['sha256'],
                  load_address=f'0x{request["image"]["load"]:08X}', global_pointer=f'0x{request["image"]["gp"]:08X}'),
                  target=dict(address=f'0x{request["target_address"]:08X}', size=len(request['target']), sha256=sha(request['target']), rodata=request['rodata']),
                  source=dict(path=str(request['source_path']), body_sha256=sha(request['source_body'].encode()),
                  header=str(request['header_path']), header_sha256=sha(request['header_bytes']), preprocessed_sha256=None),
                  settings=dict(compiler_flags=request['baseline'], assembler_version=request['assembler_version'], defines=request['defines']),
                  bindings=dict(config_path=str(request['config_path']), config_sha256=request['config_sha256'],
                  recovered_manifest_sha256=request['manifest_sha256'],
                  code_scope_start=request['linker_config']['text_start'], code_scope_end_exclusive=request['linker_config']['text_end_exclusive'],
                  linker_sha256=sha(request['script'].encode()), omitted_unreviewed_prototype_symbols=request['omitted']),
                  toolchain=pinning, trials=[])
    status = runner(preprocess_command, cwd=root, log=out/'preprocess.log')
    if status or not preprocessed.is_file():
        report['trials'] = [dict(t, exact=False, status='failed', stage='preprocess', returncode=status,
                                  error='Preprocessing failed or produced no isolated input') for t in request['trials']]
        report['summary'] = summary(report['trials'])
        report['complete'] = True
        (out/'results.json').write_text(json.dumps(report, indent=2)+'\n')
        return report
    report['source']['preprocessed_sha256'] = file_sha(preprocessed)
    for trial in request['trials']:
        directory = out / trial['id']
        directory.mkdir()
        assembly, obj, script, elf = [directory / ('function.'+suffix) for suffix in ['s', 'o', 'ld', 'elf']]
        script.write_text(request['script'])
        row = dict(trial, exact=False, status='failed')
        stage = 'compile'
        try:
            commands = [
                ('compile', [str(root/'local/toolchain'/trial['compiler']/'cc1'), *request['baseline'], *trial['compiler_extra_flags'], str(preprocessed), '-o', str(assembly)], None),
                ('assemble', [sys.executable, str(root/'tools/maspsx_adapter.py'), '--aspsx-version='+request['assembler_version'], '--run-assembler', *trial['assembler_flags'], '-o', str(obj)], assembly),
                ('link', ['mipsel-linux-gnu-ld', '-T', str(script), '-e', request['name'], '-o', str(elf), str(obj)], None),
            ]
            for stage, command, input_path in commands:
                code = runner(command, cwd=root, log=directory/(stage+'.log'), input_path=input_path)
                if code:
                    raise StageFailure(stage, code)
            stage = 'extract'
            compiled, sections = artifact_reader(elf, request['name'], request['target_address'])
            row['code'] = compare_words(request['target'], compiled)
            stage = 'rodata'
            row['rodata'] = rodata_status(dict(rodata=request['rodata']) if request['rodata'] else {}, sections)
            row['exact'] = row['code']['exact'] and (row['rodata'] is None or row['rodata']['exact'])
            row['status'] = 'compared'
            row['artifact_elf'] = relative(elf)
        except StageFailure as exc:
            row.update(error=str(exc), stage=exc.stage, returncode=exc.returncode)
        except (OSError, ValueError) as exc:
            row.update(status='invalid', stage=stage, error=str(exc))
            if stage == 'rodata':
                row['rodata'] = dict(exact=False, status='invalid', error=str(exc))
        report['trials'].append(row)
        report['summary'] = summary(report['trials'])
        (out/'results.json').write_text(json.dumps(report, indent=2)+'\n')
    report['complete'] = True
    (out/'results.json').write_text(json.dumps(report, indent=2)+'\n')
    return report


def format_report(report):
    lines = [f'{report["function"]} {report["target"]["address"]}: {report["target"]["size"]} target bytes; probe only']
    for row in report['trials']:
        if row['status'] != 'compared':
            lines.append(f'{row["id"]}: {row["status"].upper()} at {row["stage"]}: {row["error"]}')
            continue
        code, data = row['code'], row['rodata']
        rodata = 'none' if data is None else 'exact' if data['exact'] else 'different'
        offsets = ','.join(f'0x{x:X}' for x in code['word_difference_offsets'][:8]) or '-'
        lines.append(f'{row["id"]}: {"EXACT" if row["exact"] else "nonmatching"}; {code["compiled_size"]}B; words {code["equal_words"]}/{code["total_word_positions"]} ({code["word_match_percent"]:.2f}%); rodata={rodata}; diff offsets={offsets}')
    lines.append('Metadata: ' + report['output_dir'] + '/results.json')
    return '\n'.join(lines)


def parser():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('name')
    cli.add_argument('--build', choices=['retail-1.0', 'retail-1.1', 'prototype-1998-11-11'], default='retail-1.0')
    cli.add_argument('--config', type=Path)
    cli.add_argument('--candidate', type=Path)
    cli.add_argument('--header', type=Path)
    cli.add_argument('--exe', type=Path)
    cli.add_argument('--exe-sha256')
    cli.add_argument('--address', type=integer)
    cli.add_argument('--size', type=integer)
    cli.add_argument('--target-sha256')
    cli.add_argument('--rodata-address', type=integer)
    cli.add_argument('--rodata-size', type=integer)
    cli.add_argument('--rodata-sha256')
    cli.add_argument('--compiler', action='append', choices=PINNED_COMPILERS)
    cli.add_argument('--compiler-extra', action='append')
    cli.add_argument('--assembler-flag', action='append')
    cli.add_argument('--clear-assembler-flags', action='store_true')
    cli.add_argument('--matrix', type=Path)
    cli.add_argument('--out', help='Fresh relative run name beneath local/probes')
    return cli


def main(argv=None):
    cli = parser()
    args = cli.parse_args(argv)
    if not sys.platform.startswith('linux'):
        cli.error('Run this tool once inside Linux/WSL; all compiler trials execute there')
    try:
        report = probe(prepare(args))
    except (OSError, ValueError, TypeError, KeyError, StageFailure) as exc:
        cli.error(str(exc))
    print(format_report(report))
    return 1 if report['summary']['failed'] or report['summary']['invalid'] else 0


if __name__ == '__main__':
    raise SystemExit(main())
