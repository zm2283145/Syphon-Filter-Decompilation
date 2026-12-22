/* SF1 unit: egs_setters_b part 4 of 12 */
void *FindFreeCallback(void)
{
    int32_t index;

    if (!gCallbacksInitialized) {
        gCallbacksInitialized = 1;
        for (index = 4; index >= 0; --index)
            gCallbackArray[index][1] = 0xCACACACAu;
    }
    for (index = 0; index < 5; ++index) {
        if (gCallbackArray[index][1] == 0xCACACACAu) {
            gCallbackArray[index][1] = 0;
            return gCallbackArray[index];
        }
    }
    return 0;
}


/* SF1 unit: regional frame wait */
/* Japan 0x800D7C48, Italian 0x800D7DC0; the US executable has no such routine.
 * Waits until 250 root-counter ticks per frame of the frame interval have
 * passed since the last call. GsSwapDispBuff callers pass a flag that this
 * routine does not read. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
void SfJpWaitFrame_800D7C48(uint8_t run)
{
    extern int32_t GetRCnt(uint32_t counter);
    extern int16_t SfHalf_80116484[];
    extern uint32_t SfJpLastWaitCount;

    while ((GetRCnt(0xF2000001) & 0xFFFF) - SfJpLastWaitCount <= (uint32_t)(SfHalf_80116484[0] * 250)) {
    }
    SfJpLastWaitCount = GetRCnt(0xF2000001);
}
#endif


/* SF1 unit: egs_device_b part 1 of 3 */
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


/* SF1 unit: video_mode part 2 of 2 */
uint32_t EGSDeviceSetVideoType(uint32_t value)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    /* PAL and Japan clear all of VRAM before switching the display mode. */
    extern const SfClearRect SfPalVideoClear;
    SfClearRect rect = SfPalVideoClear;

    ResetGraph(0);
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
#endif
    return SetVideoMode((uint32_t)(int32_t)(int16_t)value);
}

int32_t EGSDeviceGetVideoType(void)
{
    return (int16_t)GetVideoMode();
}

/* SF1 unit: egs_ports_b part 4 of 10 */
int32_t EGSDeviceGraphicsInit(int32_t width, int32_t height, uint32_t mode)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    /* These names are access views only. */
    extern int16_t SfPalDisplayWindow[];
    extern int16_t gCurrentDrawBuffer[];
    extern int16_t SfDisplayBufferIndex[];
    extern void SetDispMask(int32_t mask);
#endif
    if (width > 0 && height > 0 && mode < 2) {
        GsInitGraph(width & 0xffff, height & 0xffff, 4, 1, mode == 1);
        GsDefDispBuff(0, 0, 0, height & 0xffff);
#if SF_PAL_VIDEO
        SfPalDisplayWindow[0] = 24;
        SfPalDisplayWindow[2] = height - 2;
#endif
        GsInit3D();
        SfScreenWidth = width;
        SfScreenHeight = height;
        SfGraphicsColorMode = mode;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
        SetDispMask(1);
        gCurrentDrawBuffer[0] = 0;
        SfDisplayBufferIndex[0] = 1;
#endif
        EGSDeviceGraphicsClearScreen(0);
        return 0;
    }
    return 1;
}

int32_t EGSDeviceGraphicsReInit(int32_t width, int32_t height, int32_t mode)
{
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    /* Halfword access views. PAL also programs the display window
     * and resets both buffer indices before clearing the screen. */
    extern int16_t SfPalDisplayWindow[];
    extern int16_t gCurrentDrawBuffer[];
    extern int16_t SfDisplayBufferIndex[];
    extern void SetDispMask(int32_t mask);
#endif
    if (width <= 0)
        width = SfScreenWidth;
    if (height <= 0)
        height = SfScreenHeight;
    if ((uint32_t)mode >= 2)
        mode = SfGraphicsColorMode;
    GsInitGraph2(width & 0xffff, height & 0xffff, 4, 1, mode == 1);
    GsDefDispBuff(0, 0, 0, height & 0xffff);
#if SF_PAL_VIDEO
    SfPalDisplayWindow[0] = 24;
    SfPalDisplayWindow[2] = height - 2;
#endif
    SfScreenWidth = width;
    SfScreenHeight = height;
    SfGraphicsColorMode = mode;
    POSITION.x = SfScreenOffset.x + (width >> 1);
    POSITION.y = SfScreenOffset.y + (height >> 1);
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    SetDispMask(1);
    gCurrentDrawBuffer[0] = 0;
    SfDisplayBufferIndex[0] = 1;
#endif
    EGSDeviceGraphicsClearScreen(0);
    return 0;
}

