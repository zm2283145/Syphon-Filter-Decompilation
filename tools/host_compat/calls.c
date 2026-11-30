/* Host-only state and explicit dependency stubs; never in the PS1/port build.
 * CameraActivate is stubbed only in the separate caller-contract test library. */
#include "game_draft.h"
#include "sf/recovered.h"

/* Host storage for a named PS1 global. Guest memory is initialized separately. */
SfCamera *gCamera;
SfAddress gCameraList[2];
SfGameCameraControl sf_game_camera_control;

static uint32 default_mode_replace;
static uint32 default_mode_camera;
static sint32 default_mode_value;
static uint32 default_mode_calls;
static uint32 default_mode_arguments[3];

uint32 sf_test_get_camera(void) { return (uint32)(uintptr_t)gCamera; }
uintptr_t sf_test_camera_control_address(void) { return (uintptr_t)&sf_game_camera_control; }
uintptr_t sf_test_camera_list_address(void) { return (uintptr_t)gCameraList; }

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
