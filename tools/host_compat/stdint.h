#ifndef SF_HOST_TEST_STDINT_H
#define SF_HOST_TEST_STDINT_H
/* Test-only types. Target builds use their toolchain's standard headers. */
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef signed short int16_t;
typedef signed char int8_t;
typedef unsigned int uint32_t;
typedef int int32_t;
#ifdef _MSC_VER
typedef unsigned __int64 uintptr_t;
#else
typedef __UINTPTR_TYPE__ uintptr_t;
#endif
#endif