int32_t EGSDeviceGraphicsClearScreen(uint8_t *color)
{
    SfClearRect rect;

    rect.x = 0;
    rect.y = 0;
    if (SfGraphicsColorMode == 0)
        rect.w = SfScreenWidth;
    else if (SfGraphicsColorMode == 1)
        rect.w = SfScreenWidth * 3 / 2;
    else
        return 1;
    rect.h = SfScreenHeight * 2;
    VSync(0);
    ResetGraph(1);
    if (!color)
        ClearImage(&rect, 0, 0, 0);
    else
        ClearImage(&rect, color[0], color[1], color[2]);
    return 0;
}


/* SF1 unit: egs_setters_b part 7 of 12 */
int32_t EGSDeviceGraphicsSetColorMode(int32_t mode)
{
    return EGSDeviceGraphicsReInit(SfScreenWidth, SfScreenHeight, mode);
}

int32_t EGSDeviceGraphicsGetColorMode(int32_t *mode)
{
    *mode = SfGraphicsColorMode;
    return 0;
}


/* SF1 unit: egs_misc_b part 19 of 28 */
int32_t EGSDeviceGraphicsSetResolution(int32_t width, int32_t height)
{
    return EGSDeviceGraphicsReInit(width, height, SfGraphicsColorMode);
}

void EGSDeviceVibrateStopInterrupt(int32_t index)
{
    SfByteFlags[index] = 0;
}


/* SF1 unit: device_resolution */
#include "sf/recovered.h"
uint32_t EGSDeviceGraphicsGetResolution(uint16_t *width_output,uint16_t *height_output)
{
    *(volatile uint16_t *)width_output=sf_device_resolution_width;
    *(volatile uint16_t *)height_output=sf_device_resolution_height;
    return 0;
}

/* SF1 unit: egs_device_b part 3 of 3 */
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
    EGSDebugAssert(1, 0, SfEgsdevSourceFile, SF_EGSDEV_CONTROLLER_READ_LINE);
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
    EGSDebugAssert(1, 0, SfEgsdevSourceFile, SF_EGSDEV_CONTROLLER_GET_STATUS_LINE);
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
#if defined(SF_VERSION_NTSC_J)
    sfControllerInitFlag = 0; /* Japan clears the flag */
#else
    sfControllerInitFlag = 1;
#endif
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

