"""Independent authored inputs and mocked tool pipeline; no game/tool install needed."""
from pathlib import Path
import copy
import importlib.util
import io
import json
import struct
import sys
import tarfile

import pytest

ROOT = next(p for p in Path(__file__).resolve().parents if (p/'config/ps1_matching.json').is_file())
sys.path.insert(0, str(ROOT/'tools'))
private = Path(__file__).with_name('probe_matching.py')
if private.exists():
    spec = importlib.util.spec_from_file_location('sf_private_probe_matching', private)
    p = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(p)
else:
    import probe_matching as p
from elf32 import write_text_elf


@pytest.fixture
def authored(tmp_path):
    root = tmp_path/'repo'
    for directory in ['config/progress', 'src/main', 'include/sf', 'analysis/retail-1.0/extracted', 'analysis/prototype-1998-11-11/extracted', '.git']:
        (root/directory).mkdir(parents=True)
    # Independently authored word patterns, not extracted instructions.
    target = struct.pack('<III', 0x11002233, 0x44556677, 0x8899aabb)
    readonly = b'authored-rodata!'
    load, address, gp = 0x80010000, 0x80010100, 0x80102000
    def image_at(entry, pointer):
        data = bytearray(0x400)
        struct.pack_into('<II', data, 0, 0x3c1c0000 | (pointer>>16), 0x279c0000 | (pointer&0xffff))
        data[entry-load:entry-load+len(target)] = target
        data[0x80:0x90] = readonly
        header = bytearray(0x800)
        header[:8] = b'PS-X EXE'
        struct.pack_into('<I', header, 16, load)
        struct.pack_into('<II', header, 24, load, len(data))
        return bytes(header+data)
    raw = image_at(address, gp)
    prototype = image_at(address+0x20, gp-0x1000)
    for name, data in [('retail-1.0', raw), ('prototype-1998-11-11', prototype)]:
        (root/'analysis'/name/'extracted/SCUS_942.40').write_bytes(data)
    config = dict(version='AUTHORED', original_executable_sha256=p.sha(raw), compiler_flags=['-quiet','-O2','-G8','-mips1','-mcpu=3000','-msoft-float'],
                  assembler_version='2.77', text_start=hex(address), text_end_exclusive=hex(load+0x300), text_size=0x200,
                  text_sha256=p.sha(raw[0x900:0xb00]), global_pointer=hex(gp), prototype_global_pointer=hex(gp-0x1000),
                  functions=[dict(name='Fixture',address=hex(address),size=12,target_sha256=p.sha(target))],
                  external_functions=[dict(name='Dependency',address=hex(address+0x80),prototype=hex(address+0xa0)),
                                      dict(name='UnreviewedPrototype',address=hex(address+0xc0))],
                  global_symbols=[dict(name='gFixture',address=hex(gp+0x34),prototype=hex(gp-0x1000+0x34),size=4)])
    (root/'config/ps1_matching.json').write_text(json.dumps(config))
    manifest = dict(prototype_exe_sha256=p.sha(prototype), retail_exe_sha256=p.sha(raw),
                    functions=[dict(name='Fixture',retail=hex(address),prototype=hex(address+0x20),size=12)])
    (root/'config/recovered_functions.json').write_text(json.dumps(manifest))
    (root/'src/main/fixture.c').write_text('/* SF1 unit: fixture */\nint Fixture(void) { return 1; }\n\n')
    (root/'include/sf/recovered.h').write_bytes(b'/* authored type/header fixture */\n')
    (root/'config/progress/sentinel.json').write_text('{"matched_code":123}\n')
    (root/'.git/index').write_bytes(b'authored index sentinel')
    return dict(root=root, config=config, target=target, readonly=readonly, address=address, gp=gp)


def arguments(*extra):
    return p.parser().parse_args(['Fixture', *extra])


def test_probe_preserves_derived_size_and_requires_mapped_endpoints(authored):
    config = authored['config']
    config['functions'][0]['linker_sizes'] = [
        dict(name='_buffer_size', start='gFixture', end='gLimit')]
    config['global_symbols'].append(dict(name='gLimit', address='0x8010A000', size=4))
    root = authored['root']
    (root/'config/ps1_matching.json').write_text(json.dumps(config))
    request = p.prepare(arguments(), root)
    assert 'PROVIDE(_buffer_size = gLimit - gFixture);' in request['script']
    with pytest.raises(ValueError, match='linker size'):
        p.prepare(arguments('--build', 'prototype-1998-11-11'), root)


