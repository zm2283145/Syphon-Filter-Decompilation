/* Normal host fail-fast boundary; traps use numeric_catcher.c. */
#include "sf/recovered.h"
#ifdef _MSC_VER
__declspec(noreturn) void __fastfail(unsigned int code);
#pragma intrinsic(__fastfail)
#endif
void sf_numeric_arithmetic_overflow(void)
{
#ifdef _MSC_VER
 __fastfail(7u);
#else
 __builtin_trap();
#endif
}
void sf_numeric_view_unavailable(void)
{
#ifdef _MSC_VER
 __fastfail(7u);
#else
 __builtin_trap();
#endif
}
