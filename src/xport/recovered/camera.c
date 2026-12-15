#include "game_draft.h"
#include "symbol_addresses.h"
#include "recovered_addresses.h"

sint32 sf_GameCameraRequestJoystickMode(sint32 mode, sint8 enabled)
{
    sint32 highest;
    uint32 priorities, priority, mask, table;
    FUNCTION_MARKER(0x8001C838u, "SCUS_942.40");
    priorities = *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x7cu);
    priority = *SF_DRAFT_PTR(uint32, priorities + 4u * (uint32)mode);
    mask = *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x6cu);
    if ((uint8)enabled == 0u) {
        if ((mask & (1u << (priority & 31u))) == 0u)
            return 0;
        mask &= ~(1u << (priority & 31u));
    } else
        mask |= 1u << (priority & 31u);
    *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x6cu) = mask;
#ifdef SF_PROTOTYPE_19981111
    highest = 20;
#else
    highest = 12;
#endif
    for (; highest >= 0; --highest) {
        if ((mask & (1u << highest)) != 0u) {
            table = *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x80u);
            sf_GameSysJoystickSetMode(*SF_DRAFT_PTR(sint32, table + 4u * (uint32)highest));
            table = *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x80u);
            *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x68u) = *SF_DRAFT_PTR(uint32, table + 4u * (uint32)highest);
            return 1;
        }
    }
    sf_GameSysJoystickSetMode(5);
    *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x68u) = 5u;
    return 1;
}

sint32 sf_GameCameraGetMode(void)
{
    FUNCTION_MARKER(0x8001C950u, "SCUS_942.40");
    return *SF_DRAFT_PTR(sint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x58u);
}

sint32 sf_GameCameraGetAction(void)
{
    FUNCTION_MARKER(0x8001C9A0u, "SCUS_942.40");
    return *SF_DRAFT_PTR(sint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x60u);
}

sint32 sf_GameCameraRequestModeBit(sint32 mode, sint8 enabled, sint32 unused_option, uint32 context)
{
    sint32 highest;
    uint32 mask, table;
    uint32 bit = 1u << ((uint32)mode & 31u);
    FUNCTION_MARKER(0x8001C780u, "SCUS_942.40");
    (void)unused_option;
    mask = *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x64u);
    if ((uint8)enabled == 0u) {
        if ((mask & bit) == 0u)
            return 0;
        mask &= ~bit;
    } else
        mask |= bit;
    *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x64u) = mask;
#ifdef SF_PROTOTYPE_19981111
    highest = 20;
#else
    highest = 12;
#endif
    for (; highest >= 0; --highest) {
        if ((mask & (1u << highest)) != 0u) {
            if (mode < highest)
                return 0;
            table = *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x78u);
            *SF_DRAFT_PTR(uint32, context) = *SF_DRAFT_PTR(uint32, table + 4u * (uint32)highest);
            return 1;
        }
    }
    return 0;
}

sint32 sf_GameCameraSetModeDefault(uint8 enabled, sint32 object, sint8 option)
{
    uint8 checked_option = (uint8)option;
    uint32 context = 0u;
    FUNCTION_MARKER(0x8001C9F0u, "SCUS_942.40");
    if ((uint8)sf_GameCameraRequestModeBit(0, (sint8)enabled, (sint32)sf_draft_guest_address(&checked_option),
                              sf_draft_guest_address(&context)) == 1u) {
        if (object != 0)
            *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR) = (uint32)object;
        sf_GameCameraApplyMode((sint32)context, enabled, (sint8)checked_option);
    }
    sf_GameCameraRequestJoystickMode(0, (sint8)enabled);
    return 1;
}

sint32 sf_CameraActivate(sint32 camera, uint8 enabled)
{
    uint32 slot, value;
    FUNCTION_MARKER(0x800182C0u, "SCUS_942.40");
    if (enabled == 1u)
        sf_CameraActivate(camera, 0u);
    if (camera == 0)
        return 0;
    for (slot = 0u; slot < 2u; ++slot) {
        value = *SF_DRAFT_PTR(uint32, SF_ADDR_gCameraList + 4u * slot);
        if (enabled == 1u) {
            if (value == 0u) {
                *SF_DRAFT_PTR(uint32, SF_ADDR_gCameraList + 4u * slot) = (uint32)camera;
                return 1;
            }
        } else if (value == (uint32)camera) {
            *SF_DRAFT_PTR(uint32, SF_ADDR_gCameraList + 4u * slot) = 0u;
            return 1;
        }
    }
    return 0;
}

sint32 sf_GameCameraActivate(uint8 enabled, sint32 object)
{
    FUNCTION_MARKER(0x80020100u, "SCUS_942.40");
    if (enabled != 0u) {
        if (object != 0)
            *SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR) = (uint32)object;
        else if (*SF_DRAFT_PTR(uint32, SF_RECOVERED_CAMERA_CONTROL_ADDR) == 0u)
            return 0;
        if (*SF_DRAFT_PTR(sint32, SF_RECOVERED_CAMERA_CONTROL_ADDR + 0x58u) == -1)
            sf_GameCameraSetModeDefault(1, object, 1);
    }
    return sf_CameraActivate((sint32)*SF_DRAFT_PTR(uint32, SF_ADDR_gCamera), enabled);
}

sint32 sf_GameCameraActivateAndDisplay(sint8 enabled, sint32 object)
{
    FUNCTION_MARKER(0x800201A8u, "SCUS_942.40");
    sf_GameCameraActivate((uint8)enabled, object);
    return sf_GameCameraDisplay(enabled);
}

