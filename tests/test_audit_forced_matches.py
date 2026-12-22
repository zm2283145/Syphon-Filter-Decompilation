import json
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

NOP_BODY = '\n'.join(['int f(void)', '{', '#if defined(SF_VERSION_PAL_E)', '    if (g()) {', '        %s', '    }', '#endif',
                      '    return 0;', '}', ''])


def test_regional_nops_recognise_only_a_guarded_bare_nop():
    body = NOP_BODY % '__asm__ volatile("nop"); /* FORCED: */'
    stripped, found = audit.regional_nops(body)
    assert found == {'SF_VERSION_PAL_E': 1} and audit.inline_asm_uses(stripped) == []
    for other in ('__asm__ volatile("nop; nop");', '__asm__ volatile("break");', '__asm__ volatile("nop" : : "r"(1));',
                  '__asm__("nop");'):
        text = NOP_BODY % other
        assert audit.regional_nops(text) == (text, {}) and audit.inline_asm_uses(text)
    unguarded = 'int f(void) { __asm__ volatile("nop"); return 0; }'
    assert audit.regional_nops(unguarded) == (unguarded, {})


def test_regional_nops_and_labels_must_agree(tmp_path):
    def check(row, body):
        (tmp_path / 'regional/functions').mkdir(parents=True, exist_ok=True)
        (tmp_path / 'regional/versions.json').write_text(json.dumps(dict(versions=[
            dict(version='E', preprocessor_define='SF_VERSION_PAL_E')])))
        (tmp_path / 'regional/functions/E.json').write_text(json.dumps(dict(functions=[row])))
        return audit.check_regional_nops(tmp_path, {'f': [(body, '')]})
    body = NOP_BODY % '__asm__ volatile("nop"); /* FORCED: */'
    good = dict(name='f', size=64, forced_match=['inline_nop'], inline_nop_sites=['0x80010000'])
    assert check(good, body) == ([], [('SF_VERSION_PAL_E', 'f', 64)])
    assert check(dict(name='f', size=64), body)[0]
    assert check(dict(good, inline_nop_sites=[]), body)[0]
    assert check(good, 'int f(void) { return 0; }')[0]
    assert check(good, body.replace('FORCED:', ''))[0]


def test_original_inline_asm_rows_allow_only_the_scratchpad_stack_switch():
    body = 'void f(void) { SF_SPAD_STACK_ENTER(); g(); SF_SPAD_STACK_LEAVE(); }'
    row = dict(name='f', address='0x80140000', size=64, original_inline_asm='scratchpad_stack_switch',
               original_inline_asm_ranges=[['0x80140008', '0x80140018'], ['0x8014001c', '0x80140024']])
    assert audit.check_original_inline_asm(row, [(body, '')]) == []
    assert audit.check_original_inline_asm(dict(row, original_inline_asm=None), [(body, '')])
    assert audit.check_original_inline_asm(dict(name='f', address='0x80140000', size=64), [(body, '')])
    assert audit.check_original_inline_asm(dict(row, original_inline_asm='other'), [(body, '')])
    assert audit.check_original_inline_asm(dict(row, original_inline_asm_ranges=[['0x80140008', '0x80140048']]), [(body, '')])
    assert audit.check_original_inline_asm(dict(row, original_inline_asm_ranges=[]), [(body, '')])
    for other in ['__asm__ volatile("nop");', 'SF_LOAD_DELAY();', 'SF_SPAD_CALL0(g);', 'asm("lw $2, 0($4)");']:
        assert audit.check_original_inline_asm(row, [(body.replace('g();', other), '')])
        assert audit.check_original_inline_asm(dict(name='f', address='0x80140000', size=64),
                                               [('void f(void) { ' + other + ' }', '')])
    # Symbol aliases on declarations are not inline asm.
    alias = 'void f(void) { extern int x __asm__("gX"); x = 1; }'
    assert audit.check_original_inline_asm(dict(name='f', address='0x80140000', size=64), [(alias, '')]) == []
    assert audit.check_original_inline_asm(row, [('void f(void) { }', '')])