class MockPipeline:
    def __init__(self, target, compiled=None, failures=None):
        self.target, self.compiled, self.failures = target, compiled or {}, failures or {}
        self.calls = []
    def __call__(self, command, *, cwd, log, input_path=None):
        self.calls.append((command, Path(log), input_path))
        Path(log).write_text('Authored mocked stage log\n')
        output = Path(command[command.index('-o')+1])
        stage = 'preprocess' if command[0]=='cpp' else 'compile' if Path(command[0]).name=='cc1' else 'link' if command[0]=='mipsel-linux-gnu-ld' else 'assemble'
        trial = output.parent.name
        if stage in self.failures or (trial,stage) in self.failures:
            return self.failures.get((trial,stage),self.failures.get(stage))
        if stage=='link':
            script=Path(command[command.index('-T')+1]).read_text()
            import re
            address=int(re.search(r'\.text (0x[0-9a-fA-F]+)',script)[1],16)
            name=command[command.index('-e')+1]
            write_text_elf(output,self.compiled.get(trial,self.target),address,name)
        else:
            output.write_text('/* independently authored mocked intermediate */\n')
        return 0


def fake_pins(root, compilers):
    return dict(compilers={name:dict(cc1_sha256='a'*64,archive_sha256='b'*64) for name in set(compilers)},maspsx_commit='c'*40)


def matrix_file(authored, rows):
    path=authored['root']/'trials.json'
    path.write_text(json.dumps(dict(schema_version=1,trials=rows)))
    return path


def test_defaults_select_one_body_shared_header_and_current_bindings(authored):
    request=p.prepare(arguments(),authored['root'])
    assert request['source_body']=='int Fixture(void) { return 1; }'
    assert request['header_bytes']==b'/* authored type/header fixture */\n'
    assert [r['compiler'] for r in request['trials']]==list(p.PINNED_COMPILERS)
    assert 'PROVIDE(Fixture' not in request['script']
    assert 'PROVIDE(Dependency = 0x80010180)' in request['script']
    assert 'PROVIDE(gFixture = 0x80102034)' in request['script']
    assert '_gp = 0x80102000' in request['script']


def test_candidate_and_header_snapshots_do_not_compile_unrelated_functions(authored):
    candidate=authored['root']/'candidate.c'
    candidate.write_text('int Other(void) { return 7; }\nint Fixture(void) { return 2; }\n')
    header=authored['root']/'candidate.h';header.write_text('/* selected header */')
    request=p.prepare(arguments('--candidate',str(candidate),'--header',str(header)),authored['root'])
    header.write_text('/* later edit does not change this trial snapshot */')
    runner=MockPipeline(authored['target'])
    report=p.probe(request,runner=runner,verifier=fake_pins)
    out=authored['root']/report['output_dir']
    assert 'Other' not in (out/'candidate.c').read_text()
    assert (out/'probe_header.h').read_text()=='/* selected header */'
    assert report['source']['header_sha256']==p.sha(b'/* selected header */')
    (authored['root']/'src/main/duplicate.c').write_text('/* SF1 unit: duplicate */\nint Fixture(void) { return 3; }\n\n')
    with pytest.raises(ValueError,match='defined in both'):
        p.prepare(arguments(),authored['root'])


@pytest.mark.parametrize('flag',['-o', '-fplugin=unknown', '-aux-info=/tmp/out', '-dumpbase', '--help', '-DATTACK', '-I/tmp', '-Wl,anything'])
def test_unreviewed_compiler_flags_fail_before_any_output(authored,flag):
    with pytest.raises(ValueError,match='Unreviewed'):
        p.prepare(arguments('--compiler-extra='+flag),authored['root'])
    assert not (authored['root']/'local/probes').exists()


@pytest.mark.parametrize('field,values',[('compiler_extra_flags',['-O0','-O2']),('assembler_flags',['-G0','-G8']),('compiler_extra_flags',['-mgas','-mmips-as'])])
def test_conflicting_reviewed_flags_are_rejected(authored,field,values):
    path=matrix_file(authored,[dict(id='trial',compiler='gcc-2.7.2-cdk',**{field:values})])
    with pytest.raises(ValueError,match='Conflicting|Unreviewed'):
        p.prepare(arguments('--matrix',str(path)),authored['root'])


