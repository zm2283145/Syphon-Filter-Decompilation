"""Original MovieOpen effects with explicit opaque providers and minimum RAM views."""
from mips_leaf import execute
from track import sha

CASES = [
    dict(id='null_path', path=0, expected_return=1),
    dict(id='file_error', file_error=7, expected_return=5),
    dict(id='negative_x_after_file_open', x=-1, expected_return=1),
    dict(id='negative_y_after_file_open', y=-1, expected_return=1),
    dict(id='open_close_error_twice', opened=1, close_error=9, expected_return=9),
    dict(id='ring_larger_than_buffer', buf_size=1024, expected_return=31),
    dict(id='success_color1', color=1, expected_return=0),
    dict(id='success_color2_nonpositive_end', color=2, last_frame=0, expected_return=0),
    dict(id='success_color0_negative_end', color=0, last_frame=-5, expected_return=0),
    dict(id='reopen_success', opened=1, color=1, expected_return=0),
]
ARITIES = dict(EGSFileOpen=2, MovieClose=0, EGSDeviceGraphicsGetColorMode=1, EGSDebugAssert=4,
               DecDCTvlcBuild=1, StSetRing=2, StClearRing=0, StSetStream=5,
               DecDCTReset=1, DecDCToutCallback=1, MovieOutCallback=0)


def exercise(case, body, entry, views, callees, image, color_fn):
    fields = {g['name']: g for g in views}
    color_word = color_fn['global_symbols'][0]
    fields[color_word['name']] = color_word
    spans = []
    for g in sorted(fields.values(), key=lambda g: int(g['address'], 16)):
        start, end = int(g['address'], 16) - 16, int(g['address'], 16) + g['size'] + 16
        if spans and start <= spans[-1][1]:
            spans[-1][1] = max(end, spans[-1][1])
        else:
            spans.append([start, end])
    buffers = {start: bytearray([0xa7] * (end - start)) for start, end in spans}

    def storage(address, width):
        for start, data in buffers.items():
            if start <= address and address + width <= start + len(data):
                return data, address - start
        raise ValueError('Original MOVIE access exceeds its explicit minimum RAM views')

    def put(address, value, width=4):
        data, at = storage(address, width)
        data[at:at + width] = (value & ((1 << (width * 8)) - 1)).to_bytes(width, 'little')

    for g in fields.values():
        data, at = storage(int(g['address'], 16), g['size'])
        data[at:at + g['size']] = bytes(g['size'])
    put(int(fields['sf_movie_ring_sectors']['address'], 16), 2)
    put(int(fields['sf_movie_open']['address'], 16), case.get('opened', 0), fields['sf_movie_open']['size'])
    put(int(color_word['address'], 16), case.get('color', 1))
    before = {a: bytes(data) for a, data in buffers.items()}
    calls, hooks, hook_counts = [], {}, {}
    pointer_roles = {int(g['address'], 16): g['name'] for g in fields.values()}
    pointer_roles.update({int(c['address'], 16): c['name'] for c in callees})
    pointer_arguments = dict(EGSFileOpen={1}, EGSDeviceGraphicsGetColorMode={0},
                             EGSDebugAssert={2}, DecDCToutCallback={0})
    for callee in callees:
        name, address = callee['name'], int(callee['address'], 16)
        if name == 'EGSDeviceGraphicsGetColorMode':
            if address != int(color_fn['address'], 16):
                raise ValueError('Original color20 provider binding differs')
            continue
        arity = ARITIES[name]

        def provider(args, memory, base, name=name, arity=arity):
            values = list(args[:arity])
            for i in pointer_arguments.get(name, set()):
                values[i] = pointer_roles[values[i]]
            calls.append(dict(name=name, arguments=values))
            if name == 'EGSFileOpen':
                if not case.get('file_error'):
                    put(args[1], 0x12345678)
                return case.get('file_error', 0)
            if name == 'MovieClose':
                return case.get('close_error', 0)
            if name == 'EGSDebugAssert':
                raise ValueError('Unexpected assertion in a non-null-buffer original case')
            return 0

        hooks[address] = provider
        if arity > 4:
            hook_counts[address] = arity
    color_entry = int(color_fn['address'], 16)
    color_body = image['data'][color_entry - image['load']:color_entry - image['load'] + color_fn['size']]
    if color_fn['size'] != 20 or sha(color_body) != color_fn['target_sha256']:
        raise ValueError('Original color20 fingerprint changed')
    arguments = [case.get('path', 0x80071000), case.get('x', 30), case.get('y', 20),
                 case.get('last_frame', 50), 0x80070000, 0x80060000, case.get('buf_size', 65536)]
    trace = []
    result, _ = execute(body, entry, arguments, bytearray(1024), 0x80020000,
                        stack_pointer=0x80020100, max_steps=2048, global_pointer=image['gp'],
                        hooks=hooks, hook_arg_counts=hook_counts, data_regions=buffers,
                        code_regions={color_entry: color_body}, call_trace=trace)
    if result != case['expected_return']:
        raise ValueError('Original MovieOpen return differs from the independently observed case')
    permitted, state = set(), {}
    for name, g in fields.items():
        address, size = int(g['address'], 16), g['size']
        permitted.update(range(address, address + size))
        data, at = storage(address, size)
        state[name] = data[at:at + size].hex()
    if any(a != b and start + i not in permitted for start, data in buffers.items()
           for i, (a, b) in enumerate(zip(before[start], data))):
        raise ValueError('Original MovieOpen modified neighboring bytes')
    if case['id'] == 'open_close_error_twice' and [c['name'] for c in calls] != ['EGSFileOpen', 'MovieClose', 'MovieClose']:
        raise ValueError('Original repeated close-error behavior changed')
    if case['expected_return'] == 0:
        expected = (['EGSFileOpen'] + (['MovieClose'] if case.get('opened') else [])
                    + ['DecDCTvlcBuild', 'StSetRing', 'StClearRing', 'StSetStream', 'DecDCTReset', 'DecDCToutCallback'])
        if [c['name'] for c in calls] != expected:
            raise ValueError('Original successful provider order changed')
        stream = next(c for c in calls if c['name'] == 'StSetStream')
        expected = [int(case.get('color', 1) == 1), 1,
                    case.get('last_frame', 50) if case.get('last_frame', 50) > 0 else 0xffffffff, 0, 0]
        if (stream['arguments'] != expected or int.from_bytes(bytes.fromhex(state['sf_movie_open']), 'little') != 1
                or not any(target == color_entry for target, _ in trace)):
            raise ValueError('Original stream parameters or actual color20 execution changed')
    return dict(id=case['id'], result=result, observed_opaque_provider_calls=calls,
                minimum_field_state=state, original_color20_executed=any(target == color_entry for target, _ in trace),
                neighboring_bytes_preserved=True)