/* SF1 unit: counterpart_matches part 102 of 128 */
/* 0x800D7AEC: EGSDeviceControllerDecodePacket (no MAP symbol; the counterpart list pairs it with EGSDeviceControllerInit, but that routine is at 0x800D7AAC). Static pad-packet decoder called by EGSDeviceControllerPoll for each device slot: copies status, type, active-high buttons and stick bytes, arms the DualShock actuators when the pad reports state 6, derives the digital direction vector from the d-pad bits (cancelling opposing presses), and for analog pad types fills both stick vectors and promotes a stick deflection beyond 96 to a d-pad bit when no d-pad direction is held. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. The bit helpers are GNU nested inline functions on the PS1 build (the repo convention for routines whose helpers retail inlined). */
void EGSDeviceControllerDecodePacket(void *device, uint8_t *packet, int32_t port)
{
    typedef struct SfPadState {
        uint8_t status;
        uint8_t type;
        uint8_t analog;
        uint8_t pad_3;
        uint16_t buttons;
        uint8_t right_x;
        uint8_t right_y;
        uint8_t left_x;
        uint8_t left_y;
        uint8_t pad_a[2];
        SfTransformVector4 axis[3];
    } SfPadState;
    extern int32_t PadGetState(int32_t port);
    extern int32_t PadInfoMode(int32_t port, int32_t term, int32_t offs);
    extern int32_t PadSetActAlign(int32_t port, uint8_t *table);
    extern void PadSetAct(int32_t port, uint8_t *table, int32_t len);
    extern uint8_t SfData_80116564[];
    int32_t state;
    int32_t v;
    int32_t i;
    int32_t x;
    int32_t z;
    int32_t az;
#ifdef SF_PS1_MATCHING
    auto inline int32_t sf_pad_button_test(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        return (((uint32_t *)bits)[word] & mask) != 0;
    }
    auto inline void sf_pad_button_set(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        ((uint32_t *)bits)[word] |= mask;
    }
    auto inline void sf_pad_button_clear(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        ((uint32_t *)bits)[word] &= ~mask;
    }
#else
#define sf_pad_button_test(bits, bit) (((pad->buttons) >> (bit)) & 1)
#define sf_pad_button_set(bits, bit) ((void)(bits), pad->buttons |= (uint16_t)(1 << (bit)))
#define sf_pad_button_clear(bits, bit) ((void)(bits), pad->buttons &= (uint16_t)~(1 << (bit)))
#endif

#define pad ((SfPadState *)device)
#define SF_PAD_BITS ((uint8_t *)&pad->buttons)
    if (packet[0] == 0xFF) {
        pad->status = 0xFF;
        pad->type = 0;
        pad->buttons = 0;
        return;
    }
    pad->status = packet[0];
    pad->type = packet[1] >> 4;
    pad->analog = 0;
    pad->buttons = ~((packet[2] << 8) | packet[3]);
    pad->right_x = packet[4];
    pad->right_y = packet[5];
    pad->left_x = packet[6];
    pad->left_y = packet[7];
    state = PadGetState(port);
    if (PadInfoMode(port, 2, 0) != 0 && sfControllerInitFlag != 0 && state == 6) {
        if (PadSetActAlign(port, SfData_80116564) != 0) {
            PadSetAct(port, SfByteFlags, 2);
        }
    }
    pad->axis[0].x = 0;
    pad->axis[0].y = 0;
    pad->axis[0].z = 0;
    if (sf_pad_button_test(SF_PAD_BITS, 12)) {
        pad->axis[0].z = 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 14)) {
        pad->axis[0].z -= 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 13)) {
        pad->axis[0].x += 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 15)) {
        pad->axis[0].x -= 127;
    }
    if (sf_pad_button_test(SF_PAD_BITS, 12) && sf_pad_button_test(SF_PAD_BITS, 14)) {
        sf_pad_button_clear(SF_PAD_BITS, 12);
        sf_pad_button_clear(SF_PAD_BITS, 14);
    }
    if (sf_pad_button_test(SF_PAD_BITS, 13) && sf_pad_button_test(SF_PAD_BITS, 15)) {
        sf_pad_button_clear(SF_PAD_BITS, 13);
        sf_pad_button_clear(SF_PAD_BITS, 15);
    }
    if (sf_pad_button_test(SF_PAD_BITS, 12) || sf_pad_button_test(SF_PAD_BITS, 14)) {
        sf_pad_button_clear(SF_PAD_BITS, 13);
        sf_pad_button_clear(SF_PAD_BITS, 15);
    } else if (sf_pad_button_test(SF_PAD_BITS, 13) || sf_pad_button_test(SF_PAD_BITS, 15)) {
        sf_pad_button_clear(SF_PAD_BITS, 12);
        sf_pad_button_clear(SF_PAD_BITS, 14);
    }
    if (pad->type == 2 || pad->type == 5 || pad->type == 7) {
        pad->analog = 1;
        v = pad->left_x - 127;
        if (v >= 128) {
            v = 127;
        }
        pad->axis[1].x = v;
        pad->axis[1].y = 0;
        pad->axis[1].z = (pad->left_y - 127 < 128) ? 127 - pad->left_y : -127;
        v = pad->right_x - 127;
        if (v >= 128) {
            v = 127;
        }
        pad->axis[2].x = v;
        pad->axis[2].y = 0;
        pad->axis[2].z = (pad->right_y - 127 < 128) ? 127 - pad->right_y : -127;
        if (pad->axis[0].x == 0 && pad->axis[0].y == 0 && pad->axis[0].z == 0) {
            for (i = 1; i < 2; i++) {
                z = pad->axis[i].z;
                az = z >= 0 ? z : -z;
                if (az > 96 || (pad->axis[i].x >= 0 ? pad->axis[i].x : -pad->axis[i].x) > 96) {
                    x = pad->axis[i].x;
                    if ((x >= 0 ? x : -x) < az) {
                        if (z > 96) {
                            sf_pad_button_set(SF_PAD_BITS, 12);
                        } else if (z < -96) {
                            sf_pad_button_set(SF_PAD_BITS, 14);
                        }
                    } else if (x > 96) {
                        sf_pad_button_set(SF_PAD_BITS, 13);
                    } else if (x < -96) {
                        sf_pad_button_set(SF_PAD_BITS, 15);
                    }
                    break;
                }
            }
        }
    }
