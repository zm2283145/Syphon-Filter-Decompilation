"""Authored instruction fixtures for call/delay behavior; no game code."""
import struct

import pytest

from mips_leaf import execute


def immediate(op, rs, rt, value):
    return (op << 26) | (rs << 21) | (rt << 16) | (value & 0xffff)


def register(fn, rs, rt, rd):
    return (rs << 21) | (rt << 16) | (rd << 11) | fn


def packed(*words):
    return struct.pack('<' + 'I' * len(words), *words)


def caller_fixture(target):
    return packed(
        immediate(9, 29, 29, -16),       # Allocate scratch stack.
        immediate(0x2b, 29, 31, 12),    # Save original ra.
        immediate(9, 4, 16, 1),         # s0 = argument + 1.
        (3 << 26) | ((target >> 2) & 0x3ffffff),
        register(0x21, 16, 0, 4),       # Set a0 in the call delay slot.
        register(0x21, 2, 16, 2),       # Use callee result and preserved s0.
        immediate(0x23, 29, 31, 12),
        immediate(9, 29, 29, 16),       # Covers the ra load delay.
        register(8, 31, 0, 0),
        0)


def test_jal_hook_observes_delay_slot_and_preserves_callee_saved_state():
    base, entry, callee = 0x10000000, 0x80010000, 0x80011000
    trace, calls = [], []
    def hook(arguments, memory, memory_base):
        calls.append(arguments[0])
        return 10
    value, _ = execute(caller_fixture(callee), entry, [1], bytearray(256), base,
                       stack_pointer=base+256, hooks={callee: hook}, call_trace=trace)
    assert value == 12
    assert calls == [2]
    assert [(target, arguments[0]) for target, arguments in trace] == [(callee, 2)]


def test_loaded_callee_executes_real_instructions_and_returns_to_caller():
    base, entry, callee = 0x10000000, 0x80010000, 0x80011000
    code = packed(immediate(9, 4, 2, 9), register(8, 31, 0, 0), 0)
    value, _ = execute(caller_fixture(callee), entry, [1], bytearray(256), base,
                       stack_pointer=base+256, code_regions={callee: code})
    assert value == 13


@pytest.mark.parametrize('link_register', [31, 4])
def test_jalr_reads_target_before_link_write_and_executes_delay_slots(link_register):
    base, entry, target = 0x10000000, 0x80010000, 0x80011000
    caller = packed(register(0x21,31,0,17), register(9,4,0,link_register),
                    immediate(9,0,2,7), register(8,17,0,0), immediate(9,2,2,1))
    callee = packed(register(0x21,link_register,0,3),
                    register(8,link_register,0,0), immediate(9,2,2,2))
    registers, trace = [], []
    value, _ = execute(caller,entry,[target],bytearray(16),base,
                       code_regions={target:callee},registers_out=registers,call_trace=trace)
    assert value == 10 and registers[3] == entry+12
    assert len(trace) == 1 and trace[0][0] == target
    assert trace[0][1][0] == (entry+12 if link_register==4 else target)


def test_jalr_hook_observes_delay_slot_and_preserves_callee_saved_state():
    base, entry, target = 0x10000000, 0x80010000, 0x80011000
    caller = bytearray(caller_fixture(target))
    caller[12:16] = packed(register(9,7,0,31))
    trace, observed = [], []
    def hook(arguments,memory,memory_base):
        observed.append(arguments[0])
        return 10
    value, _ = execute(bytes(caller),entry,[1,0,0,target],bytearray(256),base,
                       stack_pointer=base+256,hooks={target:hook},call_trace=trace)
    assert value == 12 and observed == [2]
    assert [(address,args[0])for address,args in trace] == [(target,2)]


def test_jalr_hook_rejects_non_o32_link_register():
    target=0x80011000
    with pytest.raises(ValueError,match='O32 ra'):
        execute(packed(register(9,4,0,4),0),0x80010000,[target],
                bytearray(16),0x10000000,hooks={target:lambda *args:0})


def test_hooks_cannot_replace_loaded_original_code():
    with pytest.raises(ValueError, match='must not replace'):
        execute(packed(0), 0x80010000, [], bytearray(16), 0x10000000,
                hooks={0x80010000: lambda *args: 0})


def test_hook_rejects_unsupported_load_in_call_delay_slot():
    entry, target, base = 0x80010000, 0x80011000, 0x10000000
    code = packed((3 << 26) | ((target >> 2) & 0x3ffffff), immediate(0x23, 29, 4, 0))
    with pytest.raises(ValueError, match='pending load'):
        execute(code, entry, [], bytearray(16), base, stack_pointer=base,
                hooks={target: lambda *args: 0})


