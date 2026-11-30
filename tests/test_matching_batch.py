"""Synthetic queue conflicts and readiness; no original inputs or compiler."""
import copy
import json
from pathlib import Path
import subprocess
import sys

import pytest

HERE=Path(__file__).resolve().parent
TOOL=next(p for p in [HERE/'matching_batch.py',HERE.parent/'tools/matching_batch.py'] if p.is_file())
sys.path.insert(0,str(TOOL.parent))
import matching_batch as tool


def package(identifier='first',name='foo',address=0x80020000,size=32):
    return (identifier+'.json',dict(package=dict(id=identifier,unit='SCUS_942_40_MAIN'),
        functions=[dict(name=name,ps1=[dict(variant='retail-1.0',status='exact',address=hex(address),size=size,target_sha256='a'*64)],
                        native=dict(status='passed'),guest=dict(status='passed'),dispatch=dict(status='passed'),
                        unverified_dependencies=[])]))


def config(known=None):
    return dict(version='SCUS_942.40_MAIN',functions=known or [],text_start='0x80010000',text_end_exclusive='0x80100000')


def test_whole_related_package_is_not_split_to_fill_batch():
    a=package();b=package('second','bar',0x80020100)
    b[1]['functions'].append(copy.deepcopy(b[1]['functions'][0]))
    b[1]['functions'][-1].update(name='baz');b[1]['functions'][-1]['ps1'][0]['address']='0x80020200'
    plan=tool.make_plan([a,b],config(),max_functions=2)
    assert [(x['packages'],x['new_functions']) for x in plan['batches']]==[(['second'],2),(['first'],1)]


@pytest.mark.parametrize('offset,name',[(16,'bar'),(64,'foo')])
def test_queue_overlapping_span_or_repeated_name_blocks_both(offset,name):
    result=tool.make_plan([package(),package('second',name,0x80020000+offset)],config())
    assert result['batches']==[]
    assert all(row['state']=='blocked' for row in result['packages'])


def test_adjacent_spans_are_independent():
    result=tool.make_plan([package(),package('second','bar',0x80020020)],config())
    assert result['batches'][0]['new_bytes']==64


@pytest.mark.parametrize('change',[dict(name='different'),dict(size=36),dict(target_sha256='b'*64)])
def test_configured_name_span_or_fingerprint_conflict_blocks(change):
    known=dict(name='foo',address='0x80020000',size=32,target_sha256='a'*64);known.update(change)
    assert tool.make_plan([package()],config([known]))['packages'][0]['state']=='blocked'


def test_configured_exact_record_is_not_counted_twice():
    known=dict(name='foo',address='0x80020000',size=32,target_sha256='a'*64)
    result=tool.make_plan([package()],config([known]))
    assert result['batches']==[] and result['packages'][0]['state']=='configured'
    assert result['packages'][0]['new_bytes']==0


@pytest.mark.parametrize('area',['native','guest','dispatch'])
def test_missing_behavior_comparison_does_not_enter_review_batch(area):
    value=package();value[1]['functions'][0][area]['status']='pending'
    assert not tool.make_plan([value],config())['batches']


def test_other_unit_and_nonmatching_variant_do_not_enter_batch():
    wrong=package();wrong[1]['package']['unit']='OVERLAY'
    assert tool.make_plan([wrong],config())['packages'][0]['state']=='blocked'
    pending=package();pending[1]['functions'][0]['ps1'][0]['status']='not_exact'
    assert not tool.make_plan([pending],config())['batches']


def test_outside_scope_and_oversized_package_blocked():
    assert not tool.make_plan([package(address=0x80100000)],config())['batches']
    value=package();value[1]['functions']*=2
    assert not tool.make_plan([value],config(),max_functions=1)['batches']


def test_explicit_dependency_contract_remains_visible():
    value=package();value[1]['functions'][0]['unverified_dependencies']=['sdk_math']
    result=tool.make_plan([value],config())
    assert result['packages'][0]['contracts']==['sdk_math']
    assert result['packages'][0]['state']=='ready_for_review'
    assert 'No sources merged or progress awarded' in result['scope']


def test_cli_invalid_handoff_fails_before_output(tmp_path):
    path=tmp_path/'handoff.json';path.write_text(json.dumps(dict(schema_version=999)))
    run=subprocess.run([sys.executable,str(TOOL),str(path)],capture_output=True,text=True)
    assert run.returncode==2 and not run.stdout and 'error:' in run.stderr


