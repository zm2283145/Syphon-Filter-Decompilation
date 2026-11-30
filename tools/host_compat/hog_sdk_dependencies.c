/* Host-only ABI closure for unverified SDK dependencies. No SDK algorithms. */
#include "game_draft.h"
#include "hog_sdk_dependencies.h"
#ifndef SF_HOST_TEST
#error This file supplies explicit host dependency hooks, not game implementations
#endif
static SfHogSdkDependencyHook sdk_hook;
static uint32_t sdk_calls,sdk_errors;
#ifdef _MSC_VER
__declspec(noreturn) void __fastfail(unsigned int code);
#pragma intrinsic(__fastfail)
#endif
void sf_test_hog_sdk_set_hook(SfHogSdkDependencyHook hook)
{sdk_hook=hook;sdk_calls=sdk_errors=0;}
uint32_t sf_test_hog_sdk_calls(void){return sdk_calls;}
uint32_t sf_test_hog_sdk_errors(void){return sdk_errors;}
static uint32 invoke(uint32 kind,uint32 a,uint32 b,uint32 c,uint32 d)
{
    ++sdk_calls;
    if(sdk_hook==NULL){
        ++sdk_errors;
#ifdef _MSC_VER
        __fastfail(7u);
#else
        __builtin_trap();
#endif
    }
    return sdk_hook(kind,a,b,c,d);
}
uint32 sf_EGSMemMalloc(sint32 bytes)
{return invoke(1,(uint32)bytes,0,0,0);}
void sf_EGSMemFree(sint32 address_word)
{(void)invoke(2,(uint32)address_word,0,0,0);}
sint32 sf_EGSFileOpen(sint32 name,uint32 output)
{return(sint32)invoke(6,(uint32)name,output,0,0);}
sint32 sf_EGSFileRead(sint32 file,sint32 buffer_word,uint32 bytes,uint32 output)
{return(sint32)invoke(4,(uint32)file,(uint32)buffer_word,bytes,output);}
sint32 sf_EGSFileClose(sint32 file_pointer)
{return(sint32)invoke(5,(uint32)file_pointer,0,0,0);}
void sf_EGSDebugAssert(sint8 first,uint32 zero,uint32 filename,sint32 line)
{(void)invoke(7,(uint32)(sint32)first,zero,filename,(uint32)line);}