sint32 sf_GameCameraDisplay(sint8 enabled)
{
    FUNCTION_MARKER(0x80020180u, "SCUS_942.40");
    return sf_CameraDisplay(*SF_DRAFT_PTR(uint32, SF_ADDR_gCamera), (uint8)enabled);
}

uint32 sf_CameraActivateAndDisplay(uint32 camera, uint8 enabled)
{
    uint32 result;
    FUNCTION_MARKER(0x800183D4u, "SCUS_942.40");
    result = (uint8)sf_CameraActivate((sint32)camera, enabled);
    if (result == 1u)
        result = (uint8)sf_CameraDisplay(camera, enabled);
    return result;
}

sint32 sf_CameraDisplay(uint32 camera, uint32 enabled)
{
    uint32 display;
    uint16 flags;
    FUNCTION_MARKER(0x80018388u, "SCUS_942.40");
    if (camera == 0u)
        return 0;
    display = *SF_DRAFT_PTR(uint32, camera);
    if (display == 0u)
        return 0;
    flags = *SF_DRAFT_PTR(uint16, display + 6u);
    if ((uint8)enabled == 1u)
        flags = (uint16)(flags | 1u);
    else
        flags = (uint16)(flags & 0xfffeu);
    *SF_DRAFT_PTR(uint16, display + 6u) = flags;
    return 1;
}

void sf_GameCameraShakeModifyMagnitude(uint32 shake, uint32 magnitude)
{
    uint32 x, y, z, fourth_word;
    FUNCTION_MARKER(0x800208A4u, "SCUS_942.40");
    x = *SF_DRAFT_PTR(uint32, magnitude);
    y = *SF_DRAFT_PTR(uint32, magnitude + 4u);
    z = *SF_DRAFT_PTR(uint32, magnitude + 8u);
    fourth_word = *SF_DRAFT_PTR(uint32, magnitude + 12u);
    *SF_DRAFT_PTR(uint32, shake + 0x0cu) = x;
    *SF_DRAFT_PTR(uint32, shake + 0x10u) = y;
    *SF_DRAFT_PTR(uint32, shake + 0x14u) = z;
    *SF_DRAFT_PTR(uint32, shake + 0x18u) = fourth_word;
}

/* New reconstructions using the upstream guest-memory bridge. Source-file
 * ownership is unresolved; these functions are not assigned to s/level.c.
 * Names and addresses are checked against the local prototype and retail. */

sint32 sf_CameraGetDisplay(uint32 camera, uint32 output)
{
    FUNCTION_MARKER(0x80018430u, "SCUS_942.40");
    if (camera == 0u || output == 0u)
        return 0;
    *SF_DRAFT_PTR(uint32, output) = *SF_DRAFT_PTR(uint32, camera);
    return 1;
}

sint32 sf_CameraSetDisplayRegion(uint32 camera, uint32 region)
{
    uint32 display;
    FUNCTION_MARKER(0x8001845Cu, "SCUS_942.40");
    if (camera == 0u || region == 0u)
        return 0;
    display = *SF_DRAFT_PTR(uint32, camera);
    if (display == 0u)
        return 0;
    *SF_DRAFT_PTR(uint32, display + 0x0cu) = region;
    return 1;
}

sint32 sf_CameraSetDisplayPriority(uint32 camera, uint32 priority)
{
    uint32 display;
    FUNCTION_MARKER(0x80018490u, "SCUS_942.40");
    if (camera == 0u)
        return 0;
    display = *SF_DRAFT_PTR(uint32, camera);
    if (display == 0u)
        return 0;
    *SF_DRAFT_PTR(uint8, display + 8u) = (uint8)priority;
    return 1;
}

void sf_CameraSetLeadFrameOffset(uint32 camera, uint32 offset)
{
    uint32 a, b, c, d;
    FUNCTION_MARKER(0x80018914u, "SCUS_942.40");
    a = *SF_DRAFT_PTR(uint32, offset);
    b = *SF_DRAFT_PTR(uint32, offset + 4u);
    c = *SF_DRAFT_PTR(uint32, offset + 8u);
    d = *SF_DRAFT_PTR(uint32, offset + 12u);
    *SF_DRAFT_PTR(uint32, camera + 0x10cu) = a;
    *SF_DRAFT_PTR(uint32, camera + 0x110u) = b;
    *SF_DRAFT_PTR(uint32, camera + 0x114u) = c;
    *SF_DRAFT_PTR(uint32, camera + 0x118u) = d;
}

void sf_CameraSetWatchFrameOffset(uint32 camera, uint32 offset)
{
    uint32 a, b, c, d;
    FUNCTION_MARKER(0x8001893Cu, "SCUS_942.40");
    a = *SF_DRAFT_PTR(uint32, offset);
    b = *SF_DRAFT_PTR(uint32, offset + 4u);
    c = *SF_DRAFT_PTR(uint32, offset + 8u);
    d = *SF_DRAFT_PTR(uint32, offset + 12u);
    *SF_DRAFT_PTR(uint32, camera + 0x198u) = a;
    *SF_DRAFT_PTR(uint32, camera + 0x19cu) = b;
    *SF_DRAFT_PTR(uint32, camera + 0x1a0u) = c;
    *SF_DRAFT_PTR(uint32, camera + 0x1a4u) = d;
}

sint32 sf_CameraSetParent(sint32 camera, sint32 parent)
{
    FUNCTION_MARKER(0x80018964u, "SCUS_942.40");
    if (camera == 0)
        return 0;
    *SF_DRAFT_PTR(uint32, (uint32)camera + 0x90u) = parent == 0 ? 0u : *SF_DRAFT_PTR(uint32, (uint32)parent + 12u);
    return 1;
}
