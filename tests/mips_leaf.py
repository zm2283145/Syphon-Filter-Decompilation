"""Small independent R3000 interpreter for the reconstructed leaf routines.

This is test support, not a general emulator. Unsupported instructions fail.
It models branch delay slots and one-instruction load delays.
"""
import struct


def execute(code, entry, arguments, memory, memory_base, max_steps=256):
    registers = [0] * 32
    registers[4:4 + len(arguments)] = arguments
    sentinel = 0x7fff0000
    registers[31] = sentinel
    pc, pending_branch, pending_load = entry, None, None

    def read(address, width):
        offset = address - memory_base
        if offset < 0 or offset + width > len(memory):
            raise ValueError(f'MIPS test read outside sandbox: {address:08X}')
        return int.from_bytes(memory[offset:offset + width], 'little')

    def write(address, value, width):
        offset = address - memory_base
        if offset < 0 or offset + width > len(memory):
            raise ValueError(f'MIPS test write outside sandbox: {address:08X}')
        memory[offset:offset + width] = (value & ((1 << (width * 8)) - 1)).to_bytes(width, 'little')

    for step in range(max_steps):
        if pc == sentinel:
            return registers[2], memory
        offset = pc - entry
        if offset < 0 or offset + 4 > len(code) or offset % 4:
            raise ValueError(f'MIPS test PC outside function: {pc:08X}')
        instruction = struct.unpack_from('<I', code, offset)[0]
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
            elif fn == 8:
                branch = registers[rs]
            elif fn == 0x21:
                writes[rd] = registers[rs] + registers[rt]
            elif fn == 0x23:
                writes[rd] = registers[rs] - registers[rt]
            elif fn == 0x25:
                writes[rd] = registers[rs] | registers[rt]
            elif fn == 0x24:
                writes[rd] = registers[rs] & registers[rt]
            else:
                raise NotImplementedError(f'R instruction {instruction:08X}')
        elif op == 1 and rt == 1:
            if registers[rs] & 0x80000000 == 0:
                branch = pc + 4 + signed * 4
        elif op == 2:
            branch = ((pc + 4) & 0xf0000000) | ((instruction & 0x3ffffff) << 2)
        elif op in (4, 5):
            equal = registers[rs] == registers[rt]
            if equal == (op == 4):
                branch = pc + 4 + signed * 4
        elif op == 9:
            writes[rt] = registers[rs] + signed
        elif op == 11:
            writes[rt] = int(registers[rs] < (signed & 0xffffffff))
        elif op == 12:
            writes[rt] = registers[rs] & immediate
        elif op == 13:
            writes[rt] = registers[rs] | immediate
        elif op == 15:
            writes[rt] = immediate << 16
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
