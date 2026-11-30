/* Host dependency boundary only. No matrix arithmetic or output fabrication. */
#include "game_draft.h"
#include "sf/recovered.h"
#include "frame_matrix_dependencies.h"
#ifndef SF_HOST_TEST
#error This boundary is host-test support, not a production game implementation
#endif
static SfFrameMatrixDependencyHook matrix_hook;
static uint32_t matrix_calls,matrix_errors;
#ifdef _MSC_VER
__declspec(noreturn) void __fastfail(unsigned int code);
#pragma intrinsic(__fastfail)
#endif
void sf_test_frame_matrix_set_hook(SfFrameMatrixDependencyHook hook)
{matrix_hook=hook;matrix_calls=matrix_errors=0;}
uint32_t sf_test_frame_matrix_calls(void){return matrix_calls;}
uint32_t sf_test_frame_matrix_errors(void){return matrix_errors;}
#ifndef SF_FRAME_GET_MATRIX_CONTRACT_TEST
static uint32_t invoke(uint32_t kind,uintptr_t a,uintptr_t b,uintptr_t c)
{
    ++matrix_calls;
    if(matrix_hook==NULL){
        ++matrix_errors;
#ifdef _MSC_VER
        __fastfail(7u);
#else
        __builtin_trap();
#endif
    }
    return matrix_hook(kind,a,b,c);
}
#ifndef SF_SDK_GET_POSITION_CONTRACT_TEST
int32_t EGSMath_MatrixInvert(const SfFrame *input,SfMatrix32 *output)
{return(int32_t)invoke(1,(uintptr_t)input,(uintptr_t)output,0);}
#endif
int32_t CompMatrixLV(SfMatrix32 *left,const SfFrame *right,SfMatrix32 *output)
{return(int32_t)invoke(2,(uintptr_t)left,(uintptr_t)right,(uintptr_t)output);}
#endif
int32_t sf_CompMatrixLV(uint32_t left,uint32_t right,uint32_t output)
{return CompMatrixLV(SF_DRAFT_PTR(SfMatrix32,left),SF_DRAFT_PTR(SfFrame,right),SF_DRAFT_PTR(SfMatrix32,output));}
