#include "game_draft.h"
#include "sf/game_control_callers.h"

sint32 sf_EGSDisplayAddAnim(sint32 display, sint32 animation);

sint32 sf_GSAddAnim(uint32 animation)
{
    uint32 secondary_display = *SF_DRAFT_PTR(uint32, SF_GS_ADD_SNIPER_CAMERA);
    uint32 camera = *SF_DRAFT_PTR(uint32, SF_GS_ADD_CAMERA);
    FUNCTION_MARKER(0x80081DBCu, "SCUS_942.40");
    sf_EGSDisplayAddAnim((sint32)*SF_DRAFT_PTR(uint32, camera), (sint32)animation);
    if (*SF_DRAFT_PTR(uint32, SF_GS_ADD_SNIPER_MODE) == 2u)
        return sf_EGSDisplayAddAnim((sint32)secondary_display, (sint32)animation);
    return 2;
}

uint32 sf_SniperToggleMode(void)
{
    FUNCTION_MARKER(0x8002FAF8u, "SCUS_942.40");
    return (uint8)sf_lower_sniper_mode_request(SF_CONTROL_MODE == 0u);
}

uint32 sf_iElectronicStopShockSnd(uint32 channel)
{
    FUNCTION_MARKER(0x8002DD98u, "SCUS_942.40");
    return sf_lower_stop_song_request(1u, channel);
}

uint32 sf_InterfaceRadarTurnOff(void)
{
    uint32 result = SF_RADAR_ENABLED;
    FUNCTION_MARKER(0x8003C8C4u, "SCUS_942.40");
    if (result != 0u) {
        SF_RADAR_ENABLED = 0u;
        result = sf_lower_radar_remove_request();
    }
    return result;
}

uint32 sf_InterfaceRadarTurnOn(void)
{
    uint32 result = SF_RADAR_ENABLED;
    FUNCTION_MARKER(0x8003CA38u, "SCUS_942.40");
    if (result == 0u) {
        SF_RADAR_ENABLED = 1u;
        result = sf_lower_radar_add_request();
    }
    return result;
}
