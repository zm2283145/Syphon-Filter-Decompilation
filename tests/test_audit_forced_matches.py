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
    bodies = audit.bodies_in([src])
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
    bodies = audit.bodies_in([src])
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
