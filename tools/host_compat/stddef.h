#ifndef SF_HOST_TEST_STDDEF_H
#define SF_HOST_TEST_STDDEF_H
/* Minimal authored definitions for CRT-free MSVC host verification only. */
#ifdef _MSC_VER
typedef unsigned __int64 size_t;
#else
typedef __SIZE_TYPE__ size_t;
#endif
#define NULL ((void *)0)
#define offsetof(type, member) ((size_t)&(((type *)0)->member))
#endif
