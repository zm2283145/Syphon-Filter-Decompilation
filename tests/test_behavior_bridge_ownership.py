"""Production behavior source ownership without original inputs or a compiler."""
import json
from pathlib import Path
import sys
import pytest

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
import build_host


@pytest.fixture
def bridge_case(tmp_path,monkeypatch):
    (tmp_path/'config').mkdir();(tmp_path/'src/xport/recovered').mkdir(parents=True)
    (tmp_path/'src/xport/recovered/callbacks.c').write_text('int sf_recovered_callbacks(void){return 0;}\n')
    source=tmp_path/'src/xport/recovered/state.c';source.write_text('int sf_state(void){return 7;}\n')
    (tmp_path/'config/recovered_functions.json').write_text(json.dumps(dict(functions=[])))
    record=dict(name='state',guest_candidate_source='src/xport/recovered/state.c',matching=False,
                matching_slot_eligible=False,production_guest_enabled=True)
    monkeypatch.setattr(build_host,'ROOT',tmp_path)
    out=tmp_path/'out';out.mkdir()
    def run(**kwargs):
        (tmp_path/'config/behavior_recovered_functions.json').write_text(json.dumps(dict(functions=[record])))
        return build_host.selected_bridge_source(out, **kwargs).read_text()
    return tmp_path,record,run


def test_production_behavior_selects_the_canonical_body_once(bridge_case):
    _,_,run=bridge_case;source=run()
    assert source.count('int sf_state(void)')==1 and 'return 7;' in source


def test_another_definition_cannot_silently_override_the_owner(bridge_case):
    root,_,run=bridge_case
    (root/'src/xport/other.c').write_text('int sf_state(void){return 9;}\n')
    with pytest.raises(ValueError,match='Unexpected production behavior owner'):run()


def test_missing_body_fails_selection(bridge_case):
    root,_,run=bridge_case
    (root/'src/xport/recovered/state.c').write_text('/* no implementation */\n')
    with pytest.raises(ValueError,match='Missing verified implementations'):run()


def test_test_only_source_cannot_claim_production_ownership(bridge_case):
    root,record,run=bridge_case
    (root/'test_only.c').write_text('int sf_state(void){return 7;}\n');record['guest_candidate_source']='test_only.c'
    with pytest.raises(ValueError,match='existing port source'):run()


@pytest.mark.parametrize('field,value',[('matching',True),('matching_slot_eligible',True),('production_guest_enabled','yes')])
def test_ambiguous_classification_fails_closed(bridge_case,field,value):
    _,record,run=bridge_case;record[field]=value
    with pytest.raises(ValueError):run()


def test_same_name_cannot_be_both_exact_and_behavior_only(bridge_case):
    root,_,run=bridge_case
    (root/'config/recovered_functions.json').write_text(json.dumps(dict(functions=[dict(name='state')])))
    with pytest.raises(ValueError,match='classifications overlap'):run()


@pytest.mark.parametrize('enabled',[True,'yes'])
def test_inactive_profile_cannot_hide_invalid_production_metadata(bridge_case,enabled):
    _,record,run=bridge_case;record.update(host_profile_required='real_root0',production_guest_enabled=enabled)
    with pytest.raises(ValueError):run()


def test_valid_host_only_root0_record_stays_opt_in(bridge_case):
    _,record,run=bridge_case;record.update(host_profile_required='real_root0',production_guest_enabled=False)
    assert 'sf_state' not in run()


@pytest.mark.parametrize('getter_present',[False,True])
def test_xa_selects_its_existing_reference_only_getter(bridge_case,getter_present):
    root,_,run=bridge_case
    (root/'config/recovered_functions.json').write_text(json.dumps(
        dict(functions=[dict(name='SysSoundIsXAPlaying')])))
    body='int sf_SysSoundIsXAPlaying(void){return sub_800C60B4()&255;}\n'
    if getter_present:body+='int sub_800C60B4(void){return 19;}\n'
    (root/'src/xport/audio.c').write_text(body)
    if not getter_present:
        with pytest.raises(ValueError,match='Missing verified implementations'):run()
    else:
        selected=run()
        assert selected.count('int sub_800C60B4(void)')==1 and 'return 19;' in selected


LINEAR3_DEPENDENCIES = (
    'sf_math_linear3_provider', 'sub_800DA628', 'sf_da628_magnitude',
    'sf_da628_maximum', 'sf_da628_shift')