def test_matrix_validation_and_explicit_settings(authored):
    rows=[dict(id='cdk-mips',compiler='gcc-2.7.2-cdk',compiler_extra_flags=['-mmips-as'],assembler_flags=['--expand-div']),
          dict(id='psx',compiler='gcc-2.7.2-psx',compiler_extra_flags=[],assembler_flags=[])]
    path=matrix_file(authored,rows)
    request=p.prepare(arguments('--matrix',str(path)),authored['root'])
    assert request['trials']==rows
    with pytest.raises(ValueError,match='combined'):
        p.prepare(arguments('--matrix',str(path),'--compiler','gcc-2.7.2-cdk'),authored['root'])
    for changed in [[dict(rows[0],id='../escape')],[dict(rows[0],compiler='unreviewed-compiler')],
                    [dict(rows[0],command='git add')],[rows[0],rows[0]]]:
        path=matrix_file(authored,changed)
        with pytest.raises(ValueError):p.prepare(arguments('--matrix',str(path)),authored['root'])


def test_hashes_gp_ranges_and_full_readonly_fingerprint_fail_closed(authored):
    root=authored['root']
    with pytest.raises(ValueError,match='executable SHA256'):
        p.prepare(arguments('--exe-sha256','0'*64),root)
    with pytest.raises(ValueError,match='Target code fingerprint'):
        p.prepare(arguments('--target-sha256','0'*64),root)
    with pytest.raises(ValueError,match='outside|unaligned'):
        p.prepare(arguments('--address','0x800100ff'),root)
    with pytest.raises(ValueError,match='together'):
        p.prepare(arguments('--rodata-address','0x80010080'),root)
    with pytest.raises(ValueError,match='read-only fingerprint'):
        p.prepare(arguments('--rodata-address','0x80010080','--rodata-size','16','--rodata-sha256','0'*64),root)
    authored['config']['global_pointer']='0x80102004'
    (root/'config/ps1_matching.json').write_text(json.dumps(authored['config']))
    with pytest.raises(ValueError,match='GP differs'):
        p.prepare(arguments(),root)
    assert not (root/'local/probes').exists()


def test_prototype_remapping_never_guesses_missing_callee_addresses(authored):
    request=p.prepare(arguments('--build','prototype-1998-11-11'),authored['root'])
    assert request['target_address']==authored['address']+0x20
    assert 'PROVIDE(Dependency = 0x800101A0)' in request['script']
    assert 'UnreviewedPrototype' not in request['script']
    assert request['omitted']==['UnreviewedPrototype']
    assert '_gp = 0x80101000' in request['script']
    assert request['defines']==['SF_PS1_MATCHING','SF_PROTOTYPE_19981111']


def test_prototype_reviewed_table_before_code_is_not_mistaken_for_code(authored):
    authored['config']['functions'][0]['rodata']=dict(address='0x80010080',size=16,target_sha256=p.sha(authored['readonly']),
        prototype_address='0x80010080',prototype_target_sha256=p.sha(authored['readonly']))
    (authored['root']/'config/ps1_matching.json').write_text(json.dumps(authored['config']))
    request=p.prepare(arguments('--build','prototype-1998-11-11'),authored['root'])
    assert '.rodata 0x80010080' in request['script']
    assert request['linker_config']['text_start']==authored['config']['text_start']


def test_settings_inherit_current_function_policy_and_matrix_can_clear_them(authored):
    authored['config']['functions'][0].update(compiler_extra_flags=['-mmips-as'],assembler_flags=['--expand-div'])
    (authored['root']/'config/ps1_matching.json').write_text(json.dumps(authored['config']))
    default=p.prepare(arguments(),authored['root'])
    assert all(t['compiler_extra_flags']==['-mmips-as'] and t['assembler_flags']==['--expand-div'] for t in default['trials'])
    path=matrix_file(authored,[dict(id='inherit',compiler='gcc-2.7.2-cdk'),dict(id='clear',compiler='gcc-2.7.2-cdk',compiler_extra_flags=[],assembler_flags=[])])
    trials=p.prepare(arguments('--matrix',str(path)),authored['root'])['trials']
    assert trials[0]['compiler_extra_flags']==['-mmips-as'] and trials[0]['assembler_flags']==['--expand-div']
    assert trials[1]['compiler_extra_flags']==[] and trials[1]['assembler_flags']==[]