def test_scratch_call_asm_is_forced_and_main_rows_are_checked():
    call = 'void f(void) { SF_SPAD_CALL1(g, x); }'
    row = dict(name='f', address='0x80020000', size=64)
    # Argument moves + jal inside the asm: only as the forced construct scratch_call_asm.
    assert audit.check_original_inline_asm(row, [(call, '')], 'MAIN')
    assert audit.check_original_inline_asm(dict(row, original_inline_asm='scratchpad_stack_switch',
                                                original_inline_asm_ranges=[['0x80020000', '0x80020010']]), [(call, '')])
    assert audit.check_original_inline_asm(dict(row, forced_match=['scratch_call_asm']), [(call, '')], 'MAIN') == []
    template = ('void f(void) { __asm__ volatile(".set noat\\n\\tlui $1, 0x1f80\\n\\tsw $29, 0($1)\\n\\t.set at\\n\\t'
                'lui $29, 0x1f80\\n\\tori $29, $29, 0x3e0\\n\\tmove $4, %0\\n\\tjal " #g "\\n\\tlui $29, 0x1f80\\n\\t'
                'lw $29, 0($29)" : : "r"(x)); }')
    assert audit.check_original_inline_asm(dict(row, forced_match=['scratch_call_asm']), [(template, '')]) == []
    extra = template.replace('move $4, %0', 'addiu $2, $2, 1')
    assert audit.check_original_inline_asm(dict(row, forced_match=['scratch_call_asm']), [(extra, '')])
    # The switch-only template is original inline asm; a GTE macro is not part of either declaration.
    switch = ('void f(void) { __asm__ volatile(".set noat\\n\\tlui $1, 0x1f80\\n\\tsw $29, 0($1)\\n\\t.set at\\n\\t'
              'lui $29, 0x1f80\\n\\tori $29, $29, 0x3e0"); g(); SF_SPAD_STACK_LEAVE(); }')
    declared = dict(row, original_inline_asm='scratchpad_stack_switch', original_inline_asm_ranges=[['0x80020008', '0x80020018']])
    assert audit.check_original_inline_asm(declared, [(switch, '')], 'MAIN') == []
    assert audit.check_original_inline_asm(declared, [(switch.replace('g();', 'SF_GTE_LZC(a, b);'), '')], 'MAIN')
    assert 'scratch_call_asm' in audit.VOCABULARY
    # Publisher round 10: arithmetic spelled out instead of % and a no-effect case label added to shape a jump table.
    assert {'spelled_arithmetic', 'dummy_case'} <= audit.VOCABULARY


def test_inline_asm_grandfathered_rows_are_credited_main_rows():
    rows = json.loads((ROOT / 'config/inline_asm_grandfathered.json').read_text())['rows']
    main = {row['name'] for row in json.loads((ROOT / 'config/ps1_matching.json').read_text())['functions']}
    assert rows == sorted(rows) and set(rows) <= main


def test_file_level_asm_macros_are_audited_with_the_row(tmp_path):
    src = tmp_path / 'x.c'
    src.write_text('#define ENTER() __asm__(".set noat\\n\\tlui $1, 0x1F80\\n\\tsw $29, 0($1)\\n\\t.set at\\n\\t'
                   'lui $29, 0x1F80\\n\\tori $29, $29, 0x3E0")\n'
                   '#define BAD() __asm__("addiu $2, $2, 1")\n'
                   'void f(void)\n{\n    ENTER();\n    g();\n}\n\nvoid h(void)\n{\n    BAD();\n}\n', encoding='utf-8')
    bodies = audit.bodies_in([src.read_text(encoding='utf-8')])
    row = dict(name='f', address='0x80140000', size=64)
    declared = dict(row, original_inline_asm='scratchpad_stack_switch', original_inline_asm_ranges=[['0x80140000', '0x80140010']])
    assert audit.check_original_inline_asm(row, bodies['f'])
    assert audit.check_original_inline_asm(declared, bodies['f']) == []
    assert audit.check_original_inline_asm(dict(declared, name='h'), bodies['h'])


