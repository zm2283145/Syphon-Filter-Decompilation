/* Explicit host-only dependency stub, never part of the PS1/production build.
 * It verifies caller behavior without claiming to reconstruct CameraActivate. */
#include "game_draft.h"
#include "sf/recovered.h"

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
