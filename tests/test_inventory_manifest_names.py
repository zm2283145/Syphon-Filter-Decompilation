"""Metadata names never create source entries or turn markers into verification."""
import json
from pathlib import Path
import sys
ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from inventory_functions import add_defined_manifest_names

def tree(tmp_path,source,manifests):
 (tmp_path/'src/xport').mkdir(parents=True);(tmp_path/'config').mkdir()
 (tmp_path/'src/xport/native.c').write_text(source)
 for filename,entries in manifests.items():(tmp_path/'config'/filename).write_text(json.dumps(dict(entries=entries)))
 return tmp_path
def row(address,name,**other):return dict(retail_address=hex(address),new_name=name,**other)
def entry():return dict(names=set(),evidence={'prototype_exact_unique'})

def test_existing_markerfree_definition_gets_name_without_new_entries(tmp_path):
 root=tree(tmp_path,'void sf__SpuInit(void) {}',{'source_migration.json':[row(0x80010000,'sf_SpuInit',current_name='sf__SpuInit')]})
 entries={0x80010000:entry()};keys=set(entries)
 assert add_defined_manifest_names(root,entries)==[0x80010000]
 assert set(entries)==keys and entries[0x80010000]['names']=={'_SpuInit'}
 assert entries[0x80010000]['evidence']=={'prototype_exact_unique','defined_function_name_from_manifest'}

def test_missing_definition_or_missing_address_never_adds_names_or_entries(tmp_path):
 root=tree(tmp_path,'void sf_Present(void) {}',{'source_migration.json':[row(0x80010000,'sf_Missing'),row(0x80010020,'sf_Present')]})
 entries={0x80010000:entry()}
 assert add_defined_manifest_names(root,entries)==[]and list(entries)==[0x80010000]and not entries[0x80010000]['names']

def test_latest_numeric_batch_and_significant_underscores_not_reused_old_owner(tmp_path):
 root=tree(tmp_path,'void sf__Internal(void) {}\nvoid sf_Public(void) {}',{'source_migration.json':[row(0x80010000,'sf_Public')],'symbol_updates_batch2.json':[row(0x80010000,'sf_NotFinal')],'symbol_updates_batch10.json':[row(0x80010000,'sf__Internal'),row(0x80010020,'sf_Public')]})
 entries={0x80010000:entry(),0x80010020:entry()};add_defined_manifest_names(root,entries)
 assert entries[0x80010000]['names']=={'_Internal'}and entries[0x80010020]['names']=={'Public'}

def test_conflicting_marker_blocks_name_but_commented_marker_is_ignored(tmp_path):
 root=tree(tmp_path,'void sf_Wrong(void) { FUNCTION_MARKER(0x80010020u, "SCUS_942.40"); }\nvoid sf_Right(void) { /* FUNCTION_MARKER(0x80010020u, "SCUS_942.40") */ }',{'source_migration.json':[row(0x80010000,'sf_Wrong'),row(0x80010040,'sf_Right')]})
 entries={0x80010000:entry(),0x80010040:entry()};assert add_defined_manifest_names(root,entries)==[0x80010040]
 assert not entries[0x80010000]['names']and entries[0x80010040]['names']=={'Right'}

def test_repeated_run_does_not_change_existing_labels_or_counts(tmp_path):
 root=tree(tmp_path,'void sf_Name(void) {}',{'source_migration.json':[row(0x80010000,'sf_Name')]})
 entries={0x80010000:dict(names={'Name'},evidence={'source_definition'})};assert add_defined_manifest_names(root,entries)==[]
 assert entries[0x80010000]==dict(names={'Name'},evidence={'source_definition'})

def test_noncanonical_and_mixed_images_never_count_as_markerfree_main(tmp_path):
 source='''void sf_Dep(void) { FUNCTION_MARKER(0x80010000u, "SCUS_942.40.DEP"); }
void sf_Overlay(void) { FUNCTION_MARKER(0x80010020u, "INIT.OVL"); }
void sf_Mixed(void) { FUNCTION_MARKER(0x80010040u, "SCUS_942.40"); FUNCTION_MARKER(0x80010040u, "SCUS_942.40.DEP"); }
void sf_Dynamic(void) { FUNCTION_MARKER(0x80010080u, unknown_image); }
void sf_RealNative(void) {}'''
 root=tree(tmp_path,source,{'source_migration.json':[row(0x80010000,'sf_Dep'),row(0x80010020,'sf_Overlay'),row(0x80010040,'sf_Mixed'),row(0x80010060,'sf_RealNative'),row(0x80010080,'sf_Dynamic')]})
 entries={a:entry()for a in[0x80010000,0x80010020,0x80010040,0x80010060,0x80010080]}
 assert add_defined_manifest_names(root,entries)==[0x80010060]
 assert all(not entries[a]['names']for a in[0x80010000,0x80010020,0x80010040,0x80010080])
 assert entries[0x80010060]['names']=={'RealNative'}