def test_gp_load_reads_sparse_global_and_preserves_load_delay():
    base, entry, gp = 0x10000000, 0x80010000, 0x80100000
    code = packed(immediate(0x23, 28, 2, 0x34), register(8, 31, 0, 0), 0)
    value, _ = execute(code, entry, [], bytearray(16), base, global_pointer=gp,
                       data_regions={gp+0x34: bytearray(struct.pack('<I', 42))})
    assert value == 42


def test_gp_store_updates_only_the_named_sparse_region():
    base, entry, gp = 0x10000000, 0x80010000, 0x80100000
    code = packed(immediate(9, 0, 2, 7), immediate(0x2b, 28, 2, 0x34), register(8, 31, 0, 0), 0)
    global_word = bytearray(4)
    value, memory = execute(code, entry, [], bytearray(16), base, global_pointer=gp,
                            data_regions={gp+0x34: global_word})
    assert value == 7 and global_word == struct.pack('<I', 7)
    assert memory == bytes(16)


def test_overlapping_data_regions_cannot_hide_memory_changes():
    with pytest.raises(ValueError, match='overlapping data'):
        execute(packed(0), 0x80010000, [], bytearray(16), 0x10000000,
                data_regions={0x10000004: bytearray(8)})


@pytest.mark.parametrize('value,bound,expected', [
    (0xffffffff, 2, 1), (0x80000000, -1, 1), (0, -1, 0), (1, 2, 1), (2, 2, 0)])
def test_slti_uses_signed_word_and_signed_immediate(value, bound, expected):
    code = packed(immediate(10, 4, 2, bound), register(8, 31, 0, 0), 0)
    actual, _ = execute(code, 0x80010000, [value], bytearray(16), 0x10000000)
    assert actual == expected


@pytest.mark.parametrize('count,expected', [(0, 3), (31, 0x80000000), (32, 3), (63, 0x80000000), (0xffffffff, 0x80000000)])
def test_sllv_masks_shift_count_to_five_bits(count, expected):
    code = packed(register(4, 5, 4, 2), register(8, 31, 0, 0), 0)
    actual, _ = execute(code, 0x80010000, [3, count], bytearray(16), 0x10000000)
    assert actual == expected


@pytest.mark.parametrize('left,right,expected', [(0xffffffff, 0, 1), (0, 0xffffffff, 0), (0x80000000, 0x7fffffff, 1), (7, 7, 0)])
def test_slt_compares_signed_words(left, right, expected):
    code = packed(register(0x2a, 4, 5, 2), register(8, 31, 0, 0), 0)
    actual, _ = execute(code, 0x80010000, [left, right], bytearray(16), 0x10000000)
    assert actual == expected


@pytest.mark.parametrize('left,right,expected', [(0, 0, 0xffffffff), (0xffffffff, 0, 0), (0x12345678, 0x80000001, 0x6dcba986)])
def test_nor_complements_full_word_union(left, right, expected):
    code = packed(register(0x27, 4, 5, 2), register(8, 31, 0, 0), 0)
    actual, _ = execute(code, 0x80010000, [left, right], bytearray(16), 0x10000000)
    assert actual == expected


def test_initial_fifth_argument_uses_o32_caller_stack_word():
    base, entry = 0x10000000, 0x80010000
    code = packed(immediate(0x23, 29, 2, 16), register(8, 31, 0, 0), 0)
    actual, _ = execute(code, entry, [1, 2, 3, 4, 0xffffffff], bytearray(256), base,
                        stack_pointer=base+192)
    assert actual == 0xffffffff


def test_hook_fifth_argument_observes_store_in_call_delay_slot():
    base, entry, target = 0x10000000, 0x80010000, 0x80011000
    code = packed(immediate(9, 29, 29, -32), immediate(0x2b, 29, 31, 28),
                  immediate(9, 0, 8, 77), (3 << 26) | ((target >> 2) & 0x3ffffff),
                  immediate(0x2b, 29, 8, 16), immediate(0x23, 29, 31, 28),
                  immediate(9, 29, 29, 32), register(8, 31, 0, 0), 0)
    observed, trace = [], []
    def hook(arguments, memory, memory_base):
        observed.append(arguments)
        return arguments[4]
    actual, _ = execute(code, entry, [11, 22, 33, 44], bytearray(256), base,
                        stack_pointer=base+192, hooks={target: hook},
                        hook_arg_counts={target: 5}, call_trace=trace)
    assert actual == 77 and observed == [(11, 22, 33, 44, 77)]
    assert trace == [(target, observed[0])]


def test_stack_arguments_require_mapped_caller_space():
    with pytest.raises(ValueError, match='mapped caller stack'):
        execute(packed(0), 0x80010000, [1]*5, bytearray(16), 0x10000000)
    with pytest.raises(ValueError, match='outside mapped data'):
        execute(packed(0), 0x80010000, [1]*5, bytearray(16), 0x10000000, stack_pointer=0x10000000)
