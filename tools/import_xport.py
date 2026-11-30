"""Import upstream's licensed text source once, without assets or game inputs."""
import argparse
from pathlib import Path
import shutil


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--source', type=Path, required=True)
    ap.add_argument('--destination', type=Path, default=Path('src/xport'))
    args = ap.parse_args()
    if args.destination.exists():
        raise SystemExit('Destination exists; import only into a new directory')
    if not (args.source / 'LICENSE').exists() or not (args.source / 'src/game_main.c').exists():
        raise SystemExit('Expected a SyphonFilter-xport checkout with LICENSE and src/game_main.c')
    count = 0
    for source in sorted((args.source / 'src').rglob('*')):
        if not source.is_file() or source.suffix not in {'.c', '.h', '.sln', '.vcxproj'}:
            continue
        data = source.read_bytes()
        data.decode('utf-8-sig')
        if b'\0' in data:
            raise ValueError(f'Non-text source: {source}')
        target = args.destination / source.relative_to(args.source / 'src')
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, target)
        count += 1
    Path('LICENSE').write_bytes((args.source / 'LICENSE').read_bytes())
    print(f'Imported {count} text source/project files. Original MIT license preserved in LICENSE.')


if __name__ == '__main__':
    main()