def test_asm_templates_built_from_string_macros_are_checked(tmp_path):
    src = tmp_path / 'y.c'
    src.write_text('#define ENTER ".set noat\\n\\tlui $1, 0x1F80\\n\\tsw $29, 0($1)\\n\\tlui $29, 0x1F80\\n\\tori $29, $29, 0x3E0\\n\\t"\n'
                   '#define LEAVE "lui $29, 0x1F80\\n\\tlw $29, 0($29)\\n\\t.set at"\n'
                   '#define CALL1(fn, arg) __asm__(ENTER "move $4, %0\\n\\tjal " #fn "\\n\\t" LEAVE : : "r"(arg))\n'
                   '#define WORSE(fn) __asm__(ENTER "addiu $2, $2, 1\\n\\tjal " #fn "\\n\\t" LEAVE)\n'
                   'void f(int x)\n{\n    CALL1(g, x);\n}\n\nvoid h(void)\n{\n    WORSE(g);\n}\n', encoding='utf-8')
    bodies = audit.bodies_in([src.read_text(encoding='utf-8')])
    forced = dict(name='f', address='0x80140000', size=64, forced_match=['scratch_call_asm'])
    assert audit.check_original_inline_asm(dict(forced, forced_match=None), bodies['f'])
    assert audit.check_original_inline_asm(forced, bodies['f']) == []
    assert audit.check_original_inline_asm(dict(forced, name='h'), bodies['h'])


def test_asm_labels_on_declarations_are_not_asm_templates():
    row = dict(name='f', address='0x80020000', size=64, original_inline_asm='scratchpad_stack_switch',
               original_inline_asm_ranges=[['0x80020008', '0x80020018']])
    body = ('void f(void) {\n    extern int gExeTick_ __asm__("gExeTick");\n    extern void CASProcess_(int) __asm__("CASProcess");\n'
            '    extern unsigned char gOtbl_[] __asm__ ("gOtbl");\n    SF_SPAD_STACK_ENTER(); gExeTick_ = 1; CASProcess_(0); SF_SPAD_STACK_LEAVE();\n}')
    assert audit.asm_instructions(body) == []
    assert audit.check_original_inline_asm(row, [(body, '')], 'MAIN') == []
    # Aliases right after preprocessor lines (#define with continuation, #ifdef) are still declarations.
    guarded = ('void f(void) {\n    int a;\n#define HALF(v) ((v) >= 0 ? (v) >> 1 \\\n    : -(-(v) >> 1))\n#ifdef SF_PS1_MATCHING\n'
               '    extern int32_t sfCount[] __asm__("losWindowCount");\n#endif\n    sfCount[0] = HALF(a);\n}')
    assert audit.asm_instructions(guarded) == []
    # A label on its own line after a multi-line function declarator is not instruction-emitting inline asm.
    wrapped = 'void f(void) {\n    extern int g_(int a,\n        int b)\n        __asm__("CanIHaveTheCDPlease");\n    g_(1, 2);\n}'
    assert audit.inline_asm_uses(wrapped) == []
    assert audit.check_original_inline_asm(dict(name='f', address='0x80020000', size=64), [(wrapped, '')], 'MAIN') == []
    assert audit.inline_asm_uses('void f(void) {\n    g();\n    __asm__("nop");\n}')
    # Real asm statements still count, including a lone symbol-like template after a control statement or label.
    for stmt in ['__asm__ volatile("nop");', 'if (x) __asm__("nop");', 'else asm("nop");', 'lbl: __asm__("nop");',
                 'x = 1; __asm__("addiu $2, $2, 1");']:
        assert audit.asm_instructions('void f(void) { ' + stmt + ' }'), stmt


