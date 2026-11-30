"""Hermetic authored-instruction tests; no game input, downloads or PS1 tools."""
from pathlib import Path
import hashlib,json,struct,subprocess,sys,zipfile
import pytest
HERE=Path(__file__).resolve().parent
REPO=next(p for p in HERE.parents if(p/'config/ps1_matching.json').exists())
sys.path.insert(0,str(HERE if(HERE/'leaf_templates.py').exists()else REPO/'tools'))
import bootstrap_m2c as bootstrap
import draft_leaf_candidates as cli
import leaf_templates as leaf

GP=0x80120000
def ins(op,rs=0,rt=0,imm=0):return(op<<26)|(rs<<21)|(rt<<16)|(imm&65535)
def r(fn,rs=0,rt=0,rd=0,sa=0):return(rs<<21)|(rt<<16)|(rd<<11)|(sa<<6)|fn
def code(*words):return struct.pack('<'+'I'*len(words),*words)
RETURN=r(8,rs=31)
def row(name='AuthoredAccessor',address=0x80010000,body=None):
    body=body or code(ins(35,28,2,32),0,RETURN,0)
    return dict(name=name,retail=hex(address),prototype='0x80011000',return_bounded_candidate_size=len(body),retail_sha256=hashlib.sha256(body).hexdigest())

@pytest.mark.parametrize('load,width,signed',[(32,1,True),(33,2,True),(35,4,False),(36,1,False),(37,2,False)])
def test_global_getter(load,width,signed):
    result=leaf.analyze(code(ins(load,28,2,32),0,RETURN,0),GP)
    assert result['family']=='getter'and result['arity']==0
    assert leaf.ctype(width,signed)in result['declarations'][0]
    assert 'return value_0;'in leaf.generate('AuthoredAccessor',result)

@pytest.mark.parametrize('store,width',[(40,1),(41,2),(43,4)])
def test_delay_slot_setter(store,width):
    result=leaf.analyze(code(RETURN,ins(store,4,5,16)),GP)
    assert result['arity']==2 and result['return_type']=='void'
    assert result['stores']==1 and leaf.ctype(width)in result['statements'][0]

def test_absolute_getter_has_no_invented_extent():
    result=leaf.analyze(code(ins(15,rt=2,imm=0x8013),ins(35,2,2,-32),RETURN,0),GP)
    assert result['declarations']==['extern uint32_t leaf_g_8012FFE0_4[];']

def test_rmw_and_load_order():
    result=leaf.analyze(code(ins(35,4,2),0,ins(12,2,2,255),RETURN,ins(43,4,2)),GP)
    assert result['family']=='read_modify_write'
    assert 'value_0'in result['statements'][0]and '*('in result['statements'][1]

def test_load_delay_uses_old_value():
    result=leaf.analyze(code(ins(9,0,2,7),ins(35,4,2),ins(43,5,2),RETURN,0),GP)
    assert '0x00000007u'in result['statements'][1]
    assert result['statements'][-1]=='    return value_0;'

def test_unknown_load_delay_rejected():
    with pytest.raises(leaf.Unsupported,match='unknown/load-delayed'):
        leaf.analyze(code(ins(35,4,2),ins(43,5,2),RETURN,0),GP)

@pytest.mark.parametrize('words',[
    (ins(4,4,5,0),0,RETURN,0),
    (ins(3,imm=1),0,RETURN,0),
    (ins(18),0,RETURN,0),
    (r(12),0,RETURN,0),
    (ins(35,4,16),0,RETURN,0),
    (ins(9,0,16,1),RETURN,0),
    (ins(35,4,3),0,RETURN,0),
    (ins(15,rt=3,imm=0x1f80),ins(35,3,2),RETURN,0),
    (ins(35,28,2,1),0,RETURN,0),
    (RETURN,0,RETURN,0),
])
def test_unsupported_scope_rejected(words):
    with pytest.raises(leaf.Unsupported):leaf.analyze(code(*words),GP)

def test_text_write_rejected():
    with pytest.raises(leaf.Unsupported,match='scoped text'):
        leaf.analyze(code(RETURN,ins(43,28,4)),GP,(GP,GP+64))

def test_name_injection_rejected():
    with pytest.raises(ValueError):leaf.generate('bad();',{})
    with pytest.raises(leaf.Unsupported):leaf.assembly('bad\nlabel',code(RETURN,0),0x80010000,GP)

