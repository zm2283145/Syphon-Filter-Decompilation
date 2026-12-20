import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))

import check_repo  # noqa: E402


def test_generated_progress_files_have_the_progress_limit():
    for name in ['report.json', 'build.json', 'provenance.json']:
        assert check_repo.size_limit('config/progress/SCUS_942.40_MAIN/' + name) == 8 * 1024 * 1024


def test_generated_regional_reports_have_the_progress_limit():
    assert check_repo.size_limit('regional/progress/SCES_019.13_MAIN/report.json') == 8 * 1024 * 1024
    for path in ['regional/progress/SCES_019.13_MAIN/build.json', 'regional/progress/SCES_019.13_MAIN/provenance.json',
                 'regional/functions/SCES_019.13_MAIN.json', 'regional/inventory/SCES_019.13_MAIN.json',
                 'regional/proofs/SCES_019.13_MAIN/round69-000.json', 'regional/progress/x/y/report.json']:
        assert check_repo.size_limit(path) == 1024 * 1024


def test_other_sources_keep_the_one_mebibyte_limit():
    assert check_repo.size_limit('config/ps1_matching.json') == 1024 * 1024
    assert check_repo.size_limit('config/progress/SCUS_942.40_MAIN/other.json') == 1024 * 1024
    assert check_repo.size_limit('src/config/progress/x/provenance.json') == 1024 * 1024
