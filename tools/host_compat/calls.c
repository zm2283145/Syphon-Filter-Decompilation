/* Host-only state and explicit dependency stubs; never in the PS1/port build.
 * CameraActivate is stubbed only in the separate caller-contract test library. */
#include "game_draft.h"
#include "sf/recovered.h"

/* Host storage for a named PS1 global. Guest memory is initialized separately. */
SfCamera *gCamera;
SfAddress gCameraList[2];
SfGameCameraControl sf_game_camera_control;
SfJoystickControl sf_joystick_control;
SfJoystickBinding (*mJoyBtnInfo)[16];

static uint32 default_mode_replace;
static uint32 default_mode_camera;
static sint32 default_mode_value;
static uint32 default_mode_calls;
static uint32 default_mode_arguments[3];

uint32 sf_test_get_camera(void) { return (uint32)(uintptr_t)gCamera; }
uintptr_t sf_test_camera_control_address(void) { return (uintptr_t)&sf_game_camera_control; }
uintptr_t sf_test_camera_list_address(void) { return (uintptr_t)gCameraList; }
uintptr_t sf_test_joystick_control_address(void) { return (uintptr_t)&sf_joystick_control; }
void sf_test_set_joystick_table(uint32 address) { mJoyBtnInfo = (SfJoystickBinding (*)[16])(uintptr_t)address; }
uint32 sf_test_joystick_record_stride(void) { return (uint32)sizeof(SfJoystickBinding); }
uint32 sf_test_joystick_state_offset(void) { return (uint32)offsetof(SfJoystickBinding, state_word); }

void sf_test_configure_default_mode(uint32 replace, uint32 camera, sint32 mode)
{
    default_mode_replace = replace;
    default_mode_camera = camera;
    default_mode_value = mode;
    default_mode_calls = 0;
    default_mode_arguments[0] = 0;
    default_mode_arguments[1] = 0;
    default_mode_arguments[2] = 0;
}

uint32 sf_test_default_mode_calls(void) { return default_mode_calls; }
uint32 sf_test_default_mode_argument(uint32 index)
{
    return index < 3u ? default_mode_arguments[index] : 0u;
}

#ifdef SF_DEFAULT_MODE_CONTRACT_TEST
static void record_default_mode(uint8 enabled, uint32 object, sint8 option)
{
    ++default_mode_calls;
    default_mode_arguments[0] = enabled;
    default_mode_arguments[1] = object;
    default_mode_arguments[2] = (uint8)option;
}

int32_t GameCameraSetModeDefault(uint8_t enabled, SfAddress object, int8_t option)
{
    record_default_mode(enabled, object, option);
    if (default_mode_replace != 0u) {
        gCamera = (SfCamera *)(uintptr_t)default_mode_camera;
        sf_game_camera_control.mode_58 = default_mode_value;
    }
    return 0x13579bdf;
}

sint32 sf_GameCameraSetModeDefault(uint8 enabled, sint32 object, sint8 option)
{
    record_default_mode(enabled, (uint32)object, option);
    if (default_mode_replace != 0u) {
        *SF_DRAFT_PTR(uint32, SF_ADDR_gCamera) = default_mode_camera;
        *SF_DRAFT_PTR(sint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x58u) = default_mode_value;
    }
    return 0x13579bdf;
}
#endif

/* Minimal host-only pointer tokens for the existing guest-address API. These
 * resolve live C locals used as callee outputs, without truncating host pointers.
 * This is test support, not a replacement for the port's memory-bus runtime. */
static const void *local_pointers[64];
static uint32 local_pointer_count;

uint32 sf_draft_guest_address(const void *pointer)
{
    uint32 index;
    uintptr_t address=(uintptr_t)pointer,base;
    if(address<=0xffffffffu)return (uint32)address;
    for(index=0;index<local_pointer_count;++index){
        base=(uintptr_t)local_pointers[index];
        if(address>=base && address-base<0x10000u)
            return 0xf0000000u+index*0x10000u+(uint32)(address-base);
    }
    if(local_pointer_count>=64u)return 0u;
    local_pointers[local_pointer_count]=pointer;
    return 0xf0000000u+local_pointer_count++*0x10000u;
}

void *sf_draft_guest_ptr(uint32 address)
{
    if(address>=0xf0000000u && address<0xf0400000u){
        uint32 offset=address-0xf0000000u,index=offset/0x10000u;
        if(index>=local_pointer_count)return NULL;
        return (uint8 *)local_pointers[index]+offset%0x10000u;
    }
    return (void *)(uintptr_t)address;
}

