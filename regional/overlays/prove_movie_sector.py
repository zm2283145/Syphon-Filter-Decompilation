"""Reproduce the closed MOVIE sector setter, not the remainder of its image."""
import argparse
import json
import struct

from prove_movie import ROOT, jal_sites, require, research as movie_research
from compare_builds import exe_info, normalize
from matching_cache import tool_fingerprints
from mips_leaf import execute
import overlay_matching as compiler
from regional_lib import load_versions
from track import MOVIE, SECTOR, read_json, sha

NAME = 'MovieSetStreamBufferNumSectors'


def effects(body, entry, word, gp):
    for value in (0, 1, 128, 0xffffffff):
        memory = bytearray((i * 13 + 11) & 255 for i in range(64))
        expected = memory[:]
        expected[16:20] = value.to_bytes(4, 'little')
        result, _ = execute(body, entry, [value], memory, word - 16, global_pointer=gp)
        require(result == 0 and memory == expected, 'Original sector store/return/neighbor effects changed')


def research():
    movie = movie_research()
    recorded = read_json(ROOT / MOVIE)
    require(movie['baseline'] == recorded['baseline']
            and movie['counterparts'] == [{k: v for k, v in r.items() if k != 'compiled'}
                                         for r in recorded['counterparts']],
            'Original MOVIE route differs from its existing independently qualified context')
    unit = read_json(ROOT / 'config/overlay_matching/SCUS_942.40_MAIN/MOVIE.json')
    fn = next(f for f in unit['functions'] if f['name'] == NAME)
    require(fn['size'] == 16 and not any(fn.get(k) for k in
            ('global_symbols', 'external_functions', 'rodata', 'forced_match')),
            'Published sector setter is no longer a dependency-free closed16 root')
    require(sha((ROOT / unit['header']).read_bytes()) == unit['header_sha256'],
            'Published canonical MOVIE header changed')
    source = (ROOT / unit['input']).read_bytes()
    require(sha(source) == unit['file_sha256'], 'Original US MOVIE image changed')
    us = exe_info(ROOT / 'analysis/retail-1.0/extracted/SCUS_942.40')
    require(us['sha256'] == read_json(ROOT / 'config/ps1_matching.json')['original_executable_sha256'],
            'Original complete US executable changed')
    offset = int(fn['address'], 16) - int(unit['load_address'], 16)
    original = source[offset:offset + 16]
    require(len(original) == 16 and sha(original) == fn['target_sha256'],
            'Original complete US sector setter changed')
    shape, refs = normalize(original, us['gp'])
    require(len(refs) == 1, 'Original sector setter does not have one decoded RAM operand')
    key = next(iter(refs))
    effects(original, int(fn['address'], 16), refs[key][1], us['gp'])
    versions = {v['version']: v for v in load_versions()}
    rows = []
    for context in movie['counterparts']:
        version = versions[context['version']]
        image = exe_info(ROOT / version['executable'])
        start, end = (int(version[k], 16) - image['load'] for k in ('text_start', 'text_end_exclusive'))
        require(image['sha256'] == version['executable_sha256']
                and image['gp'] == int(version['global_pointer'], 16)
                and sha(image['data'][start:end]) == version['text_sha256'],
                'Original regional executable, core or startup GP changed')
        bank = (ROOT / 'analysis' / context['build'] / 'extracted/BIN/MOVIE.OVL').read_bytes()
        require(sha(bank) == context['file_sha256'] and len(bank) == context['file_size'],
                'Original regional MOVIE image changed')
        following = context['following_context']
        address = int(following['address'], 16)
        at = address - int(context['load_address'], 16)
        body = bank[at:at + 16]
        require(at == context['file_offset'] + 36 and len(body) == 16
                and sha(body) == following['sha256'], 'Sector entry is not its actual following MOVIE root')
        native_shape, bindings = normalize(body, image['gp'])
        require(native_shape == shape and set(bindings) == set(refs)
                and bindings[key][0] == refs[key][0], 'Sector code differs beyond its decoded RAM operand')
        words = struct.unpack('<4I', body)
        require(words[2] == (31 << 21 | 8) and body[8:] == original[8:],
                'Sector root lost its exclusive original return and delay slot')
        word_address = bindings[key][1]
        require(word_address % 4 == 0 and 0x80010000 <= word_address <= 0x801ffffc,
                'Sector binding is not one aligned minimum RAM word')
        caller = context['caller']
        entry = int(caller['address'], 16)
        caller_body = image['data'][entry - image['load']:entry - image['load'] + caller['size']]
        incoming = jal_sites(caller_body, entry, address)
        require(sha(caller_body) == caller['sha256'] and incoming == [int(following['genuine_jal'], 16)],
                'Sector entry lacks its actual complete named C caller')
        effects(body, address, word_address, image['gp'])
        rows.append(dict(
            version=context['version'], build=context['build'],
            executable_sha256=context['executable_sha256'], core_sha256=context['core_sha256'],
            startup_gp=context['startup_gp'], bank='MOVIE', name=NAME,
            file_sha256=context['file_sha256'], file_size=context['file_size'],
            load_address=context['load_address'], file_offset=at, address=hex(address), size=16,
            target_sha256=sha(body), normalized_sha256=sha(native_shape),
            aligned_equal_code_bytes=sum(a == b for a, b in zip(original, body)),
            aligned_different_code_bytes=sum(a != b for a, b in zip(original, body)),
            caller=dict(caller, genuine_jal=following['genuine_jal']),
            preceding_context=dict(name=context['name'], address=context['address'], size=36,
                                   target_sha256=context['target_sha256']),
            decoded_minimum_word_address=hex(word_address), original_effect_cases=4,
            closed_return_offset=8, complete_delay_slot=True, progress_credit=0,
            scope='only_this_closed_16_byte_MOVIE_function_not_whole_bank'))
    return dict(schema_version=1, baseline=dict(
        function=fn, header=unit['header'], header_sha256=unit['header_sha256'],
        file_sha256=unit['file_sha256'], normalized_sha256=sha(shape)),
        movie_context_sha256=sha((ROOT / MOVIE).read_bytes()), counterparts=rows,
        compiler_cache_enabled=False,
        limits=['The actual original MOVIE loader and complete named C caller are context, not new provider credit.',
                'Only this closed16-byte native/guest root is qualified; other MOVIE functions remain uncredited.',
                'Decoded word effects establish no Data, original declaration or allocation capacity.',
                'Per-release verification reuses published C; unique reconstructed bytes and US acceptance are unchanged.'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('mode', choices=['generate', 'verify-originals'])
    parser.add_argument('--us-pin')
    args = parser.parse_args()
    proof = research()
    if args.mode == 'verify-originals':
        recorded = read_json(ROOT / SECTOR)
        require(all(proof[k] == recorded[k] for k in ('baseline', 'movie_context_sha256'))
                and proof['counterparts'] == [{k: v for k, v in r.items() if k != 'compiled'}
                                             for r in recorded['counterparts']],
                'Original sector proof changed')
    else:
        require(args.us_pin is not None and len(args.us_pin) == 40
                and all(c in '0123456789abcdef' for c in args.us_pin),
                'Sector generation requires an authenticated published US pin')
        fn = proof['baseline']['function']
        compiler._authenticate_tools(ROOT, compiler._stable_tools(ROOT, {fn['compiler']}))
        tools = tool_fingerprints(ROOT, {fn['compiler']})
        versions = {v['version']: v for v in load_versions()}
        for row in proof['counterparts']:
            version = versions[row['version']]
            config = dict(version=row['version'], global_pointer=row['startup_gp'],
                          compiler=version['compiler'], compiler_flags=version['compiler_flags'],
                          assembler_version=version['assembler_version'],
                          preprocessor_defines=[version['preprocessor_define']])
            selected = dict(fn, address=row['address'], target_sha256=row['target_sha256'])
            unit = dict(id='MOVIE', header=proof['baseline']['header'],
                        header_sha256=proof['baseline']['header_sha256'])
            domain = dict(load_address=row['load_address'],
                          code=[dict(file_offset=row['file_offset'], size=16)])
            row['compiled'] = {kind: compiler._compile_variant(
                config, unit, selected, kind, ROOT / 'local/build/regional-sector-first' / row['version'],
                ROOT, tools, False, domain) for kind in ('native', 'guest')}
            require(all(v['exact'] and v['compiled_size'] == 16 for v in row['compiled'].values()),
                    'Complete canonical sector native/guest C differs')
        proof['published_us_commit'] = args.us_pin
        (ROOT / SECTOR).write_text(json.dumps(proof, indent=1) + '\n', encoding='utf-8', newline='\n')
    print('Six closed sector16 roots verified; other MOVIE, Data and capacity credit excluded.')


if __name__ == '__main__':
    main()
