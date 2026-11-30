"""ROM-free audit guard regressions; no network, upstream mutation or builds."""
from pathlib import Path
import hashlib,struct
import pytest
ROOTTOOLS=Path(__file__).resolve().parents[1]/'tools'
import sys
sys.path.insert(0,str(ROOTTOOLS))
from upstream_compile_audit import ROOT,closed_leaf,overlaps,safe_output,context_bytes,parse_bindings
from upstream_source_inventory import source_definitions

def words(*v):return struct.pack('<'+'I'*len(v),*v)
@pytest.mark.parametrize('prefix',[[],[0x8c820000],[0x00801021,0x24420001]])
def test_first_actual_return_boundary_not_map_gap(prefix):
    body=words(*prefix,0x03e00008,0);assert closed_leaf(body+words(0x27bdffe8,0x03e00008,0),0)==body
@pytest.mark.parametrize('control',[0x0c000000,0x0040f809,0x00400008,0x42000010,0x0000000c])
def test_nonclosed_calls_coprocessor_and_syscall_rejected(control):
    assert closed_leaf(words(control,0,0x03e00008,0),0)is None
@pytest.mark.parametrize('branch',[0x10000003,0x1000fffe,0x10000002])
def test_branch_targets_outside_real_return_or_only_delay_slot_rejected(branch):
    assert closed_leaf(words(branch,0,0x03e00008,0),0)is None
def test_branch_to_terminal_return_inside_function_is_valid():
    body=words(0x10000001,0,0x03e00008,0);assert closed_leaf(body,0)==body
def test_control_inside_delay_slot_rejected():
    assert closed_leaf(words(0x10000001,0x03e00008,0),0)is None
@pytest.mark.parametrize('address,size,want',[(0xffc,4,False),(0xffc,8,True),(0x1000,4,True),(0x1004,4,True),(0x100c,8,True),(0x1010,4,False)])
def test_configured_spans_exclude_interior_and_partial_overlap(address,size,want):assert overlaps(address,size,[(0x1000,16)])is want
def test_crlf_actual_definition_offsets_and_body_hash_unchanged():
    raw=b'/* prefix */\r\nuint32 sub_80010000(void)\r\n{\r\n FUNCTION_MARKER(0x80010000u,"SCUS_942.40");\r\n return 0;\r\n}\r\n'
    fn=source_definitions('src/example.c',raw)[0];body=raw.decode()[fn['start']:fn['end']]
    assert body.encode()in raw and hashlib.sha256(body.encode()).hexdigest()==fn['body_sha256']
    assert fn['markers']==[dict(image='SCUS_942.40',address=0x80010000)]
@pytest.mark.parametrize('image',['SCUS_942.40','SCUS_942.40.DEP','MOVIE.OVL'])
def test_marker_image_identity_is_not_collapsed_to_numeric_address(image):
    body=('uint32 f(void){FUNCTION_MARKER(0x80010000u,"'+image+'");return 0;}').encode()
    assert source_definitions('src/example.c',body)[0]['markers']==[dict(image=image,address=0x80010000)]
def test_context_has_metadata_only_c89_declaration_and_no_GP_or_fake_callee():
    text=(ROOTTOOLS/'upstream_reuse_target_context.h').read_text()
    assert '#define FUNCTION_MARKER(address,module) typedef unsigned char SfUpstreamMarkerNoCode'in text
    assert 'SF_DRAFT_GP'not in text and 'asm'not in text and 'sf_native_'not in text
@pytest.mark.parametrize('maximum',[128,256,512])
def test_explicit_bounded_sizes(maximum):
    assert closed_leaf(words(0x03e00008,0),0,maximum)==words(0x03e00008,0)
@pytest.mark.parametrize('value',['bad-name=0x80110000','a=0x1234','a=0x80200000'])
def test_explicit_binding_validation(value):
    with pytest.raises(ValueError):parse_bindings([value])
def test_duplicate_binding_rejected():
    with pytest.raises(ValueError):parse_bindings(['a=0x80110000','a=0x80110004'])
@pytest.mark.parametrize('path',[ROOT/'src/new.c',ROOT/'local/../src/new.c',ROOT/'local'])
def test_output_escape_rejected(path):
    with pytest.raises(ValueError):safe_output(ROOT,path)

def test_redirected_local_root_rejected(tmp_path):
    destination=tmp_path/'tracked';destination.mkdir()
    link=tmp_path/'local'
    try:link.symlink_to(destination,target_is_directory=True)
    except OSError:pytest.skip('Directory symlinks unavailable for this host account')
    with pytest.raises(ValueError,match='must not be redirected'):safe_output(tmp_path,link/'new_output')
    assert list(destination.iterdir())==[]
