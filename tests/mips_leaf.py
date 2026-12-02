"""Independent R3000 subset for recovered routines and selected call sequences.

This is test support, not a general emulator. Unsupported instructions fail.
It models branch delay slots and one-instruction load delays.
"""
import struct


class MipsArithmeticOverflow(RuntimeError):
    def __init__(self,pc):
        self.pc=pc
        super().__init__(f"MIPS signed arithmetic overflow at {pc:08X}")


class MipsBreak(RuntimeError):
    def __init__(self, raw_code, pc):
        self.raw_code, self.pc = raw_code, pc
        self.code, self.subcode = raw_code >> 10, raw_code & 0x3ff
        super().__init__(f'MIPS BREAK {self.code},{self.subcode} at {pc:08X}')


def execute(code, entry, arguments, memory, memory_base, max_steps=256,
            code_regions=None, hooks=None, stack_pointer=0, call_trace=None, registers_out=None,
            data_regions=None, global_pointer=0, hook_arg_counts=None, access_log=None):
    """Execute original instructions; hooks model explicitly unverified callees.

    Loaded callees execute their real bytes. A hook represents a whole ABI call,
    clobbers caller-saved registers and returns via ra. Loads in a hooked call's
    delay slot are rejected rather than approximated. Scratch stack memory is
    supplied by the caller and remains visible in the returned memory.
    Disjoint data regions supply authored state or locally loaded original jump
    tables; gp is initialized from the executable's recorded context. Mutable
    buffers remain mutable in place; original tables can be immutable bytes.
    Extra O32 arguments occupy caller stack words beginning at sp+0x10.
    hook_arg_counts declares callees whose hooks inspect those argument words.
    """
    if len(arguments) > 16 or len(arguments) > 4 and not stack_pointer:
        raise ValueError('Stack arguments require mapped caller stack space; at most 16 arguments supported')
    buffers = sorted([(memory_base, memory), *(data_regions or {}).items()])
    previous_end = -1
    for address, data in buffers:
        if address < previous_end or address < 0 or address + len(data) > 0x100000000:
            raise ValueError('Invalid or overlapping data regions')
        previous_end = address + len(data)
    regions = dict(code_regions or {})
    if entry in regions and regions[entry] != code:
        raise ValueError('Conflicting entry code region')
    regions[entry] = code
    ranges = sorted(regions.items())
    previous_end = -1
    for address, data in ranges:
        if address % 4 or len(data) % 4 or address < previous_end:
            raise ValueError('Invalid or overlapping code regions')
        previous_end = address + len(data)
    hooks = hooks or {}
    if any(any(start <= target < start + len(data) for start, data in ranges) for target in hooks):
        raise ValueError('Hooks must not replace loaded original code')
    registers = [0] * 32
    registers[4:4 + min(len(arguments), 4)] = [value & 0xffffffff for value in arguments[:4]]
    registers[28] = global_pointer & 0xffffffff
    registers[29] = stack_pointer
    sentinel = 0x7fff0000
    registers[31] = sentinel
    pc, pending_branch, pending_load, pending_call = entry, None, None, None
    hi = lo = None
    gte_lzc_count = gte_lzc_ready_step = None

    def storage(address, width):
        for start, data in buffers:
            if start <= address and address + width <= start + len(data):
                return data, address - start
        raise ValueError(f'MIPS test access outside mapped data: {address:08X}')

    def read(address, width):
        if access_log is not None:
            access_log.append(("read", address, width))
        data, offset = storage(address, width)
        return int.from_bytes(data[offset:offset + width], 'little')

    def write(address, value, width):
        if access_log is not None:
            access_log.append(("write", address, width))
        data, offset = storage(address, width)
        data[offset:offset + width] = (value & ((1 << (width * 8)) - 1)).to_bytes(width, 'little')

    for i, value in enumerate(arguments[4:]):
        write(stack_pointer + 0x10 + i*4, value, 4)
    hook_arg_counts = hook_arg_counts or {}
    if any(target not in hooks or not isinstance(count, int) or not 4 <= count <= 16 for target, count in hook_arg_counts.items()):
        raise ValueError('Hook stack-argument counts must identify hooked callees and range from 4 to 16')

    def call_arguments(target):
        count = hook_arg_counts.get(target, 4)
        return tuple(registers[4:8]) + tuple(read(registers[29] + 0x10 + i*4, 4) for i in range(count-4))

    for step in range(max_steps):
        if pc == sentinel:
            if registers_out is not None:
                registers_out[:] = registers
            return registers[2], memory
        if pending_call == pc:
            if call_trace is not None:
                call_trace.append((pc, call_arguments(pc)))
            pending_call = None
        if pc in hooks:
            if pending_load or pending_branch is not None:
                raise ValueError('A callee hook cannot model a pending load or branch')
            result = hooks[pc](call_arguments(pc), memory, memory_base)
            # O32 call-clobbered registers. Callee-saved state and ra survive.
            for register in [2, 3, *range(4, 16), 24, 25]:
                registers[register] = (0xa5a50000 + register) & 0xffffffff
            registers[2] = result & 0xffffffff
            hi = lo = None  # HI/LO are caller-clobbered across ABI hooks.
            gte_lzc_count = gte_lzc_ready_step = None
            pc = registers[31]
            continue
        region = next(((start, data) for start, data in ranges if start <= pc and pc + 4 <= start + len(data)), None)
        if region is None or pc % 4:
            raise ValueError(f'MIPS test PC outside loaded code: {pc:08X}')
        start, data = region
        instruction = struct.unpack_from('<I', data, pc - start)[0]
        op, rs, rt, rd = instruction >> 26, (instruction >> 21) & 31, (instruction >> 16) & 31, (instruction >> 11) & 31
        immediate = instruction & 0xffff
        signed = (immediate & 0x7fff) - (immediate & 0x8000)
        branch, load, writes = None, None, {}
        if op == 0:
            fn = instruction & 63
            if fn == 0:
                writes[rd] = registers[rt] << ((instruction >> 6) & 31)
            elif fn == 2:
                writes[rd] = registers[rt] >> ((instruction >> 6) & 31)
            elif fn == 3:
                value = registers[rt]
                signed_value = value if value < 0x80000000 else value - 0x100000000
                writes[rd] = signed_value >> ((instruction >> 6) & 31)
            elif fn == 4:
                writes[rd] = registers[rt] << (registers[rs] & 31)
            elif fn in (6, 7):
                value = registers[rt]
                if fn == 7 and value & 0x80000000:
                    value -= 0x100000000
                writes[rd] = value >> (registers[rs] & 31)
            elif fn == 8:
                branch = registers[rs]
            elif fn == 9:
                branch = registers[rs]
                if rd != 31 and branch in hooks:
                    raise ValueError('A callee hook requires the O32 ra link register')
                writes[rd] = pc + 8
                pending_call = branch
            elif fn == 0x0d:
                raise MipsBreak((instruction >> 6) & 0xfffff, pc)
            elif fn in (0x10, 0x12):
                value = hi if fn == 0x10 else lo
                if value is None:
                    raise ValueError('HI/LO result unavailable before DIV or after invalid DIV/callee hook')
                writes[rd] = value
            elif fn == 0x18:
                left = registers[rs] if registers[rs] < 0x80000000 else registers[rs] - 0x100000000
                right = registers[rt] if registers[rt] < 0x80000000 else registers[rt] - 0x100000000
                product = left * right
                hi, lo = (product >> 32) & 0xffffffff, product & 0xffffffff
            elif fn == 0x1a:
                numerator = registers[rs] if registers[rs] < 0x80000000 else registers[rs] - 0x100000000
                divisor = registers[rt] if registers[rt] < 0x80000000 else registers[rt] - 0x100000000
                if divisor == 0 or numerator == -0x80000000 and divisor == -1:
                    # Leave guard instructions to raise their explicit BREAK.
                    hi = lo = None
                else:
                    quotient = abs(numerator) // abs(divisor)
                    if (numerator < 0) != (divisor < 0):
                        quotient = -quotient
                    lo = quotient & 0xffffffff
                    hi = (numerator - quotient * divisor) & 0xffffffff
            elif fn == 0x21:
                writes[rd] = registers[rs] + registers[rt]
            elif fn == 0x22:
                left = registers[rs] if registers[rs] < 0x80000000 else registers[rs] - 0x100000000
                right = registers[rt] if registers[rt] < 0x80000000 else registers[rt] - 0x100000000
                value = left - right
                if not -0x80000000 <= value <= 0x7fffffff:
                    raise MipsArithmeticOverflow(pc)
                writes[rd] = value
            elif fn == 0x23:
                writes[rd] = registers[rs] - registers[rt]
            elif fn == 0x25:
                writes[rd] = registers[rs] | registers[rt]
            elif fn == 0x24:
                writes[rd] = registers[rs] & registers[rt]
            elif fn == 0x26:
                writes[rd] = registers[rs] ^ registers[rt]
            elif fn == 0x27:
                writes[rd] = ~(registers[rs] | registers[rt])
            elif fn == 0x2a:
                left = registers[rs] if registers[rs] < 0x80000000 else registers[rs] - 0x100000000
                right = registers[rt] if registers[rt] < 0x80000000 else registers[rt] - 0x100000000
                writes[rd] = int(left < right)
            elif fn == 0x2b:
                writes[rd] = int(registers[rs] < registers[rt])
            else:
                raise NotImplementedError(f'R instruction {instruction:08X}')
        elif op == 1 and rt in (0, 1):
            negative = bool(registers[rs] & 0x80000000)
            if negative == (rt == 0):
                branch = pc + 4 + signed * 4
        elif op in (2, 3):
            branch = ((pc + 4) & 0xf0000000) | ((instruction & 0x3ffffff) << 2)
            if op == 3:
                writes[31] = pc + 8
                pending_call = branch
        elif op in (4, 5):
            equal = registers[rs] == registers[rt]
            if equal == (op == 4):
                branch = pc + 4 + signed * 4
        elif op == 6:
            value = registers[rs]
            signed_value = value if value < 0x80000000 else value - 0x100000000
            if signed_value <= 0:
                branch = pc + 4 + signed * 4
        elif op == 7:
            if 0 < registers[rs] < 0x80000000:
                branch = pc + 4 + signed * 4
        elif op == 8:
            value = registers[rs] if registers[rs] < 0x80000000 else registers[rs] - 0x100000000
            value += signed
            if not -0x80000000 <= value <= 0x7fffffff:
                raise MipsArithmeticOverflow(pc)
            writes[rt] = value
        elif op == 9:
            writes[rt] = registers[rs] + signed
        elif op == 10:
            value = registers[rs]
            signed_value = value if value < 0x80000000 else value - 0x100000000
            writes[rt] = int(signed_value < signed)
        elif op == 11:
            writes[rt] = int(registers[rs] < (signed & 0xffffffff))
        elif op == 12:
            writes[rt] = registers[rs] & immediate
        elif op == 13:
            writes[rt] = registers[rs] | immediate
        elif op == 14:
            writes[rt] = registers[rs] ^ immediate
        elif op == 15:
            writes[rt] = immediate << 16
        elif op == 0x12:
            if instruction & 0x7ff:
                raise NotImplementedError('Unsupported COP2 transfer encoding')
            if rs == 4 and rd == 30:
                value = registers[rt]
                scan = (~value & 0xffffffff) if value & 0x80000000 else value
                gte_lzc_count = 32 - scan.bit_length()
                gte_lzc_ready_step = step + 3
            elif rs == 0 and rd == 31:
                if gte_lzc_count is None:
                    raise ValueError('GTE LZCR unavailable before LZCS write or after ABI hook')
                if step < gte_lzc_ready_step:
                    raise ValueError('GTE LZCS/LZCR requires two intervening opcodes')
                load = (rt, gte_lzc_count)
            else:
                raise NotImplementedError('Unsupported COP2 register or command')
        elif op == 0x21:
            value = read((registers[rs] + signed) & 0xffffffff, 2)
            load = (rt, ((value & 0x7fff) - (value & 0x8000)) & 0xffffffff)
        elif op in (0x22, 0x26):
            # Little-endian partial word loads. Base uses the ordinary GPR;
            # only the merge operand bypasses a pending load to this same rt.
            address = (registers[rs] + signed) & 0xffffffff
            word = read(address & ~3, 4)
            lane = address & 3
            old = registers[rt]
            if rt != 0 and pending_load and pending_load[0] == rt:
                old = pending_load[1]
                # The earlier delayed value is consumed by this merge, not
                # exposed as an intermediate architectural register write.
                pending_load = None
            if op == 0x22:
                shift = (3 - lane) * 8
                value = (old & ((1 << shift) - 1)) | ((word << shift) & 0xffffffff)
            else:
                bits = (4 - lane) * 8
                value = (old & (0xffffffff ^ ((1 << bits) - 1))) | (word >> (lane * 8))
            load = (rt, value)
        elif op in (0x2a, 0x2e):
            # Selected RAM bytes only. No read/modify/write of untouched
            # neighbors and no forwarding to a normal store source/base.
            address = (registers[rs] + signed) & 0xffffffff
            lane = address & 3
            if op == 0x2a:
                write(address & ~3, registers[rt] >> ((3 - lane) * 8), lane + 1)
            else:
                write(address, registers[rt], 4 - lane)
        elif op == 0x23:
            load = (rt, read((registers[rs] + signed) & 0xffffffff, 4))
        elif op in (0x24, 0x25):
            load = (rt, read((registers[rs] + signed) & 0xffffffff, 1 if op == 0x24 else 2))
        elif op in (0x28, 0x29, 0x2b):
            write((registers[rs] + signed) & 0xffffffff, registers[rt], {0x28: 1, 0x29: 2, 0x2b: 4}[op])
        else:
            raise NotImplementedError(f'Instruction {instruction:08X}')
        if pending_load and pending_load[0] not in writes:
            registers[pending_load[0]] = pending_load[1]
        for register, value in writes.items():
            registers[register] = value & 0xffffffff
        registers[0] = 0
        pc = pending_branch if pending_branch is not None else pc + 4
        pending_branch, pending_load = branch, load
    raise RuntimeError('MIPS leaf execution exceeded step limit')
