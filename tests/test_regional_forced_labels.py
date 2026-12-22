"""A regional row whose US row is a declared forced match must carry a forced label too."""
import json
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
US = {f['name']: f for f in json.loads((ROOT / 'config/ps1_matching.json').read_text())['functions']}


@pytest.mark.parametrize('path', sorted((ROOT / 'regional/functions').glob('*.json')), ids=lambda p: p.stem)
def test_regional_rows_keep_the_us_forced_labels(path):
    missing = [row['name'] for row in json.loads(path.read_text())['functions']
               if US.get(row['name'], {}).get('forced_match') and not row.get('forced_match')]
    assert not missing