def test_empty_template_asm_is_a_barrier_with_or_without_volatile():
    for stmt in ['__asm__("" : : "r"(a), "r"(b));', '__asm("" : "=r"(x));', '__asm__ __volatile ("" ::: "memory");',
                 '__asm__(" " : "=r"(x) : "0"(x));', '__asm__("# keep" : "+r"(x));', '__asm__(""\n"" : "=r"(x));',
                 '__asm__ ("\\n\\t" : "+r"(x));', 'asm volatile ("");']:
        body = 'void f(int a, int b, int x) { ' + stmt + ' }'
        assert 'asm_barrier' in audit.detect(body), stmt
        assert audit.inline_asm_uses(body) == [], stmt
    for stmt in ['extern int y __asm__("gSymbol");', 'register int r asm("$16");', '__asm__("nop");']:
        assert 'asm_barrier' not in audit.detect('void f(void) { ' + stmt + ' }'), stmt


def test_debug_assert_asm_allows_only_sp_tests_and_break_words():
    body = 'void f(int h) { if (h) { SF_SP_TEST_BGEZ(a); g(); a: SF_BREAK(0x80); } SF_SP_TEST_BGEZ(b); g(); b: ; }'
    row = dict(name='f', address='0x800DDC34', size=240, original_inline_asm='debug_assert_asm',
               original_inline_asm_ranges=[['0x800DDC50', '0x800DDC58'], ['0x800DDCB0', '0x800DDCB4'], ['0x800DDCC0', '0x800DDCC8']])
    image = bytearray(0x800 + 0x200)
    image[0x18:0x1C] = (0x800DDC00).to_bytes(4, 'little')
    def put(address, word):
        image[0x800 + address - 0x800DDC00:0x804 + address - 0x800DDC00] = word.to_bytes(4, 'little')
    put(0x800DDC50, 0x07A10010)   # bgez $29, +16
    put(0x800DDCB0, 0x0000200D)   # break 0x80
    put(0x800DDCC0, 0x07A10004)   # bgez $29
    variants = [(body, '')]
    uses = [u for b, _ in variants for u in audit.inline_asm_uses(b)]
    spans = [(int(a, 16), int(b, 16)) for a, b in row['original_inline_asm_ranges']]
    assert audit.check_debug_assert_asm(row, variants, uses, spans, bytes(image)) == []
    assert audit.check_original_inline_asm(row, variants, 'MAIN') == [] or audit.RETAIL_EXE.is_file()
    # Retail words outside the allowlist, or a filled delay slot, fail.
    put(0x800DDC54, 0x02202821)   # move $5,$17 in the delay slot
    assert audit.check_debug_assert_asm(row, variants, uses, spans, bytes(image))
    put(0x800DDC54, 0)
    put(0x800DDCB0, 0x00851021)   # addu instead of break
    assert audit.check_debug_assert_asm(row, variants, uses, spans, bytes(image))
    put(0x800DDCB0, 0x0000200D)
    # Ranges must cover exactly the asm words.
    wide = dict(row, original_inline_asm_ranges=[['0x800DDC50', '0x800DDC60'], ['0x800DDCB0', '0x800DDCB4'], ['0x800DDCC0', '0x800DDCC8']])
    assert audit.check_original_inline_asm(wide, variants, 'MAIN')
    # Other inline asm is rejected under this kind.
    for other in ['SF_SPAD_STACK_ENTER();', 'SF_LOAD_DELAY();', '__asm__ volatile("addu $2, $3, $4");',
                  '__asm__ volatile(".word 0x00851021");', '__asm__ volatile("bgez $4, %0" : : "i"(&&b));',
                  '__asm__ volatile("nop");']:
        assert audit.check_original_inline_asm(row, [(body.replace('g();', other, 1), '')], 'MAIN')
    # Raw templates of the same instructions are accepted and counted like the macros.
    raw = body.replace('SF_BREAK(0x80);', '__asm__ volatile(".word 0x0000200D");')
    raw_uses = [u for b in [raw] for u in audit.inline_asm_uses(b)]
    assert audit.check_debug_assert_asm(row, [(raw, '')], raw_uses, spans, bytes(image)) == []
    assert audit.is_sp_branch_word(0x07A00004) and not audit.is_sp_branch_word(0x04810004)
    assert audit.is_break_word(0x0000000D) and not audit.is_break_word(0x0000000C)
    # An empty asm barrier beside the declared asm is not an asm instruction (it is a forced asm_barrier).
    barrier = body.replace('b: ; }', 'b: __asm__(""); }')
    assert audit.check_debug_assert_asm(row, [(barrier, '')], uses, spans, bytes(image)) == []
    # The macros are instruction-emitting inline asm: undeclared use is an error.
    assert audit.check_original_inline_asm(dict(name='f', address='0x800DDC34', size=240), variants, 'OVERLAY')


