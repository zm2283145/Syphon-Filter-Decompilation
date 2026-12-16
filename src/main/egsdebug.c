/* SF1 unit: egs_setters_b part 2 of 12 */
int32_t EGSDebugInit(int32_t flag)
{
    gEGSDebugFlag = (uint8_t)flag;
    return 0;
}


/* SF1 unit: claude_main_r6_forced part 2 of 4 */
/* 0x800DDB94: EGSDebugPrinter (prototype MAP name; UnfilteredSyphon egsdebug.c). printf's its format only on a dev kit (stack pointer in the high half, tested with bgez $29) when gEGSDebugFlag is 1; returns 0. FORCED (register_hint, asm_barrier): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t EGSDebugPrinter(char *fmt, ...)
{
    extern int printf(const char *fmt, ...);
    /* FORCED: sp is read through a $29 register variable (the dev-kit test: retail branches on bgez $29) and an
       empty asm statement before the test keeps the bgez after the ra save with a nop delay slot as in retail.
       Without the barrier gcc hoists the branch above the save (68 bytes, 5/18 words). */
    register int32_t sp __asm__("$29");

    __asm__("");
    if (sp < 0 && gEGSDebugFlag == 1) {
        printf(fmt);
    }
    return 0;
}
#endif


/* SF1 unit: demo_map_matches part 232 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x800DDBDC: install the callback used by EGSDebugAssert. */
void EGSDebugSetAssertCallback(void (*callback)(void))
{
    extern void (*sfAssertCallback)(void) __asm__("D_801165D4");

    sfAssertCallback = callback;
}
#endif


/* SF1 unit: counterpart_matches part 6 of 128 */
/* 0x800DDBE8 */
void DoAssertPrint(const char *message, const char *file, int32_t line)
{
    extern const char SfText_8001397C[];
    extern const char SfText_801165D8[];
#ifdef SF_PS1_MATCHING
    extern int printf(const char *format, ...);
#define SF_ASSERT_PRINT2(format, a) printf(format, a)
#define SF_ASSERT_PRINT3(format, a, b) printf(format, a, b)
#else
#define SF_ASSERT_PRINT2(format, a) ((void)(format), (void)(a))
#define SF_ASSERT_PRINT3(format, a, b) ((void)(format), (void)(a), (void)(b))
#endif

    SF_ASSERT_PRINT3(SfText_8001397C, file, line);
    if (message != 0) {
        SF_ASSERT_PRINT2(SfText_801165D8, message);
    }
#undef SF_ASSERT_PRINT2
#undef SF_ASSERT_PRINT3
}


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
