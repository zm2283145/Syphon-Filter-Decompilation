#ifndef SF_HOST_TEST_STDLIB_H
#define SF_HOST_TEST_STDLIB_H
/* Minimal authored abort declaration for the CRT-free host test headers.
 * The selected test profile must provide a non-returning implementation. */
#if defined(_MSC_VER)
__declspec(noreturn) void abort(void);
#elif defined(__GNUC__)
__attribute__((noreturn)) void abort(void);
#else
_Noreturn void abort(void);
#endif
#endif