def test_text_formatter_preserves_gp_binding():
    text,bindings=leaf.assembly('AuthoredSetter',code(RETURN,ins(41,28,4,-8)),0x80010000,GP)
    assert '%gp_rel(leaf_g_8011FFF8)($gp)'in text
    assert bindings=={'leaf_g_8011FFF8':GP-8}and '.data'not in text

def test_branch_formatter_local_label():
    text,_=leaf.assembly('AuthoredBranch',code(ins(4,4,5,1),0,RETURN,0),0x80010000,GP)
    assert 'beq $a0, $a1, .L80010008'in text

def test_branch_formatter_external_rejected():
    with pytest.raises(leaf.Unsupported):leaf.assembly('AuthoredBranch',code(ins(4,4,5,20),0,RETURN,0),0x80010000,GP)

def test_selection_configured_addresses_and_manual_claims():
    queue=[row('ByName'),row('ByAddress',0x80010010),row('Claimed',0x80010020),row('Keep',0x80010030)]
    selected,skipped=cli.select(queue,{'functions':[dict(name='ByName',address='0x80010010',size=16)]},{'Claimed'})
    assert [r['name']for r in selected]==['Keep']and len(skipped)==3

@pytest.mark.parametrize('address,size,excluded',[(0x80010024,8,True),(0x80010018,16,True),(0x80010028,16,True),(0x80010010,16,False),(0x80010030,16,False)])
def test_configured_span_overlap(address,size,excluded):
    item=row('Candidate',address,code(*([0]*(size//4))))
    selected,skipped=cli.select([item],{'functions':[dict(name='Proven',address='0x80010020',size=16)]})
    assert bool(skipped)==excluded and bool(selected)!=excluded

def test_discovery_from_comparison_return_bounds():
    body=code(ins(35,28,2,32),0,RETURN,0,0,0)
    item=dict(status='short_span_multi_caller_candidate',retail_address='0x80010000',prototype_address='0x80011000',span_bytes='24',names='AuthoredAccessor')
    rows=cli.discover([item],dict(data=body,load=0x80010000))
    assert rows[0]['return_bounded_candidate_size']==16 and rows[0]['map_span']==24
    assert rows[0]['retail_sha256']==hashlib.sha256(body[:16]).hexdigest()

@pytest.mark.parametrize('change,body',[({'status':'ambiguous'},code(RETURN,0)),({'names':'alias;alias'},code(RETURN,0)),({},code(ins(3,imm=4),0,RETURN,0)),({},code(RETURN,0,1234))])
def test_discovery_refuses_ambiguous_calls_and_nonzero_tail(change,body):
    item=dict(status='exact_unique',retail_address='0x80010000',prototype_address='0x80011000',span_bytes=str(len(body)),names='Authored');item.update(change)
    assert cli.discover([item],dict(data=body,load=0x80010000))==[]

@pytest.mark.parametrize('change',[{'name':'bad;'}, {'retail':'0x80010002'}, {'retail_sha256':'bad'}, {'return_bounded_candidate_size':True}, {'return_bounded_candidate_size':132}])
def test_invalid_discovery_rejected(change):
    item=row();item.update(change)
    with pytest.raises(ValueError):cli.select([item],{'functions':[]})

def test_conflicting_discovery_rejected():
    with pytest.raises(ValueError,match='duplicate/conflicting'):cli.select([row(),row('Other')],{'functions':[]})

def test_scan_raw_hash_checked_and_zero_credit():
    body=code(ins(35,28,2,32),0,RETURN,0);item=row(body=body)
    image=dict(data=body,load=0x80010000,gp=GP);config=dict(functions=[],text_start='0x80010000',text_end_exclusive='0x80010100')
    ranked,_=cli.scan([item],config,image)
    assert ranked[0]['progress_credit']==0 and ranked[0]['template_status']=='draftable'
    assert ranked[0]['counterpart_status'].startswith('queue_hint')
    image['data']=body[:-1]+b'\xff'
    with pytest.raises(ValueError,match='hash mismatch'):cli.scan([item],config,image)

@pytest.mark.parametrize('compiled,target,equal',[(b'authored',b'authored',True),(b'authored',b'different',False),(b'a',b'aa',False)])
def test_raw_result_never_awards_progress(compiled,target,equal):
    result=cli.raw_result(compiled,target)
    assert result['raw_equal']==equal and result['progress_credit']==0
    assert result['status']==('raw_equal_draft'if equal else'raw_different_draft')

def test_raw_artifact_checks_selected_entry(tmp_path):
    from elf32 import write_text_elf
    path=tmp_path/'authored.elf';body=code(RETURN,0)
    write_text_elf(path,body,0x80010004,'Authored')
    with pytest.raises(ValueError,match='moved or omitted'):cli.checked_code(path,'Authored',0x80010000)
    assert cli.checked_code(path,'Authored',0x80010004)==body

def test_raw_artifact_rejects_allocated_writable_section(tmp_path):
    from elf32 import write_text_elf
    path=tmp_path/'authored.elf';write_text_elf(path,code(RETURN,0),0x80010000,'Authored')
    raw=bytearray(path.read_bytes());table=struct.unpack_from('<I',raw,32)[0]
    # Authored string-table payload becomes a synthetic allocated writable section.
    struct.pack_into('<I',raw,table+3*40+8,3);path.write_bytes(raw)
    with pytest.raises(ValueError,match='writable allocated'):cli.checked_code(path,'Authored',0x80010000)

def test_raw_artifact_rejects_undeclared_nonempty_rodata(tmp_path):
    from elf32 import write_text_elf
    path=tmp_path/'authored.elf';write_text_elf(path,code(RETURN,0),0x80010000,'Authored')
    raw=bytearray(path.read_bytes());table=struct.unpack_from('<I',raw,32)[0]
    struct.pack_into('<I',raw,table+3*40+8,2)
    raw=raw.replace(b'.strtab\x00',b'.rodata\x00');path.write_bytes(raw)
    with pytest.raises(ValueError,match='explicit original slot'):cli.checked_code(path,'Authored',0x80010000)

def test_ignored_output_escape(tmp_path):
    (tmp_path/'local').mkdir()
    assert bootstrap.ignored_path(tmp_path/'local/out/file.c',tmp_path).is_relative_to(tmp_path/'local')
    for path in [tmp_path/'src/out.c',tmp_path/'local/../src/out.c',tmp_path/'local']:
        with pytest.raises(ValueError):bootstrap.ignored_path(path,tmp_path)

def test_symlink_escape(tmp_path):
    outside=tmp_path/'outside';outside.mkdir();root=tmp_path/'root';root.mkdir()
    try:(root/'local').symlink_to(outside,target_is_directory=True)
    except OSError:pytest.skip('symlink privilege unavailable')
    with pytest.raises(ValueError):bootstrap.ignored_path(root/'local/out.c',root)

def test_write_does_not_overwrite(tmp_path,monkeypatch):
    monkeypatch.setattr(cli,'ignored_path',lambda path:bootstrap.ignored_path(path,tmp_path))
    path=tmp_path/'local/out.c';cli.write_new(path,'authored');cli.write_new(path,'authored')
    with pytest.raises(ValueError,match='overwrite'):cli.write_new(path,'changed')

def test_probe_outputs_require_fresh_directory(tmp_path,monkeypatch):
    monkeypatch.setattr(cli,'ignored_path',lambda path:bootstrap.ignored_path(path,tmp_path))
    parent=tmp_path/'local';parent.mkdir();folder=parent/'probe'
    paths=cli.fresh_probe_paths(folder);assert all(p.parent==folder for p in paths)
    paths[0].write_text('authored existing output')
    with pytest.raises(FileExistsError):cli.fresh_probe_paths(folder)
    assert paths[0].read_text()=='authored existing output'

def test_preexisting_probe_child_symlink_cannot_overwrite_source(tmp_path,monkeypatch):
    monkeypatch.setattr(cli,'ignored_path',lambda path:bootstrap.ignored_path(path,tmp_path))
    source=tmp_path/'src/authored.c';source.parent.mkdir();source.write_text('authored source must remain untouched')
    folder=tmp_path/'local/probe';folder.mkdir(parents=True)
    try:(folder/'probe.i').symlink_to(source)
    except OSError:pytest.skip('symlink privilege unavailable')
    with pytest.raises(FileExistsError):cli.fresh_probe_paths(folder)
    assert source.read_text()=='authored source must remain untouched'

def test_missing_bootstrap_has_no_subprocess_or_network(tmp_path,monkeypatch):
    monkeypatch.setattr(subprocess,'run',lambda *a,**k:pytest.fail('unexpected subprocess/download'))
    monkeypatch.setattr(subprocess,'check_output',lambda *a,**k:pytest.fail('unexpected subprocess/download'))
    with pytest.raises(RuntimeError,match='explicitly bootstrapped'):bootstrap.verify(bootstrap.load_pin(),tmp_path)

@pytest.mark.parametrize('directive',['.data','.rodata','.word 123','.include "payload"','.incbin "payload"','.pushsection data','.float 1','.ascii "x"'])
def test_m2c_data_directives_refused(tmp_path,monkeypatch,directive):
    asm=tmp_path/'local/input.s';asm.parent.mkdir();asm.write_text('.text\n'+directive+'\n')
    monkeypatch.setattr(bootstrap,'verify',lambda *a:(tmp_path,tmp_path,{}))
    monkeypatch.setattr(subprocess,'run',lambda *a,**k:pytest.fail('must reject before m2c'))
    with pytest.raises(ValueError,match='only .text'):bootstrap.run_m2c(asm,bootstrap.load_pin(),tmp_path)

def test_explicit_m2c_invocation_no_cache(tmp_path,monkeypatch):
    asm=tmp_path/'local/input.s';asm.parent.mkdir();asm.write_text('.text\nglabel Authored\n.L80010000:\n jr $ra\n nop\n')
    monkeypatch.setattr(bootstrap,'verify',lambda *a:(tmp_path/'m2c',tmp_path/'deps',{'commit':'authored'}))
    def run(command,**kwargs):
        assert '--no-cache'in command and command[command.index('--target')+1]=='mipsel-gcc-c'
        assert kwargs['env']['PYTHONDONTWRITEBYTECODE']=='1'
        return subprocess.CompletedProcess(command,0,'void Authored(void) {}','')
    monkeypatch.setattr(subprocess,'run',run)
    assert bootstrap.run_m2c(asm,bootstrap.load_pin(),tmp_path)['returncode']==0

def test_wheel_contents_cannot_be_blessed_if_modified(tmp_path):
    wheel=tmp_path/'authored.whl';deps=tmp_path/'deps';(deps/'graphviz').mkdir(parents=True)
    with zipfile.ZipFile(wheel,'w')as archive:archive.writestr('graphviz/__init__.py',b'# authored\n')
    (deps/'graphviz/__init__.py').write_bytes(b'# authored\n');bootstrap.verify_wheel_tree(wheel,deps)
    (deps/'graphviz/__init__.py').write_bytes(b'# changed\n')
    with pytest.raises(RuntimeError):bootstrap.verify_wheel_tree(wheel,deps)

def test_install_sets_local_lf_before_checkout(tmp_path,monkeypatch):
    pin=bootstrap.load_pin();repository,deps,downloads,receipt=bootstrap.paths(tmp_path,pin)
    downloads.mkdir(parents=True);(deps/'graphviz').mkdir(parents=True)
    wheel=downloads/pin['graphviz_wheel']
    with zipfile.ZipFile(wheel,'w')as archive:archive.writestr('graphviz/__init__.py',b'# authored dependency\n')
    (deps/'graphviz/__init__.py').write_bytes(b'# authored dependency\n');pin['graphviz_sha256']=hashlib.sha256(wheel.read_bytes()).hexdigest()
    commands=[]
    def run(command,**kwargs):
        commands.append(command)
        if 'checkout'in command:(repository/'m2c.py').write_text('# authored entry\n')
        return subprocess.CompletedProcess(command,0)
    monkeypatch.setattr(subprocess,'run',run)
    monkeypatch.setattr(subprocess,'check_output',lambda command,**kwargs:pin['commit']+'\n'if'rev-parse'in command else'')
    monkeypatch.setattr(bootstrap,'verify',lambda *a:('verified',))
    assert bootstrap.install(pin,tmp_path)==('verified',)
    before=next(i for i,c in enumerate(commands)if'checkout'in c)
    assert ['git','-C',str(repository),'config','--local','core.autocrlf','false']in commands[:before]
    assert ['git','-C',str(repository),'config','--local','core.eol','lf']in commands[:before]
    assert all('--global'not in c for c in commands)

@pytest.mark.parametrize('change',[{'commit':'HEAD'}, {'target':'mips-gcc-c'}, {'graphviz_version':'0.20.3 --bad'}, {'graphviz_wheel':'../x.whl'}, {'graphviz_sha256':'oops'}])
def test_bad_pins_refused(tmp_path,change):
    pin=bootstrap.load_pin();pin.update(change);path=tmp_path/'pin.json';path.write_text(json.dumps(pin))
    with pytest.raises(ValueError):bootstrap.load_pin(path)
