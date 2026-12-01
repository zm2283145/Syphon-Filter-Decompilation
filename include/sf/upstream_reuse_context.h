#ifndef SF_UPSTREAM_NAMED_REUSE_CONTEXT_H
#define SF_UPSTREAM_NAMED_REUSE_CONTEXT_H
typedef unsigned char uint8;
typedef signed char sint8;
typedef unsigned short uint16;
typedef signed short sint16;
typedef unsigned int uint32;
typedef signed int sint32;
#define __int16 short
#define _BYTE uint8
#define _WORD uint16
#define _DWORD uint32
#define BOOL sint32
#ifndef SF_API
#if defined(_WIN32)&&defined(SF_HOST_TEST)
#define SF_API __declspec(dllexport)
#else
#define SF_API
#endif
#endif
#ifdef FUNCTION_MARKER
#undef FUNCTION_MARKER
#endif
#ifdef SF_PS1_MATCHING
#define FUNCTION_MARKER(address,module) typedef unsigned char SfUpstreamMarkerNoCode
#else
#define FUNCTION_MARKER(address,module) ((void)0)
#endif
#include "sf/upstream_reuse_addresses.h"
#ifdef SF_DRAFT_PTR
#undef SF_DRAFT_PTR
#endif
#ifdef SF_PS1_MATCHING
#define SF_DRAFT_PTR(type,address) ((type *)(uint32)(address))
#else
void *sf_draft_guest_ptr(uint32 address);
uint32 sf_draft_guest_address(const void *pointer);
void _break(uint32 code, uint32 subcode);
#define SF_DRAFT_PTR(type,address) ((type *)sf_draft_guest_ptr((uint32)(address)))
#endif
#include "sf/upstream_reuse_ram.h"
#endif
