"""Batch Git reads retain the complete source-only index policy."""
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import check_repo


def repository(path):
    subprocess.run(['git', 'init', '-q', str(path)], check=True)
    (path / 'src').mkdir()


def test_batch_guard_checks_every_blob_and_rejects_binary_large_and_forbidden_paths(tmp_path, monkeypatch):
    repository(tmp_path)
    for i in range(130):
        (tmp_path / f'src/source_{i}.c').write_text(f'/* authored source {i} */\n')
    # Identical objects under different permitted/forbidden paths still receive
    # separate path checks. Large allowed-extension blobs are not downloaded.
    (tmp_path / 'src/shared.c').write_text('/* duplicate authored blob */\n')
    (tmp_path / 'game.iso').write_text('/* duplicate authored blob */\n')
    (tmp_path / 'src/binary.c').write_bytes(b'PS-X EXE\0authored rejection fixture')
    (tmp_path / 'src/large.c').write_bytes(b'x'*(1024*1024+1))
    subprocess.run(['git', 'add', '.'], cwd=tmp_path, check=True)
    run = check_repo.subprocess.run
    commands = []
    def counted(command, **kwargs):
        commands.append(command)
        return run(command, **kwargs)
    monkeypatch.setattr(check_repo.subprocess, 'run', counted)
    failures = dict(check_repo.check(tmp_path))
    assert set(failures) == {'game.iso', 'src/binary.c', 'src/large.c'}
    assert 'outside' in failures['game.iso']
    assert 'binary' in failures['src/binary.c']
    assert 'large' in failures['src/large.c']
    assert len(commands) == 5  # index, metadata, three bounded blob batches
    assert all(command[:2] != ['git', 'cat-file'] or command[2].startswith('--batch') for command in commands)


def test_empty_index_uses_no_blob_requests(tmp_path, monkeypatch):
    repository(tmp_path)
    run = check_repo.subprocess.run
    commands = []
    def counted(command, **kwargs):
        commands.append(command)
        return run(command, **kwargs)
    monkeypatch.setattr(check_repo.subprocess, 'run', counted)
    assert check_repo.check(tmp_path) == []
    assert len(commands) == 1
