#include "sf/recovered.h"
#include "game_draft.h"
#include <stdlib.h>

SfGsCameraDisplayHead gSniperCam;
uint32_t gSniperMode;

typedef uint32_t (*SfControlHook)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
static SfControlHook control_hook;

SF_TEST_EXPORT void sf_test_control_set_hook(SfControlHook hook)
{
    control_hook = hook;
}

SF_TEST_EXPORT uintptr_t sf_test_control_state_address(uint32_t field)
{
    if (field == 0u)
        return (uintptr_t)&gSniperCam;
    if (field == 1u)
        return (uintptr_t)&gSniperMode;
    if (field == 2u)
        return (uintptr_t)&gCamera;
    abort();
}

static uint32_t request(uint32_t kind, uint32_t a0, uint32_t a1,
                        uint32_t a2, uint32_t a3)
{
    if (control_hook == NULL)
        abort();
    return control_hook(kind, a0, a1, a2, a3);
}

int32_t sub_800243FC(int16_t first, int32_t second, int32_t third, uint8_t foot)
{
    return (int32_t)request(0u, (uint32_t)first, (uint32_t)second, (uint32_t)third, foot);
}

int32_t sub_800229F0(int32_t actor, int32_t point, uint32_t output)
{
    return (int32_t)request(6u, (uint32_t)actor, (uint32_t)point, output, 0u);
}

int32_t sub_8006BE10(int32_t kind, int32_t channel)
{
    return (int32_t)request(1u, (uint32_t)kind, (uint32_t)channel, 0u, 0u);
}

int32_t sub_8002FA48(int8_t enabled)
{
    return (int32_t)request(2u, (uint32_t)enabled, 0u, 0u, 0u);
}

uint32_t sf_iInterfaceRadarRemove(void)
{
    return request(3u, 0u, 0u, 0u, 0u);
}

int32_t sf_iInterfaceRadarAdd(void)
{
    return (int32_t)request(4u, 0u, 0u, 0u, 0u);
}

/* Original provider contracts only; production keeps the retained engine. */
int32_t EGSDisplayAddAnim(uint32_t display, uint32_t animation)
{
    return (int32_t)request(5u, display, animation, 0u, 0u);
}

int32_t sf_EGSDisplayAddAnim(int32_t display, int32_t animation)
{
    return EGSDisplayAddAnim((uint32_t)display, (uint32_t)animation);
}
