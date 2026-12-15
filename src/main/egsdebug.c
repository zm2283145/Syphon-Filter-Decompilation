/* SF1 unit: publisher_r11_debug_assert */
/* Publisher round 11 (2026-12-13): EGSDebugAssert, integrated by the publisher from matcher B's exact candidate
   (agents/claude-match-ovl/local/mainB/cand/a11.c; evidence agents/_wip/claude-match-ovl/ASM-EVIDENCE.md section 2 and
   its round 15 update). Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"

/* 0x800DDC34: EGSDebugAssert (SIPHON.MAP prototype 0x800D7854). When halt is set: unless the stack pointer is in the
   positive (debug station) range, prints "Assertion Failed in file %s on line %d:", the message and "Program Halted!";
   then calls the assert callback, or executes break 0x80 when none is set. Otherwise, unless the stack pointer is
   positive, prints the file/line and message while gEGSDebugFlag is 1.
   C with original inline asm (owner ruling 2026-12-13, original_inline_asm "debug_assert_asm"): the two stack-pointer
   tests are asm branches (SF_SP_TEST_BGEZ: retail leaves both delay slots unfilled, which gcc fills from C) and the
   break 0x80 (SF_BREAK) has no C form. FORCED as well (asm_barrier, one empty asm; without it 236 B, 41/60 words), so the
   row is forced C that also carries the original inline asm. PS1-only. */
#ifdef SF_PS1_MATCHING
void EGSDebugAssert(uint8_t halt, const char *msg, const char *file, int32_t line)
{
    extern char SfText_8001397C[];
    extern char SfText_801165D8[];
    extern uint8_t gEGSDebugFlag;
    extern void (*sfAssertCallback)(void) __asm__("D_801165D4");
    extern int printf(const char *, ...);

    if (halt) {
        SF_SP_TEST_BGEZ(halt_report);
        printf(SfText_8001397C, file, line);
        if (msg != 0) {
            printf(SfText_801165D8, msg);
        }
        printf("Program Halted!\n");
    halt_report:
        if (sfAssertCallback != 0) {
            sfAssertCallback();
        } else {
            SF_BREAK(0x80);
        }
    }
    SF_SP_TEST_BGEZ(done);
    if (gEGSDebugFlag == 1) {
        /* FORCED: asm_barrier - without it the delay-slot scheduler moves 'move $5,$17' into the empty delay slot of
           the gEGSDebugFlag bne (matcher B a10: 41/60 there). */
        __asm__("");
        printf(SfText_8001397C, file, line);
        if (msg != 0) {
            printf(SfText_801165D8, msg);
        }
    }
done:
    ;
}
#endif
