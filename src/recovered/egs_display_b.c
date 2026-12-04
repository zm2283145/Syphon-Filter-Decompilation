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
    EGSDisplayPacketAreaFree();
}

int32_t EGSDisplayHAStartUnique(SfHAFrame *frame, void *anim, uint8_t loop)
{
    if (frame->ha_20 != 0)
        EGSDisplayHAStop((uint32_t)(uintptr_t)frame, (*frame->ha_20)->id_04);
    return EGSDisplayHAStart3(frame, anim, loop, 0, 30);
}

void EGSDisplayBuildPoly4GTrans(uint32_t *packet, uint32_t c0, uint32_t xy0, uint32_t c1, uint32_t xy1, uint32_t c2, uint32_t xy2, uint32_t c3, uint32_t xy3, uint32_t mode)
{
    packet[1] = 0;
    packet[2] = 0x08000000;
    packet[3] = c0 | 0x38000000;
    packet[4] = xy0;
    packet[6] = c1;
    packet[8] = xy1;
    packet[10] = c2;
    packet[5] = xy2;
    packet[7] = c3;
    packet[9] = xy3;
    if (mode < 4) {
        packet[11] = mode;
        ((uint8_t *)packet)[15] |= 2;
    } else {
        packet[11] = 4;
    }
}

void EGSDisplayBuildPoly4FTrans(uint32_t *packet, uint32_t color, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t mode)
{
    packet[1] = 0;
    packet[2] = 0x05000000;
    packet[3] = color | 0x28000000;
    packet[4] = a2;
    packet[5] = a3;
    packet[6] = a4;
    packet[7] = a5;
    if (mode < 4) {
        packet[8] = mode;
        ((uint8_t *)packet)[15] |= 2;
    } else {
        packet[8] = 4;
    }
}

void EGSDisplayBuildPoly3FT(uint32_t *packet, uint32_t color, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7)
{
    packet[1] = 0;
    packet[2] = 0x07000000;
    packet[3] = color | 0x24000000;
    packet[4] = a2;
    packet[5] = a3;
    packet[6] = a4;
    packet[7] = a5;
    packet[8] = a6;
    packet[9] = a7;
}

SfHAnimation *FindFreeHAnimation(void)
{
    int32_t i;

    for (i = 0; i < 14; i++)
        if (gHAnimationArray[i].active == 0)
            return &gHAnimationArray[i];
    return 0;
}

void EGSDisplayResetOTs(void)
{
    int32_t i;

    for (i = 0; i < gCameraID * 2; i++)
        gOtbl[i].first = 0;
}

int32_t HMDInitOT(void)
{
    int32_t i;

    for (i = 0; i < 24; i++) {
        hmdOtbl[i].length = 8;
        hmdOtbl[i].org = EGSMemMalloc(1024);
        GsClearOt(0, 0, &hmdOtbl[i]);
    }
    return 24 * 1024;
}

void EGSDisplaySetupTransformWorldToScreen(SfWorldCamera2 *camera)
{
    camera->zero_18 = 0;
    camera->matrix_1c = *camera->frame_00;
    GsSetProjection(camera->unknown_04);
    GsSetView2(camera->view_68);
    EGSDisplaySetupGTE(&gEGSIdentityMatrix);
}

int32_t EGSDisplayFindSectorWithLight(SfLightAnim *anim, int32_t light)
{
    int32_t sector = anim->model_10->sector_20;
    uint16_t *lights;
    int32_t i;

    if ((sector >> 24) != -128)
        return 25;
    lights = EGSDisplayGetSectorLightArray(sector);
    if (lights != 0) {
        for (i = 0; i < 32; i += 2) {
            if ((lights[i] & 0x7FFF) == light)
                return 0;
            if ((int16_t)lights[i] == -1)
                return 9;
        }
    }
    return 9;
}

/* EGSDisplayInfraredOn (SIPHON.MAP; SF1 form of the SF2 match): carve five 8000-byte image buffers out of the
 * packet area (asserting the allocation and the mode), flag the camera packet (+6 bit 0x10), select the mode's
 * colour from gInfraredModes and reset the image pointer. */
void EGSDisplayInfraredOn(SfInfraredPacket *packet, int32_t mode)
{
    uint8_t *mem = EGSDisplayPacketAreaMalloc(40000);
    int32_t i;

    if (mem == 0)
        EGSDebugAssert(1, 0, SfEgshmdSourceFile, 262);
    if (mode >= 2)
        EGSDebugAssert(1, 0, SfEgshmdSourceFile, 263);
    packet->flags |= 0x10;
    gInfraredColor = gInfraredModes[mode];
    for (i = 0; i < 5; i++) {
        sfImagesView[i].data_0c = (uint32_t)(uintptr_t)mem;
        mem += 8000;
        sfImagesView[i].active_04 = 0;
        sfImagesView[i].unknown_40 = 0;
    }
    gImagePtr = 0;
}

int32_t EGSDisplayDeleteAnim(uint8_t *display, uint8_t *animation)
{
    uint32_t flags;
    uint32_t active;

    if (*(uint32_t *)(display + 20) == 0u) {
        if (animation == 0)
            return 1;
        flags = *(uint32_t *)((uintptr_t)*(uint32_t *)(animation + 16) + 40u);
        if (*(uint32_t *)animation != 0u) {
            if (flags & 0x400000u) {
                goto find_active;
                do {
                    EGSDisplayHAStop((int32_t)(uintptr_t)animation, *(int16_t *)((uintptr_t)active + 4));
                find_active:
                    active = (uint32_t)EGSDisplayGetHA((int32_t)(uintptr_t)animation, -1);
                } while (active != 0u);
            }
            EGSListRemove((uint32_t *)(display + 140), *(uint32_t *)animation);
            *(uint32_t *)animation = 0u;
        }
    }
    return 0;
}
