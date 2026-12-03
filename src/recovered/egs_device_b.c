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
