"""Original-symbol spellings remain distinct inside the sf_ guest namespace."""
from pathlib import Path
import re
import sys
import pytest

ROOT=Path(__file__).resolve().parents[1]
sys.path.insert(0,str(ROOT/'tools'))
from organize_xport import functions,guest_symbol_name,replace_identifiers

@pytest.mark.parametrize('symbol,expected',[
    ('_SsInit','sf__SsInit'),('SsInit','sf_SsInit'),
    ('_SpuInit','sf__SpuInit'),('SpuInit','sf_SpuInit'),
    ('main','sf_main'),('__main','sf___main'),
    ('__floatsidf','sf___floatsidf'),('_padSioRW','sf__padSioRW')])
def test_full_original_spelling_is_preserved(symbol,expected):
    assert guest_symbol_name(symbol)==expected

@pytest.mark.parametrize('invalid',[None,'','a b','a;b','0name','call()','a/b','x.y'])
def test_invalid_or_multiple_map_symbols_fail_closed(invalid):
    with pytest.raises(ValueError,match='original C identifier'):
        guest_symbol_name(invalid)

def test_all_significant_underscore_counts_remain_distinct():
    names=['name','_name','__name','___name']
    assert len({guest_symbol_name(n)for n in names})==len(names)

def test_colliding_public_and_internal_pairs_are_renamed_once():
    before='''typedef unsigned int uint32;
void sf_SpuInit(int mode) { backend(mode); }
uint32 sf_SsInit(void) { return configure_voices(); }
void sub_800F2BC4(void) { sf_SpuInit(0); }
uint32 sub_800F2B84(void) { sub_800F2BC4(); return sf_SsInit(); }
void caller(void) { sub_800F2B84(); sf_SpuInit(1); }
'''
    mapping={'sf_SpuInit':'sf__SpuInit','sf_SsInit':'sf__SsInit',
             'sub_800F2BC4':'sf_SpuInit','sub_800F2B84':'sf_SsInit'}
    after=replace_identifiers(before,mapping)
    assert 'void sf__SpuInit(int mode) { backend(mode); }' in after
    assert 'uint32 sf__SsInit(void) { return configure_voices(); }' in after
    assert 'void sf_SpuInit(void) { sf__SpuInit(0); }' in after
    assert 'uint32 sf_SsInit(void) { sf_SpuInit(); return sf__SsInit(); }' in after
    assert 'void caller(void) { sf_SsInit(); sf__SpuInit(1); }' in after
    assert len(functions(after))==len(functions(before))==5
    assert len({f['name']for f in functions(after)})==5
    assert not re.search(r'\bsub_800F2B(?:84|C4)\b',after)

def test_comments_strings_and_authored_shared_helper_are_not_rebound():
    before='''/* sf_SsInit sub_800F2B84 */
const char *note = "sf_SpuInit sub_800F2BC4";
unsigned sf_native_clear_sequence(unsigned initial_result) { return initial_result; }
void sf_StopMusicUnderscore(void) { (void)sf_native_clear_sequence(0); }
void caller(void) { sf_SpuInit(0); }
'''
    after=replace_identifiers(before,{'sf_SpuInit':'sf__SpuInit','sub_800F2BC4':'sf_SpuInit'})
    assert '/* sf_SsInit sub_800F2B84 */' in after
    assert '"sf_SpuInit sub_800F2BC4"' in after
    assert 'void sf_StopMusicUnderscore(void) { (void)sf_native_clear_sequence(0); }' in after
    assert 'void caller(void) { sf__SpuInit(0); }' in after
    assert {f['name']for f in functions(after)}=={'sf_native_clear_sequence','sf_StopMusicUnderscore','caller'}