#undef SF_PAD_BITS
#undef pad
#ifndef SF_PS1_MATCHING
#undef sf_pad_button_test
#undef sf_pad_button_set
#undef sf_pad_button_clear
#endif
}


/* SF1 unit: counterpart_matches part 16 of 128 */
/* 0x800D837C */
int32_t EGSDeviceControllerPoll(void)
{
    typedef struct SfPadDevice {
        uint8_t unknown_00;
        uint8_t present;
        uint8_t unknown_02[58];
    } SfPadDevice;
    extern SfPadDevice SfData_80122478[8];
    extern uint8_t SfData_80122658[2][34];
    extern void EGSDeviceControllerDecodePacket(void *device, uint8_t *packet, int32_t port);
    int32_t port;
#if defined(SF_VERSION_PAL_E)
    uint32_t buttons;
    const uint32_t *held;
#endif

    for (port = 0; port < 2; port++) {
        if (SfData_80122658[port][1] == 0x80) {
            EGSDeviceControllerDecodePacket(&SfData_80122478[port * 4 + 0], &SfData_80122658[port][2], port);
            EGSDeviceControllerDecodePacket(&SfData_80122478[port * 4 + 1], &SfData_80122658[port][10], port);
            EGSDeviceControllerDecodePacket(&SfData_80122478[port * 4 + 2], &SfData_80122658[port][18], port);
            EGSDeviceControllerDecodePacket(&SfData_80122478[port * 4 + 3], &SfData_80122658[port][26], port);
        } else {
            EGSDeviceControllerDecodePacket(&SfData_80122478[port * 4 + 0], &SfData_80122658[port][0], port);
            SfData_80122478[port * 4 + 1].present = 0;
            SfData_80122478[port * 4 + 2].present = 0;
            SfData_80122478[port * 4 + 3].present = 0;
        }
    }
#if defined(SF_VERSION_PAL_E)
    /* FORCED: inline_nop. The English build still tests two buttons of the
     * second controller, but the body of that test is a single nop. GCC drops
     * an empty body together with its test, so the nop is written out here. */
    buttons = *(uint16_t *)&SfData_80122478[4].unknown_02[2];
    held = &buttons;
    if (SF_BIT_ARRAY_TEST(held, 11) && SF_BIT_ARRAY_TEST(held, 8)) {
        __asm__ volatile("nop");
    }
#endif
    return 0;
}


/* SF1 unit: claude_publisher part 1 of 6 */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244 4210 4152 4389 4018 4245 4146) /* narrowing stores and block-scope externs as compiled */
#endif

/* Exact US retail MAIN routines integrated by the SF1 publisher whose retail signature conflicts with an older
 * block-scope declaration elsewhere, so they cannot share counterpart_matches.c. */

