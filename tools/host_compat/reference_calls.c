#include "sf/recovered.h"
#include "game_draft.h"
#include <stdlib.h>

/* The harness owns native windows, not the application's memory-region table. */
uint32 sf_character_event_read(uint32 address, uint32 width)
{
    uint32 value = 0u;
    uint32 index;
    const uint8 *bytes = SF_DRAFT_PTR(uint8, address);
    if (width != 1u && width != 2u && width != 4u)
        abort();
    for (index = 0u; index < width; ++index)
        value |= (uint32)bytes[index] << (8u * index);
    return value;
}

void sf_character_event_write(uint32 address, uint32 value, uint32 width)
{
    uint32 index;
    uint32 target = address < 0x200000u ? address | 0x80000000u : address;
    uint8 *bytes = SF_DRAFT_PTR(uint8, target);
    if (width != 1u && width != 2u && width != 4u)
        abort();
    for (index = 0u; index < width; ++index)
        bytes[index] = (uint8)(value >> (8u * index));
}

typedef void (*SfClockHook)(uint32_t);
static SfClockHook clock_hook;
SF_TEST_EXPORT void sf_test_clock_set_hook(SfClockHook hook){clock_hook=hook;}
typedef int32_t (*SfTanUnaryHook)(int32_t);
typedef int32_t (*SfTanDivideHook)(int32_t,uint32_t);
static SfTanUnaryHook tan_sine_hook,tan_cosine_hook;
static SfTanDivideHook tan_divide_hook;
SF_TEST_EXPORT void sf_test_tan_set_hooks(SfTanUnaryHook sine,SfTanUnaryHook cosine,SfTanDivideHook divide)
{
    tan_sine_hook=sine;
    tan_cosine_hook=cosine;
    tan_divide_hook=divide;
}
/* Caller-only contracts; production retains the SDK/engine implementations. */
int32_t sf_rsin(int32_t value)
{
    if(tan_sine_hook==NULL)abort();
    return tan_sine_hook(value);
}
int32_t sub_800EA474(int32_t value)
{
    if(tan_cosine_hook==NULL)abort();
    return tan_cosine_hook(value);
}
int32_t sf_EGSMathFIXDiv(int32_t dividend,uint32_t divisor_word)
{
    if(tan_divide_hook==NULL)abort();
    return tan_divide_hook(dividend,divisor_word);
}
typedef int32_t (*SfDeviceInitHook)(void);
typedef int32_t (*SfDeviceControlHook)(uint8_t,int32_t,int32_t);
static SfDeviceInitHook device_init_hook;
static SfDeviceControlHook device_control_hook;
SF_TEST_EXPORT void sf_test_device_set_hooks(SfDeviceInitHook init,SfDeviceControlHook control)
{
    device_init_hook=init;
    device_control_hook=control;
}
/* Test-only SDK boundaries, not implementations of the CD driver. */
int32_t CdInit(void)
{
    if(device_init_hook==NULL)abort();
    return device_init_hook();
}
int32_t sf_CdControl(uint8_t command,int32_t parameter,int32_t result)
{
    if(device_control_hook==NULL)abort();
    return device_control_hook(command,parameter,result);
}
/* Test-only registration boundary; production keeps game_native_startup.c. */
void sf_native_set_vsync(uint32_t callback_word)
{
    if(clock_hook==NULL)abort();
    clock_hook(callback_word);
}

SfDefaultCameraPrefix gCameraArray;
uint32_t gScrimModel;
uint32_t gAmbientLight;
SF_API uintptr_t sf_test_ambient_address(void){return(uintptr_t)&gAmbientLight;}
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

/* Host call boundary for EGSDebugAssert (0x800DDC34). Moved here from src/recovered/main_a_retail_state.c when the
   routine became matched PS1 C (src/recovered/publisher_r11_debug_assert.c, PS1-only: its sp tests and break are asm). */
void EGSDebugAssert(uint8_t a0, const char *a1, const char * a2, int32_t a3)
{
    uint32_t args[4];
    args[0] = (uint32_t)(uintptr_t)a0;
    args[1] = (uint32_t)(uintptr_t)a1;
    args[2] = (uint32_t)(uintptr_t)a2;
    args[3] = (uint32_t)(uintptr_t)a3;
    (void)sf_draft_call(0x800DDC34u, 4u, args);
}
