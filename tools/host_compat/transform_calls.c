/* Host-test GTE contracts. No normalization/matrix arithmetic is implemented. */
#include "game_draft.h"
#include "sf/recovered.h"
typedef uint32_t (*SfTransformHook)(uint32_t, uintptr_t, uintptr_t, uintptr_t);
static SfTransformHook transform_hook;
static uint32_t transform_errors;
static uint8_t high_transform_buffer[0x6000];
void sf_test_transform_set_hook(SfTransformHook hook)
{
    transform_hook=hook;
    transform_errors=0;
}
uint32_t sf_test_transform_errors(void) { return transform_errors; }
uintptr_t sf_test_transform_window_buffer(void) { return (uintptr_t)high_transform_buffer; }
static uint32_t invoke(uint32_t kind,uintptr_t a,uintptr_t b,uintptr_t c)
{
    if (transform_hook==NULL) { ++transform_errors; return 0; }
    return transform_hook(kind,a,b,c);
}
uint32_t sf_transform_normalize(SfTransformVector4 *input,SfTransformVector4 *output)
{
    return invoke(1,(uintptr_t)input,(uintptr_t)output,0);
}
uint32_t sf_transform_apply_matrix(const SfTransformMatrix *matrix,const SfOffset4 *point,SfOffset4 *output)
{
    return invoke(2,(uintptr_t)matrix,(uintptr_t)point,(uintptr_t)output);
}
uint32 sf_transform_normalize_guest(uint32 input,uint32 output)
{
    return invoke(0x101u,(uintptr_t)SF_DRAFT_PTR(void,input),(uintptr_t)SF_DRAFT_PTR(void,output),0);
}
uint32 sf_transform_apply_matrix_guest(uint32 matrix,uint32 point,uint32 output)
{
    return invoke(0x102u,(uintptr_t)SF_DRAFT_PTR(void,matrix),(uintptr_t)SF_DRAFT_PTR(void,point),(uintptr_t)SF_DRAFT_PTR(void,output));
}
