/* Explicit unverified setter hooks. These model caller ABI/mutations only;
 * they are test support and contribute no matching code or production logic. */
#include "game_draft.h"
#include "sf/recovered.h"

static uint32 response, count, events[16][3];

void sf_test_orientation_configure(uint32 result)
{
    response = result;
    count = 0;
}

uint32 sf_test_orientation_count(void) { return count; }
uint32 sf_test_orientation_event(uint32 index, uint32 field)
{
    return index < count && index < 16u && field < 3u ? events[index][field] : 0u;
}

static sint32 record(uint32 kind, uint32 channel, uint32 scratch)
{
    if (count < 16u) {
        events[count][0] = kind;
        events[count][1] = channel;
        events[count][2] = scratch;
    }
    ++count;
    *SF_DRAFT_PTR(uint8, channel) ^= (uint8)kind;
    *SF_DRAFT_PTR(uint8, scratch + 0x2du) ^= (uint8)(kind + 0x40u);
    return (sint32)response;
}

int32_t CameraMoveSetVectorClamped(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{ return record(1, (uint32)(uintptr_t)channel, (uint32)(uintptr_t)scratch); }
int32_t CameraMoveSetAngleClamped(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{ return record(2, (uint32)(uintptr_t)channel, (uint32)(uintptr_t)scratch); }
int32_t CameraMoveSetAngleFromDirection(SfCameraMoveChannel *channel, SfCameraMoveScratch *scratch)
{ return record(3, (uint32)(uintptr_t)channel, (uint32)(uintptr_t)scratch); }
sint32 sf_CameraMoveSetVectorClamped(uint32 channel, sint32 scratch) { return record(1, channel, (uint32)scratch); }
sint32 sf_CameraMoveSetAngleClamped(uint32 channel, sint32 scratch) { return record(2, channel, (uint32)scratch); }
sint32 sf_CameraMoveSetAngleFromDirection(uint32 channel, uint32 scratch) { return record(3, channel, scratch); }
