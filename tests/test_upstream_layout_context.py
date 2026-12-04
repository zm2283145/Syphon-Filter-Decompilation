"""Source-layout cleanup preserves bodies, helper ownership and project inclusion."""
from pathlib import Path
import collections,hashlib,json,re,sys,xml.etree.ElementTree as ET
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from organize_xport import functions,masked_c

def source_definitions():
    entries=collections.defaultdict(list)
    for path in(ROOT/'src/xport').rglob('*.c'):
        text=path.read_text(encoding='utf-8-sig')
        for function in functions(text):
            body=text[function['start']:function['end']]
            entries[function['name']].append(dict(path=path.relative_to(ROOT).as_posix(),body=body,
                static=bool(re.search(r'\bstatic\b',body[:body.index('{')]))))
    return entries

def test_historical_moved_functions_do_not_call_another_tus_private_helper():
    manifest=json.loads((ROOT/'config/source_migration.json').read_text());definitions=source_definitions()
    for entry in manifest['entries']:
        if not entry['moved_definitions']:continue
        name=entry.get('current_name',entry['new_name'])
        for caller in definitions[name]:
            for callee in set(re.findall(r'\b(\w+)\s*\(',masked_c(caller['body']))):
                owners=definitions.get(callee,[])
                assert not owners or any(not o['static']or o['path']==caller['path']for o in owners),(name,callee,owners)

def test_repaired_helpers_have_one_retained_owner_and_unchanged_body():
    manifest=json.loads((ROOT/'config/source_layout_context_repairs.json').read_text());definitions=source_definitions()
    for entry in manifest['entries']:
        owners=definitions[entry['name']]
        assert len(owners)==1 and owners[0]['path']==entry['owner']and not owners[0]['static']
        actual=owners[0]['body'][owners[0]['body'].index('{'):]
        assert hashlib.sha256(actual.encode()).hexdigest()==entry['sole_definition'].get('current_body_sha256',entry['sole_definition']['body_sha256'])
        assert entry['external_name_collision_count']==0
    declarations=(ROOT/'src/xport/game_draft.h').read_text()
    assert 'sint32 sf_file_cancel_core(sint8 mode, uint32 reset_handle, uint32 disposing);'in declarations
    assert 'uint32 sf_native_clip_quotient(uint32 product, uint32 divisor);'in declarations
    assert 'void sf_draft_geometry_8004C654_stage1(sint32 input1, sint32 *output2);'in declarations

def test_direct_source_path_moves_keep_existing_complete_c_bodies():
    manifest=json.loads((ROOT/'config/source_layout_upstream_cleanup.json').read_text());definitions=source_definitions()
    exact={int(f['retail'],16)for f in json.loads((ROOT/'config/recovered_functions.json').read_text())['functions']if f.get('retail')}
    assert manifest['historical_initial_migration']['direct_path_definitions']==6
    assert manifest['historical_initial_migration']['prefix_inferred_definitions']==62
    assert manifest['confirmed_relative_path_catalog_lower_bound']==35
    for entry in manifest['entries']:
        assert entry['source_attribution']=='direct_compiled_assertion_filename_argument'
        if int(entry['retail_entry'],16)in exact and not definitions.get(entry['functions'][0]['name']):
            continue  # draft retired: the byte-exact C body (config/recovered_functions.json) supersedes it
        owners=definitions[entry['functions'][0]['name']]
        assert len(owners)==1 and owners[0]['path']==entry['new_location']
        assert hashlib.sha256(owners[0]['body'].encode()).hexdigest()==entry.get('current_body_sha256',entry['body_sha256'])
        assert entry['bounds']['bounded_cfg_and_frame_review']
        assert all(a['filename_argument']=='a2'and a['filename_argument_flow_checked']and isinstance(a['source_line'],int)for a in entry['assertions'])
        assert not entry['physical_move_review']['file_local_static_dependencies']

def test_every_new_source_path_is_compiled_once_in_the_production_project():
    manifest=json.loads((ROOT/'config/source_layout_upstream_cleanup.json').read_text());project=ET.parse(ROOT/'src/xport/platform/win/SF.vcxproj')
    includes=[n.attrib['Include'].lower()for n in project.getroot().iter()if n.tag.split('}')[-1]=='ClCompile'and'Include'in n.attrib]
    assert len(includes)==len(set(includes))
    for include in manifest['project_new_compile_includes']:assert includes.count(include.lower())==1

def test_production_configurations_resolve_shared_reuse_headers():
    project_path=ROOT/'src/xport/platform/win/SF.vcxproj'
    project=ET.parse(project_path)
    headers=set()
    reuse=json.loads((ROOT/'config/upstream_named_reuse.json').read_text())
    for owner in reuse['current_guest_definitions']:
        text=(ROOT/owner['path']).read_text()
        headers.update(re.findall(r'^#include "(sf/[^\"]+)"',text,re.M))
    assert headers
    settings=[node for node in project.getroot().iter()if node.tag.split('}')[-1]=='AdditionalIncludeDirectories']
    assert settings
    for setting in settings:
        directories=[]
        for value in setting.text.split(';'):
            if value.startswith('$(ProjectDir)'):
                directories.append((project_path.parent/value.removeprefix('$(ProjectDir)').replace('\\','/')).resolve())
        assert all(any((directory/header).is_file()for directory in directories)for header in headers)
