"""Source evidence stays separate from image identity and verification credit."""
import hashlib
import json
from pathlib import Path
import subprocess
import sys
import pytest
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from upstream_source_inventory import census,git_source_snapshot,git_project_sources,source_definitions

def config(functions=()):return dict(text_start='0x80010000',text_end_exclusive='0x80020000',functions=list(functions))
def snapshot(text):return dict(commit='fixture',files={'src/a.c':text.encode()})

def test_CRLF_offsets_and_hashes_preserve_actual_body_text():
 raw=b'/* heading */\r\nunsigned sub_80010000(void)\r\n{\r\n FUNCTION_MARKER(0x80010000u, "SCUS_942.40");\r\n return 0;\r\n}\r\n'
 item=source_definitions('src/a.c',raw)[0];body=raw.decode()[item['start']:item['end']]
 assert '\r\n'in body and item['body_sha256']==hashlib.sha256(body.encode()).hexdigest()
 assert item['markers']==[dict(address=0x80010000,image='SCUS_942.40')]
 assert item['identifier_address_hint']==0x80010000 and 'body'not in item

def test_images_duplicates_and_numeric_keys_are_distinct():
 text='''void A(void) { FUNCTION_MARKER(0x80010000u, "SCUS_942.40"); }
void B(void) { FUNCTION_MARKER(0x80010000u, "SCUS_942.40"); }
void C(void) { FUNCTION_MARKER(0x80010000u, "INIT.OVL"); }'''
 report=census(snapshot(text),config());s=report['source'];core=report['main_core_source_worklist']
 assert s['marker_definitions']==3 and s['unique_image_address_keys']==2 and s['unique_numeric_marker_addresses']==1
 assert s['duplicate_image_address_keys']==1 and s['duplicate_definition_excess']==1
 assert core['marker_addresses']==1 and core['remaining_marked_main_addresses']==1

def test_identifier_hint_never_receives_an_implied_image():
 text='void sub_80010004(void) {}\nvoid Overlay(void) { FUNCTION_MARKER(0x80010004u, "INIT.OVL"); }'
 items=source_definitions('src/a.c',text.encode());assert items[0]['markers']==[]
 report=census(snapshot(text),config());core=report['main_core_source_worklist']
 assert core['marker_addresses']==0 and core['identifier_hints_inside_numeric_bounds']==1 and core['remaining_hint_only_addresses']==1
 assert report['verification']['unchanged_upstream_compiled_count']is None and report['verification']['new_matching_credit']==0

def test_macro_template_is_not_an_independent_C_function():
 text='#define XPORT_LINK_STUB(symbol,address,image) '+chr(92)+'\n'+' unsigned symbol() { FUNCTION_MARKER(address,image); abort(); return 0; }\nXPORT_LINK_STUB(sub_80010000,0x80010000u,"SCUS_942.40")\n'
 report=census(snapshot(text),config())
 assert report['source']['macro_templates']==1 and report['source']['c_definitions']==0
 assert report['placeholders']['link_stub_macros']==1 and report['main_core_source_worklist']['unique_marker_or_hint_addresses']==0

def test_abort_guards_constant_returns_and_empty_bodies_not_all_stubs():
 text='''void sub_80010000(void) { fprintf(stderr,"Untranslated native boundary test"); abort(); }
void sub_80010004(void) { abort(); }
void sub_80010008(int x) { if(x) abort(); }
int sub_8001000C(void) { return 0; }
void sub_80010010(void) {}'''
 report=census(snapshot(text),config());p=report['placeholders'];core=report['main_core_source_worklist']
 assert p['explicit_abort_boundaries']==2 and p['contains_abort_calls']==3
 assert p['constant_return_only']==1 and p['empty_bodies']==1
 assert core['remaining_non_abort_source_addresses']==3 and core['remaining_explicit_abort_only']==2

def test_configured_span_interior_is_excluded_but_end_is_not():
 text='\n'.join('void sub_'+f'{a:08X}'+'(void) {}'for a in[0x80010000,0x80010004,0x80010008])
 report=census(snapshot(text),config([dict(address='0x80010000',size=8)]),{0x80010008})
 core=report['main_core_source_worklist'];assert core['excluded_existing_addresses']==2 and core['remaining_non_abort_source_addresses']==1
 assert core['current_manifest_named_worklist_addresses']==1

def test_DEP_context_is_not_silently_merged_with_main():
 text='void Dep(void) { FUNCTION_MARKER(0x80010000u,"SCUS_942.40.DEP"); }'
 report=census(snapshot(text),config());core=report['main_core_source_worklist']
 assert core['marker_addresses']==0 and core['separate_DEP_context_addresses']==1 and core['unique_marker_or_hint_addresses']==0

def test_comment_and_quoted_marker_text_are_not_image_associations():
 text='''/* FUNCTION_MARKER(0x80010000u,"SCUS_942.40") */
void sub_80010008(void) { puts("FUNCTION_MARKER(0x80010008u, \\"SCUS_942.40\\")"); }'''
 item=source_definitions('src/a.c',text.encode())[0];assert item['markers']==[]

@pytest.mark.parametrize('functions',[[dict(address='0x80010000',size=0)], [dict(address='0x80010000',size=-4)], [dict(address='0x80010000',size=8),dict(address='0x80010004',size=4)]])
def test_invalid_or_overlapping_config_spans_fail_closed(functions):
 with pytest.raises(ValueError):census(snapshot('void A(void) {}'),config(functions))

def test_Git_snapshot_preserves_source_bytes_and_project_is_metadata_only(tmp_path):
 root=tmp_path/'repo';root.mkdir();(root/'src/platform/win').mkdir(parents=True)
 raw=b'void sub_80010000(void)\r\n{\r\n}\r\n';(root/'src/a.c').write_bytes(raw);(root/'src/a.h').write_bytes(b'void A(void);\n')
 project=b'<Project xmlns="http://schemas.microsoft.com/developer/msbuild/2003"><ItemGroup><ClCompile Include="..\\..\\a.c" /><ClCompile Include="..\\..\\external.c"><ExcludedFromBuild Condition="fixture">true</ExcludedFromBuild></ClCompile></ItemGroup></Project>'
 (root/'src/platform/win/SF.vcxproj').write_bytes(project)
 def git(*args):return subprocess.run(['git','-c','core.autocrlf=false','-c','commit.gpgsign=false','-c','core.hooksPath='+str(root/'no-hooks'),*args],cwd=root,check=True,capture_output=True)
 git('init','-q');git('add','src');git('-c','user.name=Fixture','-c','user.email=fixture@example.invalid','commit','-qm','authored source fixture')
 snap=git_source_snapshot(root,'HEAD');assert snap['files']['src/a.c']==raw and len(snap['files'])==2
 metadata=git_project_sources(root,snap['commit'],snap['files']);assert metadata['snapshot_C_files_listed']==1 and metadata['compile_entries']==2
 assert metadata['source_items'][1]['exclusions']==[dict(condition='fixture',value='true')]
 assert census(snap,config())['verification']['behavior_verified_upstream_count']is None
