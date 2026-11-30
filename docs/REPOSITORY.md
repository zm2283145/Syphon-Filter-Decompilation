# Fork workflow

The GitHub repository is
[zm2283145/Syphon-Filter-Decompilation](https://github.com/zm2283145/Syphon-Filter-Decompilation),
forked from
[psxports/SyphonFilter-xport](https://github.com/psxports/SyphonFilter-xport).

- `origin` is the user's fork, where our work is published.
- `upstream` is the original project, used for fetching changes.
- The main branch preserves the upstream commit history.
- The first local research checkout remains a separate local backup.

After cloning, configure the upstream remote and commit hook:

```sh
git remote add upstream https://github.com/psxports/SyphonFilter-xport.git
git config core.hooksPath .githooks
git fetch upstream
```

Before publishing changes:

```sh
git add .
python tools/check_repo.py --staged
python -m pytest -q
git diff --cached --check
git commit
git push origin main
```

Keep inputs in ignored `local/` and generated research in ignored `analysis/`.
Existing inputs may also remain outside the checkout. On the initial Windows
workspace, an ignored `analysis` junction points to the pre-existing local
research directory so the local differential tests can use the same inputs.
Neither that junction nor its contents is tracked or published.
