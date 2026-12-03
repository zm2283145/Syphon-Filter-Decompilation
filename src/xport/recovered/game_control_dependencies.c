#include "game_draft.h"
#include "sf/game_control_callers.h"
#include "sf/path_point.h"

sint32 sub_800243FC(int16_t first, sint32 second, sint32 third, uint8 foot);
sint32 sub_8006BE10(sint32 kind, sint32 channel);
sint32 sub_8002FA48(sint8 enabled);
uint32 sf_iInterfaceRadarRemove(void);
sint32 sf_iInterfaceRadarAdd(void);
sint32 sub_800229F0(sint32 actor, sint32 point, uint32 output);

#ifndef SF_PROTOTYPE_19981111
uint32_t sf_lower_path_coordinate(void *actor, uint32_t point, SfVector3 *output)
{
    return (uint32_t)sub_800229F0((sint32)sf_draft_guest_address(actor),
                                (sint32)point, sf_draft_guest_address(output));
}
#endif

uint32 sf_lower_player_foot_request(int32_t first, uint32 second,
                                    uint32 third, uint32 foot)
{
    return (uint32)sub_800243FC((int16_t)first, (sint32)second, (sint32)third, (uint8)foot);
}

uint32 sf_lower_stop_song_request(uint32 kind, uint32 channel)
{
    return (uint32)sub_8006BE10((sint32)kind, (sint32)channel);
}

uint32 sf_lower_sniper_mode_request(uint32 enabled)
{
    return (uint32)sub_8002FA48((sint8)enabled);
}

uint32 sf_lower_radar_remove_request(void)
{
    return sf_iInterfaceRadarRemove();
}

uint32 sf_lower_radar_add_request(void)
{
    return (uint32)sf_iInterfaceRadarAdd();
}