/* 0x800D85BC: EGSDeviceControllerVibrate (prototype MAP name). Controller vibration commands 0..4 (small/large motor with a timed stop through EGSDisplayQueueInterrupt, enable, disable, stop) returning 7 when the controller layer is active, else 6. Its 5-entry jump table at 0x800138EC is 20 bytes; gcc emits 24 with 4 bytes of unowned alignment zero-fill (accepted under the unowned-alignment-pad rule). Defined in its own file because older callers declare it void. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t EGSDeviceControllerVibrate(int32_t command, int32_t value, int32_t ticks)
{
#ifdef SF_PS1_MATCHING
    extern uint8_t SfByte_80116888;
    extern uint8_t SfByte_80116889;
#define SF_VIBRATE_0 SfByte_80116888
#define SF_VIBRATE_1 SfByte_80116889
#else
#define SF_VIBRATE_0 SfByteFlags[0]
#define SF_VIBRATE_1 SfByteFlags[1]
#endif

    switch (command) {
    case 0:
        if (sfControllerInitFlag) {
            if ((uint8_t)value) {
                SfByteFlags[command] = 1;
            } else {
                SfByteFlags[command] = 0;
            }
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)EGSDeviceVibrateStopInterrupt, (uint8_t)ticks, command);
        }
        break;
    case 1:
        if (sfControllerInitFlag) {
            SfByteFlags[command] = value;
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)EGSDeviceVibrateStopInterrupt, (uint8_t)ticks, command);
        }
        break;
    case 3:
        sfControllerInitFlag = 1;
        break;
    case 4:
        sfControllerInitFlag = 0;
        /* fall through */
    case 2:
        SF_VIBRATE_0 = 0;
        SF_VIBRATE_1 = 0;
        break;
    }
    return sfControllerInitFlag ? 7 : 6;
#undef SF_VIBRATE_0
#undef SF_VIBRATE_1
}


/* SF1 unit: egs_frame_b part 3 of 24 */
int32_t EGSDeviceControllerStop(void)
{
    PadStopCom();
    return 0;
}


/* SF1 unit: demo_map_matches part 10 of 270 */
/* 0x800D86E4: EmergencyPrintNum (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Crash-screen hex printer: formats the value with SfEmergencyHexFormat, then for each requested digit sets the sprite's u/v from the digit or letter texture-coordinate table (two bytes per glyph), draws it with DrawPrim/DrawSync and advances x by 8. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void EmergencyPrintNum(uint8_t *sprite, uint32_t n, int32_t digits)
{
    typedef struct {
        uint8_t tag[8];
        int16_t x;
        int16_t y;
        uint8_t u;
        uint8_t v;
    } SfEmergencySprite;
    extern uint8_t SfEmergencyDigitUV[20];
    extern uint8_t SfEmergencyLetterUV[12];
    extern char SfEmergencyHexFormat[];
    extern void DrawPrim(void *prim);
    extern int sprintf(char *out, const char *format, ...);
    uint8_t buf[16];
    int32_t i;
    int32_t j;
    uint8_t c;

    sprintf((char *)buf, SfEmergencyHexFormat, n);
    for (i = 0; i < digits; i++) {
        c = buf[i];
        if (c >= '0' && c <= '9') {
            j = (c - '0') * 2;
            sprite[12] = SfEmergencyDigitUV[j];
            sprite[13] = SfEmergencyDigitUV[j + 1];
        } else {
            j = (c - 'A') * 2;
            sprite[12] = SfEmergencyLetterUV[j];
            sprite[13] = SfEmergencyLetterUV[j + 1];
        }
        DrawPrim(sprite);
        DrawSync(0);
        *(int16_t *)(sprite + 8) += 8;
    }
}
#endif

/* 0x800D87E0: ServiceCallbacks (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). VSync service routine. Retail replaces the prototype hang screen with an EGSDeviceProtectedCall watchdog: once the armed start tick is more than one tick old it runs the optional timeout hook, marks the call fired and redirects the interrupted thread (BIOS context at 0x110) to EGSDeviceProtectReturn with the saved ra. Then advances the system tick when enabled and services the countdown list under sf_counter_lock, calling each entry's routine when its count reaches 1 and reloading the count. The address-only label sf_clock_service_address is kept as an alias. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation.
 * PAL Italian, English and Spanish add a hang screen: when the sort tick has not followed the counter
 * tick for SF_HANG_TICKS ticks the screen is cleared, and on the next tick the interrupted thread's
 * pc, ra and sp are printed. Pad button 11 then restarts MainLoop with a fresh stack and system
 * state 2; button 8 resumes the thread through EGSEmergencyBreak. */
