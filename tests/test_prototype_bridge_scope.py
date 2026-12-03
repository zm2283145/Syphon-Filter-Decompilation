"""Unknown prototype bodies must not leak retail-only offset references."""
import json
from pathlib import Path
import sys
import pytest

sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tools'))
import build_host

@pytest.fixture
def bridge_scope(tmp_path,monkeypatch):
    (tmp_path/'config').mkdir()
    source=tmp_path/'src/xport/recovered';source.mkdir(parents=True)
    (source/'bodies.c').write_text('''int sf_known(void){return 7;}
#ifndef SF_PROTOTYPE_19981111
int sf_retail(void){return RETAIL_ONLY_OFFSET;}
#endif
int sf_recovered_callbacks(void){return 0;}
''')
    (tmp_path/'config/behavior_recovered_functions.json').write_text(json.dumps(dict(functions=[])))
    out=tmp_path/'out';out.mkdir()
    monkeypatch.setattr(build_host,'ROOT',tmp_path)
    def run(entries,prototype=False):
        (tmp_path/'config/recovered_functions.json').write_text(json.dumps(dict(functions=entries)))
        return build_host.selected_bridge_source(out,prototype=prototype).read_text()
    return run

def retail(**changes):
    return dict(name='retail',prototype=None,host_prototype_enabled=False,
                prototype_status='unidentified_counterpart')|changes

def test_prototype_omits_only_explicitly_unsupported_bodies(bridge_scope):
    entries=[dict(name='known',prototype='0x80010000'),retail()]
    selected=bridge_scope(entries,prototype=True)
    assert 'int sf_known(void)'in selected and 'int sf_recovered_callbacks(void)'in selected
    assert 'sf_retail'not in selected and 'RETAIL_ONLY_OFFSET'not in selected
    selected=bridge_scope(entries)
    assert 'int sf_retail(void)'in selected and 'RETAIL_ONLY_OFFSET'in selected

def test_legacy_default_selection_is_preserved(bridge_scope):
    assert 'int sf_retail(void)'in bridge_scope([dict(name='retail')],prototype=True)

@pytest.mark.parametrize('value',[0,1,'false',None])
def test_ambiguous_capability_metadata_fails_closed(bridge_scope,value):
    with pytest.raises(ValueError,match='must be a boolean'):
        bridge_scope([retail(host_prototype_enabled=value)],prototype=True)

@pytest.mark.parametrize('changes',[
    dict(prototype='0x80010000'),dict(prototype_status=None),
    dict(prototype_status='matching')])
def test_supported_or_unexplained_scope_cannot_be_hidden(bridge_scope,changes):
    with pytest.raises(ValueError,match='explicitly scoped retail-only'):
        bridge_scope([retail(**changes)],prototype=True)

@pytest.mark.parametrize('status',['changed_implementation','not_targeted'])
def test_optional_counterpart_is_explicitly_retail_only(bridge_scope,status):
    entries=[dict(name='known',prototype='0x80010000'),retail(prototype_status=status)]
    selected=bridge_scope(entries,prototype=True)
    assert 'sf_retail'not in selected and 'sf_known'in selected
    assert 'RETAIL_ONLY_OFFSET'in bridge_scope(entries)

def test_original_comparison_does_not_require_an_unclaimed_prototype():
    from test_recovered import test_against_mips
    with pytest.raises(pytest.skip.Exception,match='not claimed'):
        test_against_mips(None,None,'prototype-1998-11-11',retail(),'native_layout')
