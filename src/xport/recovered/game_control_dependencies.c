#include "game_draft.h"
#include "sf/game_control_callers.h"

sint32 sub_800243FC(int16_t first, sint32 second, sint32 third, uint8 foot);
sint32 sub_8006BE10(sint32 kind, sint32 channel);
sint32 sub_8002FA48(sint8 enabled);
uint32 sf_iInterfaceRadarRemove(void);
sint32 sf_iInterfaceRadarAdd(void);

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
