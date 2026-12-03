#include "sf/recovered.h"

int32_t GSAddAnim(uint32_t animation)
{
    uint32_t secondary_display = gSniperCam.display;
    EGSDisplayAddAnim(gCamera->display, animation);
    if (gSniperMode == 2)
        return EGSDisplayAddAnim(secondary_display, animation);
    return 2;
}

uint32_t SniperToggleMode(void)
{
    return (uint8_t)sf_lower_sniper_mode_request(gSniperMode == 0u);
}

uint32_t iElectronicStopShockSnd(uint32_t channel)
{
    return sf_lower_stop_song_request(1u, channel);
}

uint32_t InterfaceRadarTurnOff(void)
{
    uint32_t result = SF_RADAR_ENABLED;
    if (result != 0u) {
        SF_RADAR_ENABLED = 0u;
        result = sf_lower_radar_remove_request();
    }
    return result;
}

uint32_t InterfaceRadarTurnOn(void)
{
    uint32_t result = SF_RADAR_ENABLED;
    if (result == 0u) {
        SF_RADAR_ENABLED = 1u;
        result = sf_lower_radar_add_request();
    }
    return result;
}