#ifdef SF_PS1_MATCHING
void ServiceCallbacks(void)
{
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_S)
#define SF_HANG_TICKS 1201
#elif defined(SF_VERSION_PAL_E)
#define SF_HANG_TICKS 0x8000
#endif
    typedef struct SfCounter {
        void (*fn)(void);
        int32_t period;
        int32_t count;
        struct SfCounter *next;
    } SfCounter;
    extern uint32_t SfProtectStartTick;
    extern uint32_t SfProtectSavedRa;
    extern void (*SfProtectTimeoutHook)(void);
    extern uint8_t SfProtectFired;
    extern uint8_t SfSystemTickEnable;
    extern uint32_t sfSystemTick __asm__("sf_clock_opaque_word0");
    extern void EGSDeviceProtectReturn(void);
#ifdef SF_HANG_TICKS
    typedef struct {
        int16_t x;
        int16_t y;
        int16_t w;
        int16_t h;
    } SfHangRect;
    typedef struct {
        uint8_t tag[8];
        int16_t x;
        int16_t y;
        uint8_t u;
        uint8_t v;
        uint16_t clut;
        int16_t w;
        int16_t h;
    } SfHangSprite;
    extern SfHangRect SfHangClearRect[];
    extern SfHangSprite SfHangDigitSprite;
    extern uint8_t SfHangDrawMode[];
    extern uint32_t gEmergencyRA[];
    extern void EGSEmergencyBreak(void);
    extern void MainLoop(void);
    extern int32_t sfHangSystemState[] __asm__("gSystemState");
    extern uint8_t sfHangHaltState[] __asm__("gSysHaltState");
    extern int ResetGraph(int mode);
    extern void GsSwapDispBuff(void);
    extern void SetSprt(void *p);
    extern uint16_t GetClut(int x, int y);
    extern void SetDrawMode(void *p, int dfe, int dtd, int tpage, void *tw);
    extern void DrawPrim(void *p);
#endif
    uint32_t *tc = *(uint32_t **)0x110;
#ifdef SF_HANG_TICKS
    uint32_t elapsed = lastCounterTick - lastCounterTickSort;
#endif
    SfCounter *cb;
    SfCounter *next;
    uint32_t start = SfProtectStartTick;
#ifdef SF_HANG_TICKS
    SfHangRect rect;
    uint8_t *pad;
    auto inline int32_t sf_hang_button(uint8_t *bits, int32_t bit)
    {
        uintptr_t misalign = (uintptr_t)bits & 3;
        int32_t word;
        int32_t mask;

        if (misalign != 0) {
            bit += misalign * 8;
            bits = (uint8_t *)((uintptr_t)bits & ~(uintptr_t)3);
        }
        word = bit >> 5;
        mask = 1 << (bit & 31);
        return (((uint32_t *)bits)[word] & mask) != 0;
    }
#endif

    lastCounterTick++;
    if (start != 0 && !SfProtectFired && start + 1 < (uint32_t)lastCounterTick) {
        if (SfProtectTimeoutHook)
            SfProtectTimeoutHook();
        SfProtectFired = 1;
        tc[34] = (uint32_t)EGSDeviceProtectReturn;
        tc[33] = SfProtectSavedRa;
    }