@pytest.mark.parametrize('label',['../tracked','/tmp/escape','a/../../escape','.','bad name'])
def test_output_names_cannot_escape_ignored_probe_area(authored,label):
    with pytest.raises(ValueError,match='output|Output'):
        p.output_directory(authored['root'],'Fixture',label)
    assert not (authored['root']/'local/probes').exists()


def test_existing_or_symlinked_outputs_are_not_overwritten(authored,tmp_path):
    root=authored['root']
    p.output_directory(root,'Fixture','one')
    with pytest.raises(ValueError,match='exists'):p.output_directory(root,'Fixture','one')
    outside=tmp_path/'outside';outside.mkdir()
    try:(root/'local/probes/redirection').symlink_to(outside,target_is_directory=True)
    except OSError:pytest.skip('Creating test symlinks is not available')
    with pytest.raises(ValueError,match='symlinks'):p.output_directory(root,'Fixture','redirection/run')
    assert list(outside.iterdir())==[]


def test_single_preprocess_matrix_commands_metadata_and_no_progress_writes(authored):
    root=authored['root']
    before={str(x.relative_to(root)):x.read_bytes() for x in root.rglob('*') if x.is_file()}
    path=matrix_file(authored,[dict(id='cdk-mips',compiler='gcc-2.7.2-cdk',compiler_extra_flags=['-mmips-as'],assembler_flags=['--expand-div']),
                              dict(id='psx',compiler='gcc-2.7.2-psx')])
    changed=authored['target'][:4]+struct.pack('<I',0x12345678)+authored['target'][8:]
    runner=MockPipeline(authored['target'],compiled={'psx':changed})
    report=p.probe(p.prepare(arguments('--matrix',str(path)),root),runner=runner,verifier=fake_pins)
    assert len(runner.calls)==7
    assert sum(command[0]=='cpp' for command,log,source in runner.calls)==1
    compile_calls=[cmd for cmd,_,_ in runner.calls if Path(cmd[0]).name=='cc1']
    assert '-mmips-as' in compile_calls[0]
    assert compile_calls[0][-3]==compile_calls[1][-3] # one exact .i snapshot
    assert any('--expand-div' in cmd for cmd,_,_ in runner.calls)
    assert report['trials'][0]['exact']
    assert report['trials'][1]['code']['word_difference_offsets']==[4]
    assert report['summary']==dict(trials=2,compared=2,failed=0,invalid=0,exact=1,best_trial='cdk-mips')
    encoded=json.dumps(report)
    assert authored['target'].hex() not in encoded
    assert 'target_bytes' not in encoded and 'target_words' not in encoded
    for name,data in before.items():assert (root/name).read_bytes()==data
    assert not any('bytematch' in str(cmd) or 'objdiff' in str(cmd) or cmd[0]=='git' for cmd,_,_ in runner.calls)
    for _,log,_ in runner.calls:assert log.resolve().is_relative_to(root/'local/probes')
    formatted=p.format_report(report)
    assert 'cdk-mips: EXACT' in formatted and 'diff offsets=0x4' in formatted and 'probe only' in formatted


def test_pipeline_failure_is_recorded_and_other_trials_continue(authored):
    runner=MockPipeline(authored['target'],failures={('gcc-2.7.2-cdk','compile'):7})
    report=p.probe(p.prepare(arguments(),authored['root']),runner=runner,verifier=fake_pins)
    assert report['trials'][0]['stage']=='compile' and report['trials'][0]['returncode']==7
    assert report['trials'][1]['exact'] and report['summary']['failed']==1
    report=p.probe(p.prepare(arguments('--out','cpp-failure'),authored['root']),
                   runner=MockPipeline(authored['target'],failures={'preprocess':9}),verifier=fake_pins)
    assert report['summary']['failed']==2 and report['source']['preprocessed_sha256'] is None
    assert all(row['stage']=='preprocess' for row in report['trials'])


