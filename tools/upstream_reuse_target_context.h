#ifndef SF_UPSTREAM_REUSE_TARGET_CONTEXT_H
#define SF_UPSTREAM_REUSE_TARGET_CONTEXT_H
/* Authored target32 compatibility only. No game algorithms or data values. */
typedef unsigned char uint8;
typedef signed char sint8;
typedef unsigned short uint16;
typedef signed short sint16;
typedef unsigned int uint32;
typedef signed int sint32;
typedef unsigned long long uint64;
typedef signed long long sint64;
typedef unsigned char bool;
#define true 1
#define false 0
#define NULL ((void *)0)
#define __int8 char
#define __int16 short
#define __int32 int
#define __int64 long long
#define __cdecl
#define __fastcall
#define __stdcall
#define __declspec(x)
#define FUNCTION_MARKER(address,module) typedef unsigned char SfUpstreamMarkerNoCode
#define SF_DRAFT_PTR(type,address) ((type *)(uint32)(address))
#define sf_draft_guest_ptr(address) ((void *)(uint32)(address))
#define sf_draft_guest_address(pointer) ((uint32)(pointer))
#define r_u8(a) (*(uint8 *)(uint32)(a))
#define r_s8(a) (*(sint8 *)(uint32)(a))
#define r_u16(a) (*(uint16 *)(uint32)(a))
#define r_s16(a) (*(sint16 *)(uint32)(a))
#define r_u32(a) (*(uint32 *)(uint32)(a))
#define r_s32(a) (*(sint32 *)(uint32)(a))
#define w_u8(a,v) (*(uint8 *)(uint32)(a)=(uint8)(v))
#define w_u16(a,v) (*(uint16 *)(uint32)(a)=(uint16)(v))
#define w_u32(a,v) (*(uint32 *)(uint32)(a)=(uint32)(v))
#define BOOL sint32
#define _BYTE uint8
#define _WORD uint16
#define _DWORD uint32
#define _QWORD uint64
#define _BOOL1 uint8
#define _BOOL2 uint16
#define _BOOL4 uint32
#define BYTEn(v,n) (((uint8 *)&(v))[n])
#define WORDn(v,n) (((uint16 *)&(v))[n])
#define DWORDn(v,n) (((uint32 *)&(v))[n])
#define LOBYTE(v) BYTEn(v,0)
#define HIBYTE(v) BYTEn(v,sizeof(v)-1)
#define LOWORD(v) WORDn(v,0)
#define HIWORD(v) WORDn(v,sizeof(v)/2-1)
#define LODWORD(v) DWORDn(v,0)
#define HIDWORD(v) DWORDn(v,1)
#define BYTE1(v) BYTEn(v,1)
#define BYTE2(v) BYTEn(v,2)
#define BYTE3(v) BYTEn(v,3)
#define WORD1(v) WORDn(v,1)
#define WORD2(v) WORDn(v,2)
#define SLOBYTE(v) (*((sint8 *)&(v)))
#define SLOWORD(v) (*((sint16 *)&(v)))
#define SLODWORD(v) (*((sint32 *)&(v)))
#define __PAIR64__(h,l) (((uint64)(uint32)(h)<<32)|(uint32)(l))
#define __PAIR32__(h,l) (((uint32)(uint16)(h)<<16)|(uint16)(l))
#endif
