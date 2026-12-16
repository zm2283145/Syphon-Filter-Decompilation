"""Original callback effects and bounded SDK registration; no hardware delivery claim."""
import struct
from prove_init import require, sha
from mips_leaf import execute


def effects(body, entry, gp, views, providers):
    fields = {g['name']: g for g in views}
    cases = [
        dict(id='interrupt_continue', mode=1, intr=1, x=0, w=8, clip_x=0, clip_w=64, index=0),
        dict(id='no_interrupt_finish', mode=1, intr=0, x=60, w=8, clip_x=0, clip_w=64, index=1),
        dict(id='other_mode_continue', mode=2, intr=1, x=0, w=8, clip_x=0, clip_w=64, index=1),
        dict(id='negative_signed_rect', mode=0xffffffff, intr=0xffffffff, x=-30000, w=-20, clip_x=-31000, clip_w=100, index=0),
        dict(id='threshold_equal', mode=0, intr=1, x=48, w=8, clip_x=0, clip_w=64, index=0),
        dict(id='threshold_above', mode=0, intr=1, x=49, w=8, clip_x=0, clip_w=64, index=1),
        dict(id='halfword_wrap', mode=0, intr=0, x=32760, w=20, clip_x=32767, clip_w=32767, index=0),
        dict(id='interrupt_mutates_threshold', mode=1, intr=1, x=0, w=8, clip_x=0, clip_w=64, index=0),
        dict(id='decode_mutates_index', mode=0, intr=0, x=0, w=8, clip_x=0, clip_w=64, index=0),
        dict(id='sync_mutates_index', mode=0, intr=0, x=60, w=8, clip_x=0, clip_w=64, index=1),
        dict(id='load_mutates_state', mode=1, intr=1, x=0, w=8, clip_x=0, clip_w=64, index=1)]
    results = []
    arities = dict(StCdInterrupt=0, DecDCTout=2, DrawSync=1, LoadImage=2)
    for case in cases:
        spans = []
        for field in sorted(views, key=lambda g: int(g['address'], 16)):
            left, right = (int(field['address'], 16) - 16, int(field['address'], 16) + field['size'] + 16)
            if spans and left <= spans[-1][1]:
                spans[-1][1] = max(spans[-1][1], right)
            else:
                spans.append([left, right])
        buffers = {left: bytearray([167] * (right - left)) for left, right in spans}

        def storage(address, size):
            for base, data in buffers.items():
                if base <= address and address + size <= base + len(data):
                    return (data, address - base)
            raise ValueError('Callback access exceeds the explicit minimum RAM views')

        def put(name, value, width=None, offset=0):
            g = fields[name]
            width = width or g['size']
            data, at = storage(int(g['address'], 16) + offset, width)
            data[at:at + width] = (value & (1 << 8 * width) - 1).to_bytes(width, 'little')
        for g in views:
            put(g['name'], 0)
        put('sf_movie_mode_80141A30', case['mode'])
        put('StCdIntrFlag', case['intr'])
        put('sf_movie_out_index', case['index'])
        put('sf_movie_word_80142A10', 0x456789ab)
        put('sf_movie_out_buffers', 0x80071000, 4)
        put('sf_movie_out_buffers', 0x80072000, 4, 4)
        for key, value in [('sf_movie_rect_80142A1C', case['x']), ('sf_movie_rect_80142A14', case['clip_x'])]:
            put(key, value, 2)
        put('sf_movie_rect_80142A1C', case['w'], 2, 4)
        put('sf_movie_rect_80142A14', case['clip_w'], 2, 4)
        put('sf_movie_frame_done', 90)
        before = {a: bytes(data) for a, data in buffers.items()}

        def state():
            result = {}
            for name, g in fields.items():
                data, at = storage(int(g['address'], 16), g['size'])
                result[name] = bytes(data[at:at+g['size']]).hex()
            return result

        def mutate(name):
            if case['id'] == 'interrupt_mutates_threshold' and name == 'StCdInterrupt':
                put('sf_movie_rect_80142A1C', 100, 2)
                put('StCdIntrFlag', 0x87654321)
            if case['id'] == 'decode_mutates_index' and name == 'DecDCTout':
                put('sf_movie_out_index', 1)
            if case['id'] == 'sync_mutates_index' and name == 'DrawSync':
                put('sf_movie_out_index', 0)
                put('sf_movie_frame_done', 0)
            if case['id'] == 'load_mutates_state' and name == 'LoadImage':
                put('sf_movie_rect_80142A1C', 32760, 2)
                put('sf_movie_rect_80142A1C', 20, 2, 4)
                put('sf_movie_out_index', 1)
                put('sf_movie_frame_done', 204)
        calls, hooks = ([], {})
        for provider in providers:
            name = provider['name']

            def hook(arguments, memory, base, name=name):
                args = list(arguments[:arities[name]])
                if name == 'LoadImage':
                    require(args[0] == int(fields['sf_movie_rect_80142A1C']['address'], 16), 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
                    args[0] = 'sf_movie_rect_80142A1C'
                calls.append(dict(name=name, arguments=args, state_before_call=state()))
                mutate(name)
                return 0x87654321
            hooks[int(provider['address'], 16)] = hook
        initial = state()
        execute(body, entry, [], bytearray(4096), 0x80020000, max_steps=512, stack_pointer=0x80020800, global_pointer=gp, hooks=hooks, data_regions=buffers)
        actual = state()
        allowed = {at for g in fields.values() for at in range(int(g['address'], 16), int(g['address'], 16) + g['size'])}
        require(all((a == b or start + i in allowed for start, data in buffers.items() for i, (a, b) in enumerate(zip(before[start], data)))), 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
        for at, data in before.items():
            buffers[at][:] = data
        expected_calls = []

        def expect(name, args):
            expected_calls.append(dict(name=name, arguments=args, state_before_call=state()))
            mutate(name)

        def word(name):
            return int.from_bytes(bytes.fromhex(state()[name]), 'little')

        def half(name, offset):
            return int.from_bytes(bytes.fromhex(state()[name])[offset:offset + 2], 'little', signed=True)
        if case['mode'] == 1 and case['intr'] == 1:
            expect('StCdInterrupt', [])
            put('StCdIntrFlag', 0)
        if half('sf_movie_rect_80142A1C', 0) + 2 * half('sf_movie_rect_80142A1C', 4) <= half('sf_movie_rect_80142A14', 0) + half('sf_movie_rect_80142A14', 4):
            expect('DecDCTout', [0x80071000 + word('sf_movie_out_index') * 4096, 0x456789ab])
        else:
            expect('DrawSync', [0])
            put('sf_movie_frame_done', 1)
        nxt = int(word('sf_movie_out_index') == 0)
        put('sf_movie_out_index', nxt)
        expect('LoadImage', ['sf_movie_rect_80142A1C', 0x80071000 + nxt * 4096])
        put('sf_movie_rect_80142A1C', half('sf_movie_rect_80142A1C', 0) + half('sf_movie_rect_80142A1C', 4), 2)
        require(calls == expected_calls and actual == state(), 'MovieOutCallback original ordered-effect or SDK registration invariant failed: ' + repr(case['id']))
        results.append(dict(id=case['id'], initial_minimum_state=initial, opaque_provider_calls=calls, final_minimum_state=actual, minimum_neighbors_preserved=True, incidental_V0_not_an_original_void_return_contract=True))
    return results


def registration(row, image, bank, load):
    contexts = {c['name']: c for c in row['registration_contexts']}
    mapping = {}
    code = {}
    for c in contexts.values():
        at = int(c['address'], 16)
        original = bank[at - load:at - load + c['checked_window_size']] if c['name'] == 'DecDCToutCallback' else image['data'][at - image['load']:at - image['load'] + c['checked_window_size']]
        require(len(original) == c['checked_window_size'] and sha(original) == c['target_sha256'], 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
        code[at] = original
        mapping[int(c['source_address'], 16)] = at
        for pair in c['original_operand_pairs']:
            old, new = (int(pair['source_address'], 16), int(pair['target_address'], 16))
            require(old not in mapping or mapping[old] == new, 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
            mapping[old] = new
    address = lambda name: int(contexts[name]['address'], 16)
    ptr, table = (int(row['dispatch_pointer_address'], 16), int(row['dispatch_table_address'], 16))
    state, context_ptr, slots = (mapping[0x8010e2b0], mapping[0x8010e2ec], mapping[0x8010f38c])
    original_word = lambda at: struct.unpack_from('<I', image['data'], at - image['load'])[0]
    require(ptr == mapping[0x8010f338] and original_word(ptr) == table, 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    require(original_word(table + 4) == 0 and original_word(table + 12) == address('reset_indirect_initializer'), 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    require(context_ptr == state + 60 and image['data'][state - image['load']:state - image['load'] + 2] == b'\x00\x00', 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    mmio = {mapping[old]: original_word(mapping[old]) for old in (0x8010f33c, 0x8010f340, 0x8010f344, 0x8010f388)}
    require(list(mmio.values()) == [0x1f801070, 0x1f801074, 0x1f8010f0, 0x1f8010f4], 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    dicr = mmio[mapping[0x8010f388]]
    views = [(ptr, 4), (table, 24), (state, 2), (context_ptr, 4), (slots, 32)]
    views.extend(((at, 4) for at in mmio))
    views.extend(((at, 2 if at in (0x1f801070, 0x1f801074) else 4) for at in mmio.values()))
    spans = []
    for at, size in sorted(views):
        left, right = (at - 16, at + size + 16)
        if spans and left <= spans[-1][1]:
            spans[-1][1] = max(spans[-1][1], right)
        else:
            spans.append([left, right])
    buffers = {left: bytearray([167] * (right - left)) for left, right in spans}

    def storage(at, size):
        for start, data in buffers.items():
            if start <= at and at + size <= start + len(data):
                return (data, at - start)
        raise ValueError('SDK registration exceeds its explicit RAM/MMIO word views')

    def write(at, value, width=4):
        data, off = storage(at, width)
        data[off:off + width] = (value & (1 << width * 8) - 1).to_bytes(width, 'little')

    def word(at):
        data, off = storage(at, 4)
        return int.from_bytes(data[off:off + 4], 'little')
    for at, size in views:
        data, off = storage(at, size)
        data[off:off + size] = image['data'][at - image['load']:at - image['load'] + size] if at >= image['load'] else bytes(size)
    for i in range(8):
        write(slots + 4 * i, 0xabc00000 + i)
    before = {at: bytes(data) for at, data in buffers.items()}
    roles = {state: 'reset_minimum_state', state + 56: 'opaque_context_argument', state + 4120: 'undereferenced_context_pointer', table: 'dispatch_table', slots: 'eight_observed_DMA_slots', int(row['address'], 16): 'MovieOutCallback', 0x80073000: 'opaque_replacement_not_executed'}
    roles.update({int(c['address'], 16): c['name'] for c in contexts.values()})
    opaque = [(0x800e4820, 'opaque_reset_state_helper', 2, 0), (0x800ec864, 'opaque_context_guard', 1, 0), (0x800e43f0, 'opaque_nonlocal_path_not_taken', 0, 0), (0x800e4884, 'opaque_context_installer', 1, 0), (0x800e4894, 'opaque_table20_provider', 0, 0x81234560), (0x800e484c, 'opaque_callback_table_consumer', 1, 0), (0x800e3f44, 'opaque_reset_exit', 0, 0), (0x800e41b4, 'opaque_IRQ_registration', 2, 0)]
    hooks, events = ({}, [])
    for old, name, arity, result in opaque:

        def hook(arguments, memory, base, name=name, arity=arity, result=result):
            events.append(dict(name=name, arguments=[roles.get(v, v) for v in arguments[:arity]]))
            return result
        hooks[mapping[old]] = hook

    def run(name, args):
        trace, access = ([], [])
        at = address(name)
        result, _ = execute(code[at], at, args, bytearray(4096), 0x80020000, stack_pointer=0x80020800, max_steps=2048, global_pointer=image['gp'], code_regions=code, hooks=hooks, call_trace=trace, access_log=access, data_regions=buffers)
        actual_code = [roles.get(target, hex(target)) for target, arguments in trace if target in code]
        return (result, actual_code, access)
    result, trace, access = run('ResetCallback', [])
    require(result == state and word(table + 4) == address('DMA_callback_setter') and (word(table + 20) == 0x81234560), 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    require(all((word(slots + 4 * i) == 0 for i in range(8))) and word(dicr) == 0, 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    flag, off = storage(state, 2)
    require(flag[off:off + 2] == b'\x01\x00', 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    require(word(context_ptr) == state + 4120, 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    require(trace == ['reset_indirect_initializer', 'DMA_initializer', 'DMA_clear_eight_slots'], 'MovieOutCallback original ordered-effect or SDK registration invariant failed: ' + repr(trace))
    require(events == [dict(name='opaque_reset_state_helper', arguments=['reset_minimum_state', 1050]), dict(name='opaque_context_guard', arguments=['opaque_context_argument']), dict(name='opaque_context_installer', arguments=['opaque_context_argument']), dict(name='opaque_table20_provider', arguments=[]), dict(name='opaque_IRQ_registration', arguments=[3, 'DMA_interrupt_dispatch']), dict(name='opaque_callback_table_consumer', arguments=['dispatch_table']), dict(name='opaque_reset_exit', arguments=[])], 'MovieOutCallback original ordered-effect or SDK registration invariant failed: ' + repr(events))
    initializer_events = list(events)
    stable = {at: bytes(data) for at, data in buffers.items()}
    result, trace, _ = run('ResetCallback', [])
    require(result == 0 and trace == ['reset_indirect_initializer'] and (events == initializer_events), 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    require(all((bytes(data) == stable[at] for at, data in buffers.items())), 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    cases = []
    callback = int(row['address'], 16)
    for label, new, old, seed, expected in [('register_actual_callback', callback, 0, None, 0x820000), ('same_callback_no_writes', callback, callback, None, 0x820000), ('replace_returns_old', 0x80073000, callback, 0x810123, 0x830123), ('unregister_returns_old', 0, 0x80073000, None, 0x810123), ('same_null_no_writes', 0, 0, None, 0x810123), ('reregister_actual_callback', callback, 0, None, 0x830123)]:
        if seed is not None:
            write(dicr, seed)
        value, trace, access = run('DecDCToutCallback', [new])
        require(value == old and word(slots + 4) == new and (word(dicr) == expected), 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
        require(trace == ['DMACallback', 'DMA_callback_setter'], 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
        writes = [(at, width) for kind, at, width in access if kind == 'write' and at in (slots + 4, dicr)]
        require(writes == ([] if 'no_writes' in label else [(slots + 4, 4), (dicr, 4)]), 'MovieOutCallback original ordered-effect or SDK registration invariant failed: ' + repr(writes))
        require(all((word(slots + 4 * i) == 0 for i in range(8) if i != 1)), 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
        cases.append(dict(id=label, argument=roles.get(new, new), result=roles.get(value, value), slot1_after=roles.get(new, new), DICR_written_word=expected, original_call_chain=trace, same_pointer_has_no_slot_or_register_write=not writes))
    allowed = set()
    for at, size in [(state, 2), (context_ptr, 4), (slots, 32), (table + 4, 4), (table + 20, 4), *[(at, 2 if at in (0x1f801070, 0x1f801074) else 4) for at in mmio.values()]]:
        allowed.update(range(at, at + size))
    require(all((a == b or start + i in allowed for start, data in buffers.items() for i, (a, b) in enumerate(zip(before[start], data)))), 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    require(events == initializer_events, 'MovieOutCallback original ordered-effect or SDK registration invariant failed')
    return dict(cold_ResetCallback_original_chain=['ResetCallback', 'reset_indirect_initializer', 'DMA_initializer', 'DMA_clear_eight_slots'], cold_initializer_opaque_calls=initializer_events, original_reset_guard_preserves_initialized_state=True, actual_returned_DMA_setter_installed_in_original_null_table4=True, actual_clear_loop_clears_all_eight_observed_slots=True, registration_cases=cases, only_documented_minimum_RAM_or_MMIO_views_written=True, minimum_neighbors_preserved=True, MMIO_scope='original word-write operands only; hardware, IRQ delivery and W1C not emulated', dispatch_scope='authenticated original context only; no interrupt-dispatch execution claim', callback_scope='separately executed original callback cases, not a delivered hardware interrupt', SDK_implementation_credit=0)