/* Unknown internal callees: their original names/implementations are not
 * asserted by these shared, explicit response and side-effect test helpers. */
static uint32 mode_mutation_flags, mode_camera, mode_apply_result, mode_finish_result;
static sint32 mode_after_call;
static uint32 mode_event_count;
static uint32 mode_events[4][6];

void sf_test_configure_mode_dependencies(uint32 mutation_flags, uint32 camera, sint32 mode, uint32 apply_result, uint32 finish_result)
{
    mode_mutation_flags = mutation_flags;
    mode_camera = camera;
    mode_after_call = mode;
    mode_apply_result = apply_result;
    mode_finish_result = finish_result;
    mode_event_count = 0;
}

uint32 sf_test_mode_event_count(void) { return mode_event_count; }
uint32 sf_test_mode_event_field(uint32 index, uint32 field)
{
    return index < mode_event_count && index < 4u && field < 6u ? mode_events[index][field] : 0u;
}

static void record_mode_dependency(uint32 event, uint32 first, uint8 enabled, uint8 option, uint32 guest)
{
    if (mode_event_count < 4u) {
        uint32 *entry = mode_events[mode_event_count];
        entry[0] = event;
        entry[1] = first;
        entry[2] = enabled;
        entry[3] = option;
        entry[4] = guest ? *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR) : sf_game_camera_control.activation_object;
        entry[5] = guest ? *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x64u) : sf_game_camera_control.requested_modes_64;
    }
    ++mode_event_count;
    if ((mode_mutation_flags & event) != 0u) {
        if (guest != 0u) {
            *SF_DRAFT_PTR(uint32, SF_ADDR_gCamera) = mode_camera;
            *SF_DRAFT_PTR(sint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x58u) = mode_after_call;
        } else {
            gCamera = (SfCamera *)(uintptr_t)mode_camera;
            sf_game_camera_control.mode_58 = mode_after_call;
        }
    }
}

int32_t GameCameraApplyMode(uint32_t context, uint8_t enabled, uint8_t option)
{
    record_mode_dependency(1, context, enabled, option, 0);
    return (int32_t)mode_apply_result;
}

sint32 sf_GameCameraApplyMode(sint32 context, sint32 enabled, sint8 option)
{
    record_mode_dependency(1, (uint32)context, (uint8)enabled, (uint8)option, 1);
    return (sint32)mode_apply_result;
}

#ifdef SF_FINISH_MODE_CONTRACT_TEST
int32_t GameCameraRequestJoystickMode(int32_t mode, uint8_t enabled)
{
    record_mode_dependency(2, (uint32)mode, enabled, 0, 0);
    return (int32_t)mode_finish_result;
}

sint32 sf_GameCameraRequestJoystickMode(sint32 mode, sint8 enabled)
{
    record_mode_dependency(2, (uint32)mode, (uint8)enabled, 0, 1);
    return (sint32)mode_finish_result;
}
#endif

void sf_test_set_camera(uint32 camera)
{
    gCamera = (SfCamera *)(uintptr_t)camera;
}

static uint32 activation_result;
static uint32 replace_display;
static uint32 replacement_display;
static uint32 activation_calls;
static uint32 activation_camera;
static uint32 activation_mode;

void sf_test_configure_activation(uint32 result, uint32 replace, uint32 display)
{
    activation_result = result;
    replace_display = replace;
    replacement_display = display;
    activation_calls = 0;
    activation_camera = 0;
    activation_mode = 0;
}

uint32 sf_test_activation_calls(void) { return activation_calls; }
uint32 sf_test_activation_camera(void) { return activation_camera; }
uint32 sf_test_activation_mode(void) { return activation_mode; }

#ifdef SF_CALLER_CONTRACT_TEST
int32_t CameraActivate(SfCamera *camera, uint8_t enabled)
{
    ++activation_calls;
    activation_camera = (uint32)(uintptr_t)camera;
    activation_mode = enabled;
    if (replace_display != 0u && camera != NULL)
        camera->display = replacement_display;
    return (int32_t)activation_result;
}

sint32 sf_CameraActivate(sint32 camera, uint8 enabled)
{
    return CameraActivate((SfCamera *)(uintptr_t)(uint32)camera, enabled);
}
#endif
