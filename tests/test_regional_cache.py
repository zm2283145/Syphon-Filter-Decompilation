"""Regional object reuse must still relink and validate every current target."""
import json
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'regional/tools'))

from elf32 import write_text_elf
import match_regional
from regional_lib import sha


def pointer_return(address):
    """Authored MIPS fixture returning a linked address, followed by jr ra/nop."""
    return struct.pack('<4I', 0x3C020000 | (address >> 16),
                       0x34420000 | (address & 0xFFFF), 0x03E00008, 0)


def test_object_cache_relinks_changed_bindings_and_rechecks_bytes(tmp_path, monkeypatch):
    version = dict(version='Fixture', executable_sha256='0' * 64,
                   text_start='0x80010000', text_end_exclusive='0x80011000',
                   text_size=0x1000, text_sha256='0' * 64, global_pointer='0x80118000',
                   compiler='gcc-2.7.2-cdk', compiler_flags=['-O2'], assembler_version='2.77')
    row = dict(name='Example', address='0x80010000', size=16,
               source_path='src/main/example.c', target_sha256=sha(pointer_return(0x80120000)))
    ledger = dict(functions=[row], global_symbols=[dict(name='FixtureState', address='0x80120000', size=4)])
    bodies = dict(Example=(row['source_path'], 'extern int FixtureState; int *Example(void) { return &FixtureState; }'))
    monkeypatch.setattr(match_regional, 'ROOT', tmp_path)
    monkeypatch.setattr(match_regional, 'BUILD', tmp_path / 'local/build/regional')
    monkeypatch.setattr(match_regional, 'ledger_for', lambda _: ledger)
    monkeypatch.setattr(match_regional, 'tool_fingerprints',
                        lambda *args: dict(compilers={'gcc-2.7.2-cdk': 'a' * 64}, worker='fixture'))
    worker = tmp_path / 'regional_worker.py'
    worker.write_bytes(b'authored regional worker fixture')
    monkeypatch.setattr(match_regional, '__file__', str(worker))
    commands = []

    def run(command, **kwargs):
        commands.append(command)
        output = tmp_path / command[command.index('-o') + 1]
        if command[0] == 'cpp':
            output.write_bytes((tmp_path / command[-3]).read_bytes())
        elif command[0] == 'mipsel-linux-gnu-ld':
            script = (tmp_path / command[command.index('-T') + 1]).read_text()
            address = int(re.search(r'PROVIDE\(FixtureState = 0x([0-9A-Fa-f]+)\);', script)[1], 16)
            if b'return &FixtureState + 1;' in (tmp_path / command[-1]).read_bytes():
                address += 4
            write_text_elf(output, pointer_return(address), 0x80010000, 'Example')
        elif command[0].endswith('/cc1'):
            output.write_bytes((tmp_path / command[-3]).read_bytes())
        else:
            output.write_bytes(kwargs['stdin'].read())

    monkeypatch.setattr(match_regional.subprocess, 'run', run)

    def build(expected_commands, **kwargs):
        commands.clear()
        bad = match_regional.build_version(version, bodies, **kwargs)
        assert [command[0] for command in commands] == expected_commands
        return bad

    fresh = ['cpp', 'local/toolchain/gcc-2.7.2-cdk/cc1', 'python3', 'mipsel-linux-gnu-ld']
    warm = ['cpp', 'mipsel-linux-gnu-ld']
    assert build(fresh) == []
    assert build(warm) == []
    worker.write_bytes(b'changed regional worker implementation')
    assert build(fresh) == []

    # A real address change must use the current script without recompiling C.
    ledger['global_symbols'][0]['address'] = '0x80120100'
    row['target_sha256'] = sha(pointer_return(0x80120100))
    assert build(warm) == []
    folder = match_regional.BUILD / 'Fixture'
    assert json.loads((folder / 'build.json').read_text())['functions'][0]['compiled_sha256'] == row['target_sha256']

    # Unrelated bindings and GP updates still relink the same checked object.
    ledger['external_functions'] = [dict(name='Unrelated', address='0x80010800')]
    version['global_pointer'] = '0x80118100'
    assert build(warm) == []
    directory = folder / 'Example'
    (directory / 'function.elf').write_bytes(b'corrupt old ELF')
    assert build(warm) == []
    (directory / 'function.o').write_bytes(b'corrupt cached object')
    assert build(fresh) == []

    bodies['Example'] = (row['source_path'], bodies['Example'][1].replace('return &FixtureState;',
                                                                     'return &FixtureState + 1;'))
    row['target_sha256'] = sha(pointer_return(0x80120104))
    assert build(fresh) == []
    row['target_sha256'] = '0' * 64
    assert build(warm) == ['Example']
    assert not json.loads((folder / 'build.json').read_text())['functions'][0]['exact']

    # The --verify path passes use_cache=False and must force compile+assemble.
    assert build(fresh, use_cache=False) == ['Example']