@pytest.mark.parametrize('missing', LINEAR3_DEPENDENCIES)
def test_linear3_requires_each_existing_production_dependency(bridge_case, missing):
    root, _, run = bridge_case
    (root/'config/recovered_functions.json').write_text(json.dumps(
        dict(functions=[dict(name='EGSMathINT_SolveLinear3VectorEquationForParameters')])))
    names = ('sf_EGSMathINT_SolveLinear3VectorEquationForParameters',
             *LINEAR3_DEPENDENCIES)
    (root/'src/xport/math.c').write_text('\n'.join(
        'int '+name+'(void){return 1;}' for name in names if name != missing))
    with pytest.raises(ValueError, match='Missing verified implementations'):
        run()


def test_linear3_contract_does_not_select_the_production_backend(bridge_case):
    root, _, run = bridge_case
    (root/'config/recovered_functions.json').write_text(json.dumps(
        dict(functions=[dict(name='EGSMathINT_SolveLinear3VectorEquationForParameters')])))
    (root/'src/xport/math.c').write_text(
        'int sf_EGSMathINT_SolveLinear3VectorEquationForParameters(void){return 1;}')
    source = run(linear3_contract=True)
    assert 'sf_EGSMathINT_SolveLinear3VectorEquationForParameters' in source
    assert all(name not in source for name in LINEAR3_DEPENDENCIES)


VALUE_ROOT_DEPENDENCIES = ('sf_math_square_root12_provider', 'sf_math_square_root0_provider')


@pytest.mark.parametrize('missing', VALUE_ROOT_DEPENDENCIES)
def test_value_roots_require_existing_production_boundaries(bridge_case, missing):
    root, _, run = bridge_case
    (root/'config/recovered_functions.json').write_text(json.dumps(
        dict(functions=[dict(name='EGSMathFIX_ValueSquareRoot'),
                        dict(name='EGSMathINT_ValueSquareRoot')])))
    names = ('sf_EGSMathFIX_ValueSquareRoot', 'sf_EGSMathINT_ValueSquareRoot',
             *VALUE_ROOT_DEPENDENCIES)
    (root/'src/xport/math.c').write_text('\n'.join(
        'int '+name+'(void){return 1;}' for name in names if name != missing))
    with pytest.raises(ValueError, match='Missing verified implementations'):
        run()


def test_value_root_contract_excludes_production_boundaries(bridge_case):
    root, _, run = bridge_case
    (root/'config/recovered_functions.json').write_text(json.dumps(
        dict(functions=[dict(name='EGSMathFIX_ValueSquareRoot'),
                        dict(name='EGSMathINT_ValueSquareRoot')])))
    (root/'src/xport/math.c').write_text(
        'int sf_EGSMathFIX_ValueSquareRoot(void){return 1;}\n'
        'int sf_EGSMathINT_ValueSquareRoot(void){return 1;}\n')
    selected = run(value_root_contract=True)
    assert all(name not in selected for name in VALUE_ROOT_DEPENDENCIES)


TRIG_DEPENDENCIES = ('sf_math_arctan_provider', 'sf_math_sin_provider', 'sf_math_cos_provider')
TRIG_CALLERS = ('EGSMath_ValueArctan', 'EGSMath_ValueSin', 'EGSMath_ValueCos')


@pytest.mark.parametrize('missing', TRIG_DEPENDENCIES)
def test_trig_callers_require_existing_production_boundaries(bridge_case, missing):
    root, _, run = bridge_case
    (root/'config/recovered_functions.json').write_text(json.dumps(
        dict(functions=[dict(name=name) for name in TRIG_CALLERS])))
    names = (*(('sf_' + name) for name in TRIG_CALLERS), *TRIG_DEPENDENCIES)
    (root/'src/xport/math.c').write_text('\n'.join(
        'int '+name+'(void){return 1;}' for name in names if name != missing))
    with pytest.raises(ValueError, match='Missing verified implementations'):
        run()


def test_trig_contract_excludes_only_its_production_boundaries(bridge_case):
    root, _, run = bridge_case
    (root/'config/recovered_functions.json').write_text(json.dumps(
        dict(functions=[dict(name=name) for name in (*TRIG_CALLERS, 'EGSMathFIX_ValueSquareRoot')])))
    names = (*(('sf_' + name) for name in TRIG_CALLERS), 'sf_EGSMathFIX_ValueSquareRoot',
             *VALUE_ROOT_DEPENDENCIES)
    (root/'src/xport/math.c').write_text('\n'.join('int '+name+'(void){return 1;}' for name in names))
    selected = run(trig_caller_contract=True)
    assert all(name not in selected for name in TRIG_DEPENDENCIES)
    assert all(name in selected for name in VALUE_ROOT_DEPENDENCIES)
