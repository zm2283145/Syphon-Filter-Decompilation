#include "sf/recovered.h"
#include "game_draft.h"
#include <stdlib.h>

typedef void (*SfClockHook)(uint32_t);
static SfClockHook clock_hook;
SF_TEST_EXPORT void sf_test_clock_set_hook(SfClockHook hook){clock_hook=hook;}
/* Test-only registration boundary; production keeps game_native_startup.c. */
void sf_native_set_vsync(uint32_t callback_word)
{
    if(clock_hook==NULL)abort();
    clock_hook(callback_word);
}

SfDefaultCameraPrefix gCameraArray;
uint32_t gScrimModel;
SF_API uintptr_t sf_test_reference_camera_address(void){return(uintptr_t)&gCameraArray;}
SF_API uintptr_t sf_test_reference_scrim_address(void){return(uintptr_t)&gScrimModel;}
SF_API uintptr_t sf_test_reference_call(uint32 kind,uint32 implementation,uint32 value)
{
    uint32 result=0x12345678u,target;
    if(implementation==0u){
        if(kind==0u)return(uintptr_t)EGSDisplayGetDefaultCamera();
        if(kind==1u)EGSAnimSetReferenceAnim(value);else EGSDisplayRegisterScrimModel(value);
        return 0;
    }
    if(implementation==1u){
        if(kind==0u)return sf_EGSDisplayGetDefaultCamera();
        if(kind==1u)sf_EGSAnimSetReferenceAnim(value);else sf_EGSDisplayRegisterScrimModel(value);
        return 0;
    }
    target=kind==0u?0x800CB544u:kind==1u?0x800CB554u:0x800CB564u;
    sf_recovered_callbacks(target,kind==0u?0u:1u,&value,&result);
    return result;
}
