#include "sf/recovered.h"

/* Retail MAIN 0x800D769C EGSDeviceRender (prototype SIPHON.MAP 0x800D0EFC).
 * Per-frame counters and the frame-rate sample: gGlobalFrameCounter is the
 * SIPHON.MAP name; the other frame globals are statics in the SF1 map and
 * carry the identically laid out SF2 SYPHON.MAP names (gSystemCounter,
 * gLastFrameCount, gFrameCounter, gFrameTickCount). gFrameTicks (the 100-entry
 * clock history) is authored. Matches with gcc-2.7.2-psx -fno-schedule-insns:
 * the volatile clock word is read after the history store, as written. */

void EGSDeviceRender(void)
{
    uint32_t elapsed;

    gFrameCounter++;
    gFrameTickCount++;
    gGlobalFrameCounter++;
    if (gFrameTickCount == 100)
        gFrameTickCount = 0;
    gFrameTicks[gFrameTickCount] = sf_clock_opaque_word0;
    elapsed = sf_clock_opaque_word0 - gSystemCounter;
    if (GetVideoMode() ? elapsed >= 50 : elapsed >= 60) {
        uint32_t now = sf_clock_opaque_word0;
        int32_t count = gFrameCounter;
        gFrameCounter = 0;
        gSystemCounter = now;
        gLastFrameCount = count;
    }
    EGSDisplayDraw();
}

/* Retail MAIN 0x800CACF0 EGSDisplayProjectionAngleToDistance (SIPHON.MAP).
 * Same routine as the SF2/SF3 matches, but SF1 halves with an explicit
 * round-toward-zero shift; the resolution outputs are two separate 16-bit
 * locals (a 2-element array would be 8-byte aligned and grow the frame). */
int32_t EGSDisplayProjectionAngleToDistance(int32_t angle, int32_t *distance)
{
    int16_t width, height;
    int32_t tangent;
    int32_t result;

    if (angle >= 2048)
        return 1;
    EGSDeviceGraphicsGetResolution((uint16_t *)&width, (uint16_t *)&height);
    result = EGSMath_ValueTan(angle >= 0 ? angle >> 1 : -(-angle >> 1), &tangent);
    if (result != 0)
        return result;
    *distance = sf_EGSMathFIXDiv(width >= 0 ? width >> 1 : -(-width >> 1), (uint32_t)tangent);
    return 0;
}

/* EGSDeviceCounterUnsetPeriodicCallback (SIPHON.MAP; SF2 match): unlink a periodic counter callback node
 * (next at +12) from sf_counter_list under the sf_counter_lock flag and poison its routine word (+4). */
int32_t EGSDeviceCounterUnsetPeriodicCallback(int32_t *callback)
{
    int32_t *node;
    int32_t *previous;
    uint8_t saved;

    if (callback == 0)
        return 1;
    node = (int32_t *)sf_counter_list;
    saved = sf_counter_lock;
    sf_counter_lock = 1;
    previous = 0;
    while (node && node != callback) {
        previous = node;
        node = (int32_t *)(uintptr_t)node[3];
    }
    if (node == 0) {
        sf_counter_lock = saved;
        return 1;
    }
    if (previous == 0)
        sf_counter_list = (void *)(uintptr_t)node[3];
    else
        previous[3] = node[3];
    node[1] = (int32_t)0xcacacaca;
    sf_counter_lock = saved;
    return 0;
}

/* EGSDeviceFrameRateLastNFrames (SIPHON.MAP): frames per second over the last n frames of the gFrameTicks
 * ring (100 entries), capped at half the video rate (60 NTSC / 50 PAL). */
uint32_t EGSDeviceFrameRateLastNFrames(int16_t n)
{
    int32_t index = gFrameTickCount - n;
    uint32_t now = gFrameTicks[gFrameTickCount];
    int32_t rate = GetVideoMode() ? 50 : 60;
    uint32_t fps;

    if (index < 0)
        index += 100;
    fps = (uint32_t)(n * rate) / (now - gFrameTicks[index]);
    return (fps > (uint32_t)(rate >> 1)) ? (uint32_t)(rate >> 1) : fps;
}

/* EGSDeviceControllerRead (SIPHON.MAP; SF2/SF3 match plus SF1's debug assert): hand back the 60-byte
 * gControllerInfo record of 'port' (asserts and returns 1 when port >= 8). */
int32_t EGSDeviceControllerRead(void *out_arg, uint32_t port)
{
    typedef struct { uint8_t data[60]; } ControllerState;
    ControllerState **out = out_arg;

    if (port < 8) {
        *out = &((ControllerState *)gControllerInfo)[port];
        return 0;
    }
    EGSDebugAssert(1, 0, SfEgsdevSourceFile, 692);
    return 1;
}

/* EGSDeviceControllerGetStatus (SIPHON.MAP): status byte (first byte) of the port's gControllerInfo record. */
int32_t EGSDeviceControllerGetStatus(uint32_t port, uint8_t *status)
{
    typedef struct { uint8_t data[60]; } ControllerState;

    if (port < 8) {
        *status = ((ControllerState *)gControllerInfo)[port].data[0];
        return 0;
    }
    EGSDebugAssert(1, 0, SfEgsdevSourceFile, 718);
    return 1;
}

/* EGSDeviceCdIsStreaming (SIPHON.MAP): report the CD streaming flag (gIsStreamingFlag) through *streaming. */
int32_t EGSDeviceCdIsStreaming(uint8_t *streaming)
{
    *streaming = gIsStreamingFlag;
    return 0;
}

/* EGSDevicePlatformInit (SIPHON.MAP): nothing to initialise on the PlayStation. */
int32_t EGSDevicePlatformInit(void)
{
    return 0;
}

/* EGSDeviceGraphicsReset (SIPHON.MAP): ResetGraph(mode) for modes 0, 1 and 3; returns 1 (rejected) for 2 or >= 4. */
int32_t EGSDeviceGraphicsReset(int32_t mode)
{
    if (mode >= 4 || mode == 2)
        return 1;
    ResetGraph(mode);
    return 0;
}

/* EGSDeviceControllerInit (SIPHON.MAP): MemCardInit(0), PadInitDirect on the two 34-byte pad buffers, PadStartCom. */
int32_t EGSDeviceControllerInit(void)
{
    MemCardInit(0);
    PadInitDirect(sfPadBuffers, sfPadBuffers + 34);
    PadStartCom();
    sfControllerInitFlag = 1;
    return 0;
}

int32_t EGSDeviceUnhang(void)
{
    HANG = 0;
    HANGra = 0;
    HANGsp = 0;
    HANGpc = 0;
    return lastCounterTickSort = lastCounterTick;
}
