"""Original control and operand contexts, never SDK reconstruction credit."""
import struct

from compare_builds import normalize


def indexed_normalize(data, gp):
    normalized, references = normalize(data, gp)
    words = struct.unpack('<' + 'I' * (len(data) // 4), data)
    result = list(struct.unpack('<' + 'I' * len(words), normalized))
    upper, producers = {}, {}
    for i, word in enumerate(words):
        upper = {r: state for r, state in upper.items() if i - state[1] <= 8}
        op, rs, rt, rd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
        immediate = (word & 0x7fff) - (word & 0x8000)
        if op == 15:
            if 0x8000 <= word & 0xffff <= 0x8020:
                upper[rt] = ((word & 0xffff) << 16, i, False)
            else:
                upper.pop(rt, None)
        elif op == 0 and word & 63 == 33 and (rs in upper) != (rt in upper):
            base = upper.get(rs, upper.get(rt))
            upper[rd] = (base[0], base[1], True)
        elif op == 0 and word & 63 == 33 and (rs == 28 or rt == 28):
            upper[rd] = (gp, i, True)
        elif (op in (8, 9, 13) or 0x20 <= op <= 0x3a) and rs in upper:
            base, producer, indexed = upper[rs]
            address = (base | (word & 0xffff)) if op == 13 else (base + immediate) & 0xffffffff
            if indexed and 0x80000000 <= address < 0x80200000:
                result[i] = word & 0xffff0000
                if words[producer] >> 26 == 15:
                    result[producer] = words[producer] & 0xffff0000
                references[i] = ('indexed_absolute', address)
                producers[i] = producer
            if op in (8, 9, 13) or 0x20 <= op <= 0x27:
                upper.pop(rt, None)
        elif op == 0:
            if word & 63 not in (8, 9, 24, 25, 26, 27):
                upper.pop(rd, None)
        elif op in range(8, 15) or 0x20 <= op <= 0x27:
            upper.pop(rt, None)
    return struct.pack('<' + 'I' * len(result), *result), references, producers


def compare_context(source, source_entry, source_gp, target, target_entry, target_gp):
    if not source or len(source) != len(target) or len(source) % 4:
        raise ValueError('Original context must contain equal complete instruction windows')
    a, ar, producers = indexed_normalize(source, source_gp)
    b, br, _ = indexed_normalize(target, target_gp)
    if a != b or set(ar) != set(br):
        raise ValueError('Original context differs beyond decoded address operands')
    aw = struct.unpack('<' + 'I' * (len(source) // 4), source)
    bw = struct.unpack('<' + 'I' * (len(target) // 4), target)
    allowed = set(ar)
    for i, (kind, address) in ar.items():
        if kind != br[i][0]:
            raise ValueError('Original context operand kinds differ')
        if kind == 'jump' and source_entry <= address < source_entry + len(source):
            if br[i][1] - target_entry != address - source_entry:
                raise ValueError('Original internal control edge differs')
        if kind == 'indexed_absolute':
            allowed.add(producers[i])
        elif kind == 'absolute':
            register = aw[i] >> 21 & 31
            upper = [j for j in range(max(0, i - 8), i)
                     if aw[j] >> 26 == 15 and aw[j] >> 16 & 31 == register]
            if not upper:
                raise ValueError('Original address operand has no decoded upper producer')
            allowed.add(upper[-1])
    if any(a != b and i not in allowed for i, (a, b) in enumerate(zip(aw, bw))):
        raise ValueError('Original non-address instruction changed')
    return a, [dict(offset=4 * i, kind=ar[i][0], source_address=hex(ar[i][1]),
                    target_address=hex(br[i][1])) for i in sorted(ar)]


def _signed_division_guards(words):
    guards = []
    for i in range(len(words) - 10):
        dividend, divisor = words[i] >> 21 & 31, words[i] >> 16 & 31
        result, operation = words[i + 10] >> 11 & 31, words[i + 10] & 63
        if dividend < 2 or divisor < 2 or result == 0 or operation not in (16, 18):
            continue
        expected = (
            dividend << 21 | divisor << 16 | 26,
            5 << 26 | divisor << 21 | 2,
            0, 7 << 16 | 13,
            9 << 26 | 1 << 16 | 0xffff,
            5 << 26 | divisor << 21 | 1 << 16 | 4,
            15 << 26 | 1 << 16 | 0x8000,
            5 << 26 | dividend << 21 | 1 << 16 | 2,
            0, 6 << 16 | 13,
            result << 11 | operation)
        if tuple(words[i:i + 11]) == expected:
            guards.append(dict(division_offset=4 * i, dividend_register=dividend,
                               divisor_register=divisor, result_register=result,
                               result_operation='quotient' if operation == 18 else 'remainder',
                               zero_exception_offset=4 * (i + 3),
                               overflow_exception_offset=4 * (i + 9), result_offset=4 * (i + 10)))
    return guards


def closure(data, address, *, compiler_division_guards=False):
    if not data or len(data) % 4:
        raise ValueError('Original graph requires a complete instruction window')
    words = struct.unpack('<' + 'I' * (len(data) // 4), data)
    guards = _signed_division_guards(words) if compiler_division_guards else []
    supported_exceptions = {}
    for guard in guards:
        for key, code, condition in (('zero_exception_offset', 7, 'division_by_zero'),
                                     ('overflow_exception_offset', 6, 'signed_division_overflow')):
            supported_exceptions[guard[key] // 4] = dict(
                offset=guard[key], division_offset=guard['division_offset'],
                break_code=code, kind=condition)
    exceptions = []
    pending = [0]
    visited, delays, returns, tails, unknown = set(), set(), set(), [], []
    while pending:
        i = pending.pop()
        if i in visited:
            continue
        if not 0 <= i < len(words):
            unknown.append(dict(kind='edge_outside_checked_window', offset=i * 4))
            continue
        visited.add(i)
        w = words[i]
        op, rs, funct = w >> 26, (w >> 21) & 31, w & 63
        if i in supported_exceptions and supported_exceptions[i]['division_offset'] // 4 in visited:
            exceptions.append(supported_exceptions[i])
            continue
        if op in (20, 21, 22, 23) or (op == 1 and ((w >> 16) & 31) not in (0, 1)) or (op == 0 and funct in (12, 13)):
            unknown.append(dict(kind='unsupported_branch_or_exception', offset=i * 4))
            continue
        delayed = op in (1, 2, 3, 4, 5, 6, 7) or (op == 0 and funct in (8, 9)) or (op in (16, 17, 18, 19) and rs == 8)
        if delayed:
            if i + 1 >= len(words):
                unknown.append(dict(kind='missing_delay_slot', offset=i * 4))
                continue
            delays.add(i + 1)
            delay = words[i + 1]
            dop, drs = delay >> 26, (delay >> 21) & 31
            if compiler_division_guards and (dop in (20, 21, 22, 23)
                                             or dop == 0 and (delay & 63) in (12, 13)):
                kind = 'unsupported_exception_in_delay_slot' if dop == 0 else 'unsupported_branch_in_delay_slot'
                unknown.append(dict(kind=kind, offset=(i + 1) * 4))
                continue
            if dop in (1, 2, 3, 4, 5, 6, 7) or (dop == 0 and (delay & 63) in (8, 9)) or (dop in (16, 17, 18, 19) and drs == 8):
                unknown.append(dict(kind='control_transfer_in_delay_slot', offset=(i + 1) * 4))
                continue
        if op == 0 and funct == 8:
            if rs == 31:
                returns.add(i * 4)
            else:
                unknown.append(dict(kind='indirect_non_return_transfer', offset=i * 4))
        elif op in (2, 3):
            target = ((address + i * 4 + 4) & 0xf0000000) | ((w & 0x03ffffff) << 2)
            if op == 3:
                pending.append(i + 2)
            elif address <= target < address + len(data):
                pending.append((target - address) // 4)
            else:
                tails.append(dict(offset=i * 4, target=hex(target)))
        elif op == 0 and funct == 9:
            pending.append(i + 2)
        elif op in (1, 4, 5, 6, 7) or (op in (16, 17, 18, 19) and rs == 8):
            pending.extend((i + 2, i + 1 + ((w & 32767) - (w & 32768))))
        else:
            pending.append(i + 1)
    included = visited | delays
    end = 4 * (max(included) + 1)
    graph = dict(reachable_instruction_offsets=sorted(4 * i for i in visited),
                 delay_slot_offsets=sorted(4 * i for i in delays), return_offsets=sorted(returns),
                 checked_reachable_end_exclusive=end, unknown_transfers=unknown, external_tail_transfers=tails,
                 original_reachable_paths_closed=bool(returns) and not unknown and not tails,
                 unknown_interior_offsets=[4 * i for i in range(end // 4) if i not in included],
                 trailing_context_bytes_not_assigned_to_code=len(data) - end)
    if exceptions:
        graph['exception_exits'] = sorted(exceptions, key=lambda e: e['offset'])
        graph['compiler_signed_division_guards'] = [
            g for g in guards if g['division_offset'] // 4 in visited]
    return graph