def test_duplicate_package_and_invalid_batch_limit_rejected():
    with pytest.raises(ValueError,match='Duplicate'):tool.make_plan([package(),package()],config())
    with pytest.raises(ValueError,match='positive'):tool.make_plan([],config(),max_functions=0)


@pytest.mark.parametrize('second',[
    '@pytest.fixture\ndef same(): pass',
    '@pytest.fixture(name="same")\ndef differently_named(): pass'])
def test_static_fixture_shadowing_detected(tmp_path,second):
    path=tmp_path/'conftest.py';path.write_text('@pytest.fixture(scope="session")\ndef same(): pass\n'+second+'\n')
    with pytest.raises(ValueError,match='Duplicate fixture'):tool.check_fixture_names(path)


def test_distinct_exported_fixture_names_accepted(tmp_path):
    path=tmp_path/'conftest.py';path.write_text('@pytest.fixture\ndef one(): pass\n@pytest.fixture(name="two")\nasync def other(): pass\n')
    assert tool.check_fixture_names(path)==2


def test_dynamic_fixture_name_fails_closed(tmp_path):
    path=tmp_path/'conftest.py';path.write_text('@pytest.fixture(name=chosen_name)\ndef one(): pass\n')
    with pytest.raises(ValueError,match='dynamic fixture name'):tool.check_fixture_names(path)


def test_real_report_precedes_tests_that_validate_its_scope():
    plan=tool.make_plan([package()],config())
    commands=plan['batches'][0]['publication_gates_once_per_batch']
    report=commands.index(['python','tools/matching.py','--no-cache'])
    tests=commands.index(['python','-m','pytest','-q'])
    verify=commands.index(['python','tools/matching.py','--verify'])
    assert report<tests<verify


@pytest.mark.parametrize('unit',['SCUS_942.40_MAIN','SCUS_942_40_MAIN'])
def test_configured_unit_and_legacy_spelling_are_consistent(unit):
    value=package();value[1]['package']['unit']=unit
    result=tool.make_plan([value],config())
    assert result['unit']=='SCUS_942.40_MAIN' and result['packages'][0]['state']=='ready_for_review'


def test_prototype_and_other_unit_fail_clearly():
    with pytest.raises(ValueError,match='retail-1.0'):tool.make_plan([package()],config(),variant='prototype-1998-11-11')
    with pytest.raises(ValueError,match='configured report'):tool.make_plan([package()],config(),unit='OVERLAY')


def binding(value,name,address,kind='data',size=4):
    key='data' if kind=='data' else 'unverified_dependencies'
    value[1].setdefault(key,[]).append(dict(name=name,size=size,bindings=[dict(variant='retail-1.0',status='bound',address=hex(address))]))


@pytest.mark.parametrize('kind',['data','dependency'])
def test_disjoint_functions_still_block_cross_package_binding_disagreement(kind):
    a=package();b=package('second','bar',0x80020100)
    binding(a,'shared',0x80110000,kind);binding(b,'shared',0x80110004,kind)
    result=tool.make_plan([a,b],config())
    assert not result['batches'] and all(r['state']=='blocked' for r in result['packages'])


def test_binding_disagreement_with_current_config_blocked():
    value=package();binding(value,'shared',0x80110000)
    current=config();current['global_symbols']=[dict(name='shared',address='0x80110004',size=4)]
    assert tool.make_plan([value],current)['packages'][0]['state']=='blocked'


@pytest.mark.parametrize('kind',['data','dependency'])
def test_binding_into_another_queued_function_is_blocked(kind):
    a=package();b=package('second','bar',0x80020100)
    binding(b,'wrong_identity',0x80020004,kind)
    assert all(r['state']=='blocked' for r in tool.make_plan([a,b],config())['packages'])


def test_agreed_binding_shared_without_false_conflict():
    a=package();b=package('second','bar',0x80020100)
    binding(a,'shared',0x80110000);binding(b,'shared',0x80110000)
    assert all(r['state']=='ready_for_review' for r in tool.make_plan([a,b],config())['packages'])


def test_overlapping_views_and_extent_differences_remain_explicit_review_items():
    a=package();b=package('second','bar',0x80020100)
    binding(a,'shared',0x80110000,size=8);binding(b,'shared',0x80110000,size=4)
    binding(b,'subview',0x80110004,size=4)
    result=tool.make_plan([a,b],config())
    assert all(r['binding_reviews'] and r['state']=='ready_for_review' for r in result['packages'])
