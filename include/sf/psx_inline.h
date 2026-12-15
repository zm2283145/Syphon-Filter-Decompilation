#ifndef SF_PSX_INLINE_H
#define SF_PSX_INLINE_H
/*
 * Shared instruction-emitting inline assembly for code the original compiled
 * around a few instructions C cannot express (user decision 2026-12-03 10:44).
 * Every function that uses these macros is listed in
 * agents/_claims/INLINE-ASM-FUNCTIONS.txt.
 *
 * Scratchpad stack switch: the engine saves sp at 0x1F800000 and runs a call
 * on a stack at the top of the 1 KB scratchpad (0x1F8003E0), then restores sp.
 *   SF_SPAD_STACK_ENTER()       lui at,0x1f80; sw sp,0(at); lui sp,0x1f80; ori sp,sp,0x3e0
 *   SF_SPAD_STACK_LEAVE()       lui sp,0x1f80; lw sp,0(sp)
 *   SF_SPAD_STACK_LEAVE_WAIT()  as LEAVE, plus the load-delay nop when sp is used next
 * Host builds compile them away.
 */
#if defined(SF_PS1_MATCHING) || defined(__mips__)
#define SF_SPAD_STACK_ENTER() __asm__ volatile(".set noat\n\tlui $1, 0x1f80\n\tsw $29, 0($1)\n\t.set at\n\tlui $29, 0x1f80\n\tori $29, $29, 0x3e0")
#define SF_SPAD_STACK_LEAVE() __asm__ volatile("lui $29, 0x1f80\n\tlw $29, 0($29)")
#define SF_SPAD_STACK_LEAVE_WAIT() __asm__ volatile("lui $29, 0x1f80\n\tlw $29, 0($29)\n\tnop")
/* Load-delay nop at a join after several SF_SPAD_STACK_LEAVE() arms (same name as SF2/SF3). */
#define SF_LOAD_DELAY() __asm__ volatile("nop")
#else
#define SF_SPAD_STACK_ENTER() ((void)0)
#define SF_SPAD_STACK_LEAVE() ((void)0)
#define SF_SPAD_STACK_LEAVE_WAIT() ((void)0)
#define SF_LOAD_DELAY() ((void)0)
#endif
/*
 * Scratchpad call: the whole switch-call-restore sequence is one asm block in the
 * original (the argument copy sits before the jal, the delay slot is an unfilled nop,
 * and a routine whose only call is inside it gets a leaf frame that still saves ra).
 *   SF_SPAD_CALL1(func, arg)   ENTER; move a0,arg; jal func; LEAVE
 *   SF_SPAD_CALL0(func)        ENTER; jal func; LEAVE
 *   SF_SPAD_CALL0_WAIT(func)   as CALL0 plus the load-delay nop when sp is used next
 */
#define SF_SPAD_CALL_CLOBBERS "$2", "$3", "$4", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25", "$31", "memory"
#if defined(SF_PS1_MATCHING) || defined(__mips__)
#define SF_SPAD_CALL1(func, arg) __asm__ volatile(".set noat\n\tlui $1, 0x1f80\n\tsw $29, 0($1)\n\t.set at\n\tlui $29, 0x1f80\n\tori $29, $29, 0x3e0\n\tmove $4, %0\n\tjal " #func "\n\tlui $29, 0x1f80\n\tlw $29, 0($29)" : : "r"(arg) : SF_SPAD_CALL_CLOBBERS)
#define SF_SPAD_CALL0(func) __asm__ volatile(".set noat\n\tlui $1, 0x1f80\n\tsw $29, 0($1)\n\t.set at\n\tlui $29, 0x1f80\n\tori $29, $29, 0x3e0\n\tjal " #func "\n\tlui $29, 0x1f80\n\tlw $29, 0($29)" : : : SF_SPAD_CALL_CLOBBERS)
#define SF_SPAD_CALL0_WAIT(func) __asm__ volatile(".set noat\n\tlui $1, 0x1f80\n\tsw $29, 0($1)\n\t.set at\n\tlui $29, 0x1f80\n\tori $29, $29, 0x3e0\n\tjal " #func "\n\tlui $29, 0x1f80\n\tlw $29, 0($29)\n\tnop" : : : SF_SPAD_CALL_CLOBBERS)
#else
/* Host: call through an unprototyped pointer type (compatible with every callee here); the
 * original passes a0 even to callees that take no argument (nullsub_10). */
#define SF_SPAD_CALL1(func, arg) (((void (*)())(func))((void *)(arg)))
#define SF_SPAD_CALL0(func) ((void)func())
#define SF_SPAD_CALL0_WAIT(func) ((void)func())
#endif
/*
 * GTE leading-zero count: Sony's gte_ldlzc (mtc2 to LZCS), the two GTE wait nops,
 * then LZCR read back into a register (the original reads it with mfc2, not swc2).
 *   SF_GTE_LZC(out, in)   mtc2 in,$30; nop; nop; mfc2 out,$31
 * out keeps its prior value as an input so a zero initialisation survives, as in
 * the original. Host builds count the leading zeros (or sign bits) in C.
 */
#if defined(SF_PS1_MATCHING) || defined(__mips__)
#define SF_GTE_LZC(out, in) __asm__ volatile("mtc2 %1, $30\n\tnop\n\tnop\n\tmfc2 %0, $31" : "=r"(out) : "r"(in), "0"(out))
#else
#define SF_GTE_LZC(out, in) ((out) = sf_host_lzc((int32_t)(in)))
static __inline int32_t sf_host_lzc(int32_t v)
{
    uint32_t u = (uint32_t)(v < 0 ? ~v : v);
    int32_t n = 0;
    while (n < 32 && !(u & 0x80000000u)) {
        u <<= 1;
        n++;
    }
    return n;
}
#endif
/*
 * Debug-assert stack test and break (owner ruling 2026-12-13, original_inline_asm "debug_assert_asm"):
 * EGSDebugAssert tests the sign of the stack pointer with bgez $29 and halts with break 0x80 when no
 * assert callback is set. Retail leaves the delay slot of each sp test an unfilled nop, which gcc fills
 * from C, so the test was asm in the original; a break has no C form.
 *   SF_SP_TEST_BGEZ(label)   bgez $29,label ; nop (the assembler fills the delay slot)
 *   SF_SP_TEST_BLTZ(label)   bltz $29,label ; nop
 *   SF_BREAK(code)           break code, written as its .word (maspsx rejects the two-field spelling)
 * PS1-only; host builds never compile the routines that use them.
 */
#if defined(SF_PS1_MATCHING) || defined(__mips__)
#define SF_SP_TEST_BGEZ(label) __asm__ volatile("bgez $29, %0" : : "i"(&&label))
#define SF_SP_TEST_BLTZ(label) __asm__ volatile("bltz $29, %0" : : "i"(&&label))
#define SF_BREAK(code) __asm__ volatile(".word %0" : : "i"(((code) << 6) | 0x0D))
#endif
/*
 * Variable arithmetic shift with PS1 semantics (owner-approved for the terrain sorter only, srav_asm):
 *   SF_SRAV(out, value, amount)   srav out,value,amount
 * The hardware uses only the low five bits of amount, so -1 shifts by 31; in C a negative or
 * oversized shift count is undefined. PS1-only; a host build would need value >> (amount & 31).
 */
#if defined(SF_PS1_MATCHING) || defined(__mips__)
#define SF_SRAV(out, value, amount) __asm__("srav %0, %1, %2" : "=r"(out) : "r"(value), "r"(amount))
#endif
#endif