@pytest.mark.parametrize('declared,match,expected_status,expected_exact',[(False,True,'invalid',False),(True,False,'compared',False),(True,True,'compared',True)])
def test_code_match_cannot_hide_missing_or_mismatched_readonly_data(authored,declared,match,expected_status,expected_exact):
    args=[]
    if declared:args=['--rodata-address','0x80010080','--rodata-size','16','--rodata-sha256',p.sha(authored['readonly'])]
    request=p.prepare(arguments(*args),authored['root'])
    def reader(path,name,address):
        code,sections=p.inspect_artifact(path,name,address)
        data=authored['readonly'] if match else b'X'+authored['readonly'][1:]
        return code,sections+[dict(name='.rodata',flags=2,address=0x80010080,size=16,data=data)]
    report=p.probe(request,runner=MockPipeline(authored['target']),verifier=fake_pins,artifact_reader=reader)
    assert all(row['code']['exact'] and row['status']==expected_status and row['exact']==expected_exact for row in report['trials'])


def test_wrong_entry_and_writable_allocated_data_are_invalid(authored,monkeypatch):
    path=authored['root']/'authored.elf'
    write_text_elf(path,authored['target'],authored['address']+4,'Fixture')
    with pytest.raises(ValueError,match='moved'):p.inspect_artifact(path,'Fixture',authored['address'])
    write_text_elf(path,authored['target'],authored['address'],'Fixture')
    actual=p.read_elf(path)
    actual['sections'].append(dict(name='.data',size=4,flags=3,data=b'own!'))
    monkeypatch.setattr(p,'read_elf',lambda path:actual)
    with pytest.raises(ValueError,match='writable'):p.inspect_artifact(path,'Fixture',authored['address'])


@pytest.mark.parametrize('generated_data',[False,True])
def test_reviewed_prototype_rodata_absence_rejects_unexpected_constants(authored,generated_data):
    spec=authored['config']['functions'][0]
    spec['rodata']=dict(address='0x80010080',size=16,target_sha256=p.sha(authored['readonly']))
    spec['prototype_rodata']=None
    (authored['root']/'config/ps1_matching.json').write_text(json.dumps(authored['config']))
    request=p.prepare(arguments('--build','prototype-1998-11-11'),authored['root'])
    assert request['rodata'] is None
    def reader(path,name,address):
        compiled,sections=p.inspect_artifact(path,name,address)
        if generated_data:
            sections.append(dict(name='.rodata',flags=2,address=0x80010080,size=16,data=authored['readonly']))
        return compiled,sections
    report=p.probe(request,runner=MockPipeline(authored['target']),verifier=fake_pins,artifact_reader=reader)
    assert all(t['exact']==(not generated_data) for t in report['trials'])
    if generated_data:assert all(t['status']=='invalid' for t in report['trials'])


@pytest.mark.parametrize('value',[False,[], 'unreviewed'])
def test_prototype_rodata_requires_explicit_slot_or_null(authored,value):
    authored['config']['functions'][0]['prototype_rodata']=value
    (authored['root']/'config/ps1_matching.json').write_text(json.dumps(authored['config']))
    with pytest.raises(ValueError,match='object or explicit null'):
        p.prepare(arguments('--build','prototype-1998-11-11'),authored['root'])


def test_separate_prototype_slot_is_reviewed_and_legacy_conflicts_rejected(authored):
    spec=authored['config']['functions'][0]
    spec['prototype_rodata']=dict(address='0x80010080',size=16,target_sha256=p.sha(authored['readonly']))
    config=authored['root']/'config/ps1_matching.json'
    config.write_text(json.dumps(authored['config']))
    request=p.prepare(arguments('--build','prototype-1998-11-11'),authored['root'])
    assert request['rodata']==spec['prototype_rodata']
    spec['rodata']=dict(spec['prototype_rodata'],prototype_address='0x80010080')
    config.write_text(json.dumps(authored['config']))
    with pytest.raises(ValueError,match='Conflicting'):
        p.prepare(arguments('--build','prototype-1998-11-11'),authored['root'])


def test_malformed_link_artifact_fails_closed(authored):
    path=authored['root']/'truncated.elf'
    path.write_bytes(b'\x7fELF\x01\x01')
    with pytest.raises(ValueError,match='Malformed compiled ELF'):
        p.inspect_artifact(path,'Fixture',authored['address'])


