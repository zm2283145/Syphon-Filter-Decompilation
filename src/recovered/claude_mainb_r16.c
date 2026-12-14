/* Claude SF1 matcher B round 16 (2026-12-13): MAIN matches written from the US retail SCUS_942.40.
   Rows here are clean C; a row with original_inline_asm keeps the original's inline asm statements (see the row). */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations */
#endif

/* 0x800DDC34: EGSDebugAssert (prototype SIPHON.MAP 0x800D7854, 144 B there). When halt is set: print the file/line report (and the message when given) and "Program Halted!", then call the installed handler D_801165D4 or execute break 0x80; afterwards print the report again when gEGSDebugFlag == 1. Each report is skipped by an original inline asm 'bgez $sp' test (the stack pointer is negative only on the debug unit), written as asm statements with a local label; the break is an inline .word. Retail parameter types are honest (uint8_t halt, const char *message): the shared prototype in sf/main_b.h was corrected to match (all callers pass constants). Owner ruling 2026-12-13: C with original inline asm (debug_assert_asm); see _wip/claude-match-ovl/ASM-EVIDENCE.md. PS1-only (MIPS asm). */
#ifdef SF_PS1_MATCHING
void EGSDebugAssert(uint8_t halt, const char *msg, const char *file, int32_t line)
{
    extern char SfText_8001397C[];
    extern char SfText_801165D8[];
    extern uint8_t gEGSDebugFlag;
    extern void (*sfAssertCallback)(void) __asm__("D_801165D4");
    extern int printf(const char *, ...);

    if (halt) {
        __asm__ ("bgez $29, 1f");
        printf(SfText_8001397C, file, line);
        if (msg != 0) {
            printf(SfText_801165D8, msg);
        }
        printf("Program Halted!\n");
        __asm__ ("1:");
        if (sfAssertCallback != 0) {
            sfAssertCallback();
        } else {
            __asm__(".word 0x0000200D");
        }
    }
    __asm__ ("bgez $29, 1f");
    if (gEGSDebugFlag == 1) {
        printf(SfText_8001397C, file, line);
        if (msg != 0) {
            printf(SfText_801165D8, msg);
        }
    }
    __asm__ ("1:");
}
#endif