def test_split_rodata_reassembles_only_for_changed_block_groupings(tmp_path, monkeypatch):
    """A cached split object must still pass the current slot addresses and fingerprints."""
    version = dict(version='Fixture', executable_sha256='0' * 64,
                   text_start='0x80014000', text_end_exclusive='0x80015000',
                   text_size=0x1000, text_sha256='0' * 64, global_pointer='0x80118000',
                   compiler='gcc-2.7.2-cdk', compiler_flags=['-O2'], assembler_version='2.77')
    code = struct.pack('<2I', 0x03E00008, 0)
    row = dict(name='Example', address='0x80014000', size=len(code),
               source_path='src/main/example.c', target_sha256=sha(code))
    bodies = dict(Example=(row['source_path'], 'void Example(void) {}'))
    monkeypatch.setattr(match_regional, 'ROOT', tmp_path)
    monkeypatch.setattr(match_regional, 'BUILD', tmp_path / 'local/build/regional')
    monkeypatch.setattr(match_regional, 'ledger_for', lambda _: dict(functions=[row]))
    monkeypatch.setattr(match_regional, 'tool_fingerprints', lambda *args: dict(compilers={'gcc-2.7.2-cdk': 'a' * 64}))
    assembled = []
    sections = []
    read_elf = match_regional.read_elf

    def linked_elf(path):
        elf = read_elf(path)
        elf['sections'].extend(sections)
        return elf

    def run(command, **kwargs):
        output = tmp_path / command[command.index('-o') + 1]
        if command[0] == 'cpp':
            output.write_bytes((tmp_path / command[-3]).read_bytes())
        elif command[0].endswith('/cc1'):
            output.write_text(''.join(f'\t.rdata\n\t.word {n}\n\t.text\n' for n in (1, 2, 3)))
        elif command[0] == 'python3':
            asm = kwargs['stdin'].read()
            assembled.append(re.findall(rb'\.rodata\.sfslot(\d+)', asm))
            output.write_bytes(asm)
        else:
            assert command[0] == 'mipsel-linux-gnu-ld'
            script = (tmp_path / command[command.index('-T') + 1]).read_text()
            assert '.rodata.slot0 0x80011000' in script and '.rodata.slot1 0x80012000' in script
            write_text_elf(output, code, 0x80014000, 'Example')

    monkeypatch.setattr(match_regional, 'read_elf', linked_elf)
    monkeypatch.setattr(match_regional.subprocess, 'run', run)
    for first in (1, 2):
        blocks = (first, 3 - first)
        data = struct.pack('<3I', 1, 2, 3)
        parts = (data[:4 * first], data[4 * first:])
        row['rodata_slots'] = [dict(address=hex(address), size=len(part), target_sha256=sha(part), blocks=count)
                               for address, part, count in zip((0x80011000, 0x80012000), parts, blocks)]
        sections[:] = [dict(name=f'.rodata.slot{i}', address=int(slot['address'], 16), flags=2,
                            size=len(part), data=part)
                       for i, (slot, part) in enumerate(zip(row['rodata_slots'], parts))]
        assert match_regional.build_version(version, bodies) == []
        assert assembled[-1] == [b'0'] * first + [b'1'] * (3 - first)
        for section in sections:
            original = section['data']
            section['data'] = bytes(len(original))
            assert match_regional.build_version(version, bodies) == ['Example']
            section['data'] = original
        assert match_regional.build_version(version, bodies) == []
        assert len(assembled) == first
