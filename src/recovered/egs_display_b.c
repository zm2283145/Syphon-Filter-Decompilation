#include "sf/recovered.h"

/* Retail MAIN display routines (main-b). Names from prototype SIPHON.MAP. */

void EGSDisplayBuildTile1(uint32_t *packet, uint32_t color, uint32_t xy)
{
    packet[1] = 0;
    packet[2] = 0x02000000;
    packet[3] = color | 0x68000000;
    packet[4] = xy;
}

void EGSDisplayNoSort(void)
{
    DrawSync(0);
}

int32_t EGSDisplayHAStart2(void *a, void *b, int32_t c, int32_t d)
{
    return EGSDisplayHAStart3(a, b, c, d, 30);
}

int32_t EGSDisplayHAStart(void *a, void *b, int32_t c)
{
    return EGSDisplayHAStart3(a, b, c, 0, 30);
}

void EGSHAnimationInit(void)
{
    int32_t i;

    for (i = 0; i < 14; i++)
        gHAnimationArray[i].active = 0;
}

void InitDamagePolys(void)
{
    int32_t i;

    for (i = 0; i < 60; i++)
        gDamagePolys[i].active_20 = 0;
    gDamagePolyPtr = 0;
}

void InitImages(void)
{
    int32_t i;

    for (i = 0; i < 5; i++)
        gImages[i].active_04 = 0;
    gImagePtr = 0;
}

void EGSFastInitFaceList(void)
{
    gFaceCache = gFaceList;
    EGSFaceListInit(gFaceList, 150);
}

void EGSDisplayInfraredOff(SfInfraredPacket *packet)
{
    packet->flags &= ~0x10;
    EGSDisplayPacketAreaFree(packet);
}