def test_load_delay_asm_is_a_declared_forced_construct_on_a_retail_nop():
    body = 'void f(int x) { if (x) { SF_SPAD_CALL0(g); } SF_LOAD_DELAY(); h(); }'
    row = dict(name='f', address='0x800D0058', size=64, forced_match=['scratch_call_asm', 'load_delay_asm'],
               load_delay_sites=['0x800D0070'])
    image = bytearray(0x800 + 0x100)
    image[0x18:0x1C] = (0x800D0000).to_bytes(4, 'little')
    assert audit.check_load_delay_sites(row, [(body, '')], bytes(image)) == []
    image[0x800 + 0x70] = 0x21    # not a nop
    assert audit.check_load_delay_sites(row, [(body, '')], bytes(image))
    # Undeclared use still fails (forced scratch_call_asm alone does not allow SF_LOAD_DELAY).
    assert audit.check_original_inline_asm(dict(row, forced_match=['scratch_call_asm']), [(body, '')], 'MAIN')
    assert audit.check_original_inline_asm(dict(name='f', address='0x800D0058', size=64), [('void f(void) { SF_LOAD_DELAY(); }', '')], 'MAIN')
    # The sites are required and must match the uses.
    assert audit.check_original_inline_asm(dict(row, load_delay_sites=None), [(body, '')], 'MAIN')
    assert audit.check_load_delay_sites(dict(row, load_delay_sites=['0x800D0070', '0x800D0074']), [(body, '')], bytes(0x900))
    assert audit.check_load_delay_sites(dict(row, load_delay_sites=['0x800E0000']), [(body, '')], bytes(0x900))
    # A load_delay_asm-only row (no scratchpad call) may use SF_LOAD_DELAY and nothing else.
    only = dict(name='f', address='0x800D0058', size=64, forced_match=['load_delay_asm'], load_delay_sites=['0x800D0070'])
    zero = bytearray(0x900); zero[0x18:0x1C] = (0x800D0000).to_bytes(4, 'little')
    assert audit.check_load_delay_sites(only, [('void f(void) { SF_LOAD_DELAY(); }', '')], bytes(zero)) == []
    assert audit.check_load_delay_sites(only, [('SF_LOAD_DELAY();', '')], bytes(zero[:0x872]))
    assert audit.check_load_delay_sites(dict(only, load_delay_sites=['0x800D0070'] * 2),
                                        [('SF_LOAD_DELAY(); SF_LOAD_DELAY();', '')], bytes(zero))
    assert audit.check_original_inline_asm(only, [('SF_LOAD_DELAY();', '')], 'OVERLAY')
    assert audit.check_original_inline_asm(dict(only, forced_match=[]), [('h();', '')], 'MAIN')
    assert audit.check_original_inline_asm(only, [('void f(void) { SF_LOAD_DELAY(); SF_SPAD_STACK_ENTER(); }', '')], 'MAIN')
    assert 'load_delay_asm' in audit.VOCABULARY


