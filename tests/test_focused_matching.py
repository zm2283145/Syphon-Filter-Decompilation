from pathlib import Path
import sys

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
from check_matching_change import affected_functions, call_graph


def test_parent_selection_handles_recursion_and_ignores_comments_and_strings(tmp_path):
    directory = tmp_path / 'src/main'
    directory.mkdir(parents=True)
    (directory / 'example.c').write_text('''/* SF1 unit: example */
int Child(void) { return 1; }
int Parent(void) { return Child(); }
int Grandparent(void) { return Parent(); }
int Recursive(void) { return Recursive() + Child(); }
int Unrelated(void) { /* Child(); */ const char *s="Parent()"; return 0; }
''')
    graph = call_graph(tmp_path)
    assert graph['Parent'] == {'Child'} and graph['Unrelated'] == set()
    assert affected_functions(graph, ['Child']) == ['Child', 'Grandparent', 'Parent', 'Recursive']
    assert affected_functions(graph, ['Parent']) == ['Grandparent', 'Parent']
    with pytest.raises(ValueError, match='No recovered body'):
        affected_functions(graph, ['Missing'])


def test_current_position_helper_includes_real_frame_callers():
    selected = affected_functions(call_graph(ROOT), ['EGSMath_VectorINTtoFIX'])
    assert {'EGSMath_VectorINTtoFIX', 'CameraUpdatePositionState', 'CameraUpdateLeadPosition', 'CameraUpdateWatchPosition',
            'CameraSetLeadFrame', 'CameraSetWatchFrame'} <= set(selected)
