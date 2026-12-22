"""Regional forced labels follow the shared source: none missing, none left over."""
import json
from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import audit_forced_matches as audit
from matching import source_bodies

US = {f['name']: f for f in json.loads((ROOT / 'config/ps1_matching.json').read_text())['functions']}
LEDGERS = sorted((ROOT / 'regional/functions').glob('*.json'))
# Labels for instruction-emitting asm, with the macros that emit it.
ASM_LABELS = {'scratch_call_asm': 'SF_SPAD_CALL', 'load_delay_asm': 'SF_LOAD_DELAY', 'srav_asm': 'SF_SRAV',
              'gte_lzc_asm': 'SF_GTE_LZC'}


def leftover_labels(row, us_row, body):
    """Labels that neither the US row declares nor the source body supports."""
    found = set(audit.detect(body))
    uses = audit.inline_asm_uses(body)
    if audit.regional_nops(body)[1]:
        found.add('inline_nop')
    found |= {label for label, macro in ASM_LABELS.items() if any(u.startswith(macro) for u in uses)}
    return sorted(set(row.get('forced_match', [])) - set(us_row.get('forced_match', [])) - found)


@pytest.mark.parametrize('path', LEDGERS, ids=lambda p: p.stem)
def test_regional_rows_keep_the_us_forced_labels(path):
    missing = {row['name']: sorted(set(US[row['name']]['forced_match']) - set(row.get('forced_match', [])))
               for row in json.loads(path.read_text())['functions'] if US.get(row['name'], {}).get('forced_match')}
    assert not {name: labels for name, labels in missing.items() if labels}


@pytest.mark.parametrize('path', LEDGERS, ids=lambda p: p.stem)
def test_regional_rows_drop_labels_the_source_no_longer_needs(path):
    bodies = source_bodies()
    stale = {row['name']: leftover_labels(row, US.get(row['name'], {}), bodies[row['name']][1])
             for row in json.loads(path.read_text())['functions'] if row.get('forced_match')}
    assert not {name: labels for name, labels in stale.items() if labels}


def test_leftover_labels_are_found():
    row = dict(forced_match=['block_barrier'])
    assert leftover_labels(row, {}, 'void f(void) { g(); }') == ['block_barrier']
    assert leftover_labels(row, {}, 'void f(void) { do { } while (0); }') == []
    assert leftover_labels(row, dict(forced_match=['block_barrier']), 'void f(void) { g(); }') == []
    assert leftover_labels(dict(forced_match=['scratch_call_asm']), {}, 'void f(void) { SF_SPAD_CALL1(g, 1); }') == []


def test_each_build_sees_only_its_own_source_text():
    from audit_forced_matches import select_build
    text = """a
#if SF_PAL_VIDEO && !defined(SF_VERSION_PAL_E)
volatile int x;
#elif defined(SF_VERSION_NTSC_J)
japan
#else
other
#endif
#ifdef SF_PS1_MATCHING
matching
#else
port
#endif"""
    italian = select_build(text, 'SF_VERSION_PAL_I', matching=True)
    assert italian.split('\n') == ['a', 'volatile int x;', 'matching']
    assert 'volatile' not in select_build(text, 'SF_VERSION_PAL_E')
    assert 'japan' in select_build(text, 'SF_VERSION_NTSC_J') and 'other' in select_build(text)
    assert 'port' in select_build(text) and 'matching' in select_build(text)