def test_pane_lzc_only_at_approved_main_site(tmp_path, monkeypatch):
    cfg = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    row, = (r for r in cfg['functions'] if r['name'] == 'ParticleRangeMask')
    units = audit.source_units.units(ROOT)
    body, lead = audit.bodies_in([units['demo_map_matches']])[row['name']][0]

    def check(r=row, text=body, scope='MAIN'):
        return audit.check_original_inline_asm(r, [(text, lead)], scope)

    assert not check()
    assert row['name'] not in audit.INLINE_ASM_GRANDFATHERED
    assert check(scope='OVERLAY')
    assert check(dict(row, name='other'))
    assert check(dict(row, size=60))
    assert check(dict(row, address='0x80052444'))
    assert check(dict(row, target_sha256='0' * 64))
    assert check(dict(row, original_inline_asm='scratchpad_stack_switch'))
    assert check(dict(row, load_delay_sites=['0x80052464']))
    assert check(dict(row, forced_match=row['forced_match'] + ['scratch_call_asm']))
    for flag in row['forced_match']:
        assert check(dict(row, forced_match=[f for f in row['forced_match'] if f != flag]))
    assert check({k: v for k, v in row.items() if k != 'gte_lzc_range'})
    for bad in ([], ['0x80052460', '0x80052474'], ['0x80052464', '0x80052474']):
        assert check(dict(row, gte_lzc_range=bad))
    call = 'SF_GTE_LZC(leadingBits, extent);'
    assert body.count(call) == 1
    for bad in ('', call + call, 'SF_GTE_LZC(extent, leadingBits);', 'SF_GTE_OTHER(leadingBits, extent);',
                call + ' SF_LOAD_DELAY();', call + ' __asm__ volatile("nop");'):
        assert check(text=body.replace(call, bad))
    assert audit.check_original_inline_asm(row, [(body, lead)] * 2, 'MAIN')

    # Check the ROM-free path and rejection of a wrong sequence inside an otherwise valid address span.
    image = tmp_path / 'image'
    monkeypatch.setattr(audit, 'RETAIL_EXE', image)
    assert not check()
    data = bytearray(0x838)
    data[0x18:0x1c] = (0x80052448).to_bytes(4, 'little')
    image.write_bytes(data)
    assert 'retail GTE transfer differs' in check()[0]
    image.write_bytes(b'')
    assert check()
    header = tmp_path / 'include/sf/psx_inline.h'
    header.parent.mkdir(parents=True)
    original = (ROOT / 'include/sf/psx_inline.h').read_text()
    monkeypatch.setattr(audit, 'ROOT', tmp_path)
    for bad in (original.replace('mfc2 %0, $31', 'mfc2 %0, $30'), original.replace('"=r"(out)', '"r"(out)')):
        header.write_text(bad)
        assert 'tied output' in check()[0]

def test_sort_gs_srav_only_at_its_fog_site(tmp_path, monkeypatch):
    cfg = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    row, = (r for r in cfg['functions'] if r['name'] == 'sub_800CDE88')
    body, lead = audit.bodies_in([(ROOT / 'src/main/egsdisp.c').read_text(encoding='utf-8')])[row['name']][0]

    def check(r=row, text=body):
        return audit.check_original_inline_asm(r, [(text, lead)], 'MAIN')

    assert not check()
    assert body.count('SF_SRAV(') == 1
    # The terrain sites, a second use or the terrain row's identity do not carry over.
    assert check(dict(row, srav_sites=['0x800D3170', '0x800D32AC']))
    assert check(dict(row, size=1704))
    first = body.index('SF_SRAV(')
    assert check(text=body[:first] + 'SF_SRAV(scaled, 1, 2); ' + body[first:])
    image = tmp_path / 'image'
    monkeypatch.setattr(audit, 'RETAIL_EXE', image)
    data = bytearray(0x800 + 0x800CDF24 - 0x800CDE88)
    data[0x18:0x1c] = (0x800CDE88).to_bytes(4, 'little')
    image.write_bytes(data)
    assert 'is not srav' in check()[0]
    site = 0x800 + 0x800CDF20 - 0x800CDE88
    data[site:site + 4] = (0x00621007).to_bytes(4, 'little')
    image.write_bytes(data)
    assert not check()


