import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))

import audit_forced_matches as audit  # noqa: E402
from overlay_inventory import load_inventory  # noqa: E402


def test_repository_forced_rows_are_declared():
    errors, totals, _ = audit.audit()
    assert errors == []
    assert totals['MAIN C clean'][0] > 0


def test_detectors_flag_steering_constructs():
    assert audit.detect('void f(void) { __asm__(""); }') == ['asm_barrier']
    assert audit.detect('void f(void) { register int x asm("$2"); }') == ['register_hint']
    assert audit.detect('void f(void) { volatile int x; }') == ['volatile']
    assert audit.detect('void f(void) { do { } while (0); }') == ['block_barrier']
    assert audit.detect('void f(int *p) { do { p++; } while (*p); }') == []
    assert audit.detect('void f(void) { /* volatile in a comment */ int x = 0; }') == []


def test_grandfathered_rows_are_credited_rows():
    rows = json.loads((ROOT / 'config/forced_match_grandfathered.json').read_text())['rows']
    main = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    names = {row['name'] for row in main['functions']}
    for units in load_inventory('config/overlay_matching.json', ROOT)['versions'].values():
        names |= {row['name'] for unit in units for row in unit['functions']}
    assert rows == sorted(rows) and set(rows) <= names