/* Host-only fail-fast boundary; trap comparisons use scalar_trap_calls.c.
 * Production guest code retains the port's real abort implementation. */
#include <stdlib.h>
#ifdef _MSC_VER
__declspec(noreturn) void __fastfail(unsigned int code);
#pragma intrinsic(__fastfail)
#endif
void sf_scalar_test_abort(void)
{
#ifdef _MSC_VER
    __fastfail(7u);
#else
    __builtin_trap();
#endif
}
