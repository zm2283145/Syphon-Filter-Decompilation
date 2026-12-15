"""Read the SF1 game modules and recover their compiler units.

The game source lives in readable modules: ``src/main/<module>.c`` for the
main executable, ``src/main/psyq/<library>.c`` for PsyQ library functions and
``src/overlays/<overlay>.c`` for each overlay. Each module holds one or more
parts of the original compiler units. A part starts with a marker at the
beginning of a line::

    /* SF1 unit: <stem> */
    /* SF1 unit: <stem> part <k> of <n> */

and runs to the next marker or the end of the module. The single newline
before each following marker separates parts and is not part of the unit.
Joining the parts of a unit in order gives back that unit's exact text, which
the host build compiles as one translation unit. Match tools compile each
function body on its own, so moving a body between modules does not change
its PS1 compiler input. See docs/SOURCE_LAYOUT.md.
"""

from __future__ import annotations

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MODULE_DIRS = ('src/main', 'src/overlays')
MARKER = re.compile(r'^/\* SF1 unit: (\w+)(?: part (\d+) of (\d+))? \*/\n', re.M)


def module_paths(root=ROOT):
    root = Path(root)
    paths = []
    for folder in MODULE_DIRS:
        paths.extend(sorted((root / folder).rglob('*.c')))
    return paths


def _parse(path, text):
    marks = list(MARKER.finditer(text))
    if not marks or marks[0].start() != 0:
        raise ValueError(f'{path}: module must start with an SF1 unit marker')
    parts = []
    for i, mark in enumerate(marks):
        end = marks[i + 1].start() if i + 1 < len(marks) else len(text)
        body = text[mark.end():end]
        if not body.endswith('\n'):
            raise ValueError(f'{path}: unit {mark.group(1)} lacks its separator newline')
        index = int(mark.group(2) or 1)
        count = int(mark.group(3) or 1)
        if mark.group(2) and count < 2 or not 1 <= index <= count:
            raise ValueError(f'{path}: bad part numbering for {mark.group(1)}')
        parts.append((mark.group(1), index, count, body[:-1]))
    return parts


def _load(root):
    root = Path(root)
    found = {}
    for path in module_paths(root):
        rel = path.relative_to(root).as_posix()
        for stem, index, count, body in _parse(rel, path.read_text(encoding='utf-8')):
            slot = found.setdefault(stem, {'count': count, 'parts': {}})
            if slot['count'] != count or index in slot['parts']:
                raise ValueError(f'{rel}: duplicate or inconsistent part {index} of {stem}')
            slot['parts'][index] = (rel, body)
    units, modules = {}, {}
    for stem, slot in found.items():
        missing = set(range(1, slot['count'] + 1)) - set(slot['parts'])
        if missing:
            raise ValueError(f'unit {stem} is missing parts {sorted(missing)}')
        ordered = [slot['parts'][k] for k in range(1, slot['count'] + 1)]
        units[stem] = ''.join(body for _, body in ordered)
        modules[stem] = tuple(rel for rel, _ in ordered)
    return units, modules


def units(root=ROOT):
    """Return {unit stem: exact unit text}."""
    return dict(_load(Path(root))[0])


def unit_modules(root=ROOT):
    """Return {unit stem: module paths holding its parts, in part order}."""
    return dict(_load(Path(root))[1])


def module_parts(root=ROOT):
    """Yield (module path, unit stem, part text) in file order."""
    root = Path(root)
    for path in module_paths(root):
        rel = path.relative_to(root).as_posix()
        for stem, _, _, body in _parse(rel, path.read_text(encoding='utf-8')):
            yield rel, stem, body


def function_sources(root=ROOT):
    """Return {function name: (module path, unit stem, body text)} for every defined function."""
    from organize_xport import functions

    result = {}
    for rel, stem, body in module_parts(root):
        for function in functions(body):
            name = function['name']
            if name in result:
                raise ValueError(f'{name} is defined in both {result[name][0]} and {rel}')
            result[name] = (rel, stem, body[function['start']:function['end']])
    return result