#ifdef SF_HANG_TICKS
    if (HANG == 0 && elapsed > SF_HANG_TICKS - 1) {
        rect = SfHangClearRect[0];
        if (elapsed == SF_HANG_TICKS) {
            ResetGraph(1);
            GsSwapDispBuff();
            ClearImage((void *)&rect, 20, 20, 40);
            DrawSync(0);
        } else if (elapsed < SF_HANG_TICKS + 2) {
            SetSprt(&SfHangDigitSprite);
            SfHangDigitSprite.clut = GetClut(768, 483);
            SfHangDigitSprite.x = -170;
            SfHangDigitSprite.y = 100;
            SetDrawMode(SfHangDrawMode, 0, 0, (uint16_t)GetTPage(1, 1, 832, 0), 0);
            DrawPrim(SfHangDrawMode);
            DrawSync(0);
            EmergencyPrintNum((uint8_t *)&SfHangDigitSprite, tc[34], 8);
            SfHangDigitSprite.x += 20;
            EmergencyPrintNum((uint8_t *)&SfHangDigitSprite, tc[33], 8);
            SfHangDigitSprite.x += 20;
            EmergencyPrintNum((uint8_t *)&SfHangDigitSprite, tc[31], 8);
            ResetGraph(1);
            GsSwapDispBuff();
        }
        EGSDeviceControllerPoll();
        EGSDeviceControllerRead(&pad, 0);
        if (sf_hang_button(pad + 4, 8) || sf_hang_button(pad + 4, 11)) {
            if (sf_hang_button(pad + 4, 11)) {
                tc[31] = 0x807FFFF8;
                tc[34] = (uint32_t)MainLoop;
                sfHangHaltState[0] = 2;
                sfHangSystemState[0] = 2;
            } else {
                uint32_t ra = tc[33];
                uint32_t pc = tc[34];

                tc[34] = (uint32_t)EGSEmergencyBreak;
                gEmergencyRA[0] = ra;
                tc[33] = pc;
            }
            HANG = 1;
        }
    }
#endif
    if (SfSystemTickEnable == 1)
        sfSystemTick++;
    cb = sf_counter_list;
    if (cb != NULL && sf_counter_lock != 1) {
        sf_counter_lock = 1;
        do {
            next = cb->next;
            if (cb->count == 1) {
                cb->count = cb->period;
                cb->fn();
            } else {
                cb->count--;
            }
            cb = next;
        } while (cb != NULL);
        sf_counter_lock = 0;
    }
#undef SF_HANG_TICKS
}
#endif


/* SF1 unit: device_counter */
#include "sf/recovered.h"

uint32_t EGSDeviceCounterInitSystemClock(void)
{
    sf_clock_opaque_word0 = 0;
    sf_clock_opaque_word1 = 0;
    sf_clock_opaque_byte8 = 0;
    sf_native_set_vsync(SF_CLOCK_SERVICE_WORD);
    return 0;
}

/* SF1 unit: egs_misc_b part 11 of 28 */
int32_t EGSDeviceCounterSetPeriodicCallback(void *callback, int32_t period, SfCounterCallback **handle)
{
    uint8_t lock = sf_counter_lock;
    SfCounterCallback *entry;

    if (callback == 0 || period == 0)
        return 1;
    sf_counter_lock = 1;
    entry = FindFreeCallback();
    if (entry == 0 || entry == (SfCounterCallback *)-1) {
        sf_counter_lock = lock;
        return 3;
    }
    entry->callback = callback;
    entry->period = period;
    entry->remain = period;
    entry->next = sf_counter_list;
    sf_counter_list = entry;
    *handle = entry;
    sf_counter_lock = lock;
    return 0;
}


/* SF1 unit: device_sdk_wrappers */
#include "sf/recovered.h"

int32_t EGSDeviceGraphicsGetDrawingEnvironment(uint32_t *output)
{
    *output = SF_DRAWENV_WORD;
    return 0;
}

uint32_t EGSDeviceCdInit(void)
{
    CdInit();
    sf_CdControl(14u, 128, 0);
    return 0;
}