def test_declared_readonly_may_not_overlap_code_or_go_missing(authored):
    root=authored['root']
    with pytest.raises(ValueError,match='overlaps scoped code'):
        p.prepare(arguments('--rodata-address',hex(authored['address']),'--rodata-size','12','--rodata-sha256',p.sha(authored['target'])),root)
    request=p.prepare(arguments('--rodata-address','0x80010080','--rodata-size','16','--rodata-sha256',p.sha(authored['readonly'])),root)
    report=p.probe(request,runner=MockPipeline(authored['target']),verifier=fake_pins)
    assert all(t['code']['exact'] and not t['rodata']['exact'] and not t['exact'] for t in report['trials'])


def test_cli_requires_linux_and_does_not_make_nonmatches_an_error(authored,monkeypatch,capsys):
    with monkeypatch.context() as context:
        context.setattr(p.sys,'platform','win32')
        with pytest.raises(SystemExit) as exc:p.main(['Fixture'])
        assert exc.value.code==2
    assert 'Linux/WSL' in capsys.readouterr().err
    runner=MockPipeline(authored['target'],compiled={'gcc-2.7.2-cdk':authored['target'][:8]})
    request=p.prepare(arguments('--compiler','gcc-2.7.2-cdk'),authored['root'])
    report=p.probe(request,runner=runner,verifier=fake_pins)
    with monkeypatch.context() as context:
        context.setattr(p.sys,'platform','linux')
        context.setattr(p,'prepare',lambda args:request)
        context.setattr(p,'probe',lambda prepared:report)
        assert p.main(['Fixture'])==0
    assert 'nonmatching' in capsys.readouterr().out


def test_word_scores_include_missing_extra_and_changed_positions():
    a=struct.pack('<III',1,2,3)
    assert p.compare_words(a,a)['exact']
    assert p.compare_words(a,a[:8])['word_difference_offsets']==[8]
    longer=p.compare_words(a,a+struct.pack('<I',4))
    assert longer['word_difference_offsets']==[12] and longer['word_match_percent']==75
    with pytest.raises(ValueError,match='instruction words'):p.compare_words(a,b'bad')
    for invalid in [True,4.0,None]:
        with pytest.raises(ValueError):p.integer(invalid)


def test_compiler_archive_and_binary_pin_checks_are_readonly(authored,monkeypatch):
    root=authored['root'];folder=root/'local/toolchain';folder.mkdir(parents=True)
    data=b'authored compiler fixture, never executed'
    binary=folder/'gcc-2.7.2-cdk/cc1';binary.parent.mkdir();binary.write_bytes(data)
    archive=folder/'gcc-2.7.2-cdk.tar.gz'
    with tarfile.open(archive,'w:gz') as tar:
        member=tarfile.TarInfo('cc1');member.size=len(data);tar.addfile(member,io.BytesIO(data))
    (root/'tools').mkdir()
    (root/'tools/maspsx_adapter.py').write_text('# Authored adapter fixture\n')
    toolchain=dict(gcc=dict(version='gcc-2.7.2-cdk',sha256=p.file_sha(archive)),maspsx=dict(commit='a'*40))
    (root/'config/matching_toolchain.json').write_text(json.dumps(toolchain))
    monkeypatch.setattr(p.subprocess,'check_output',lambda command,**kwargs:'a'*40 if command[-1]=='HEAD' else '')
    monkeypatch.setattr(p.shutil,'which',lambda name:'/authored/'+name)
    verified=p.verify_pinned_tools(root,['gcc-2.7.2-cdk'])
    assert verified['compilers']['gcc-2.7.2-cdk']['cc1_sha256']==p.sha(data)
    assert verified['maspsx_adapter_sha256']==p.file_sha(root/'tools/maspsx_adapter.py')
    binary.write_bytes(b'changed')
    with pytest.raises(ValueError,match='differs'):p.verify_pinned_tools(root,['gcc-2.7.2-cdk'])
    binary.write_bytes(data)
    monkeypatch.setattr(p.subprocess,'check_output',lambda command,**kwargs:'a'*40 if command[-1]=='HEAD' else ' M authored.py')
    with pytest.raises(ValueError,match='unmodified'):p.verify_pinned_tools(root,['gcc-2.7.2-cdk'])
    monkeypatch.setattr(p.subprocess,'check_output',lambda command,**kwargs:'a'*40 if command[-1]=='HEAD' else '')
    archive.write_bytes(archive.read_bytes()+b'changed')
    with pytest.raises(ValueError,match='archive fingerprint'):p.verify_pinned_tools(root,['gcc-2.7.2-cdk'])
    assert not (root/'local/probes').exists()