def test_terrain_srav_only_at_approved_main_sites(tmp_path, monkeypatch):
    cfg = json.loads((ROOT / 'config/ps1_matching.json').read_text())
    row, = (r for r in cfg['functions'] if r['name'] == 'sub_800D3100')
    body, lead = audit.bodies_in([(ROOT / 'src/main/egsdisp.c').read_text(encoding='utf-8')])[row['name']][0]

    def check(r=row, text=body, scope='MAIN'):
        return audit.check_original_inline_asm(r, [(text, lead)], scope)

    assert not check()
    assert 'srav_asm' in audit.VOCABULARY
    assert check(scope='OVERLAY')
    assert check(dict(row, name='other'))
    assert check(dict(row, size=1708))
    assert check(dict(row, target_sha256='0' * 64))
    assert check(dict(row, forced_match=[f for f in row['forced_match'] if f != 'srav_asm']))
    assert check(dict(row, forced_match=row['forced_match'] + ['scratch_call_asm']))
    assert check(dict(row, load_delay_sites=['0x800D3170']))
    assert check({k: v for k, v in row.items() if k != 'srav_sites'})
    for bad in ([], ['0x800D3170'], ['0x800D3170', '0x800D32B0']):
        assert check(dict(row, srav_sites=bad))
    assert body.count('SF_SRAV(') == 2
    first = body.index('SF_SRAV(')
    assert check(text=body[:first] + 'SF_SRAV(scaled, 1, 2); ' + body[first:])
    assert check(text=body.replace('SF_SRAV(', 'SF_OTHER(', 1))
    assert check(text=body + ' __asm__ volatile("nop");')
    assert audit.check_original_inline_asm(row, [(body, lead)] * 2, 'MAIN')
    # Any other row using the macro is instruction-emitting inline asm without a declaration.
    other = {'name': 'other', 'address': '0x80010000', 'size': 8}
    assert audit.check_original_inline_asm(other, [('{ SF_SRAV(a, b, c); }', '')], 'MAIN')

    # Retail words at the sites must be srav; the ROM-free path skips the check.
    image = tmp_path / 'image'
    monkeypatch.setattr(audit, 'RETAIL_EXE', image)
    assert not check()
    data = bytearray(0x800 + 0x800D32B0 - 0x800D3100)
    data[0x18:0x1c] = (0x800D3100).to_bytes(4, 'little')
    image.write_bytes(data)
    assert 'is not srav' in check()[0]
    for site in audit.SRAV_ROWS['sub_800D3100'][3]:
        offset = 0x800 + int(site, 16) - 0x800D3100
        data[offset:offset + 4] = (0x00431007).to_bytes(4, 'little')
    image.write_bytes(data)
    assert not check()
    header = tmp_path / 'include/sf/psx_inline.h'
    header.parent.mkdir(parents=True)
    original = (ROOT / 'include/sf/psx_inline.h').read_text()
    monkeypatch.setattr(audit, 'ROOT', tmp_path)
    for bad in (original.replace('"srav %0, %1, %2"', '"srlv %0, %1, %2"'),
                original.replace('"srav %0, %1, %2" :', '"srav %0, %1, %2\\n\\tnop" :')):
        header.write_text(bad)
        assert 'single-instruction SF_SRAV' in check()[0]