#include "sf/recovered.h"

/* Retail MAIN display/device/memory setters and getters above 0x80088000 (main-b batch 12).
 * Several were located by compiling the matched SF2 sources with the SF1 toolchain and
 * searching SF1 retail (relocation-masked); all are written against SF1's own globals.
 * Names: SIPHON.MAP (functions; gCollideXZ, gFineCollideXZ, gFogInfo, gFrameRate,
 * gTerrainFog, gFlashEffect, gFlashIntensity, gCallbackArray, gSectorsCollidedArray,
 * gStaticChunkCurrent). gCollideY is the SF2 SYPHON.MAP name; gEGSDebugFlag and
 * gCallbacksInitialized are authored (statics without a map name). */

void EGSDisplaySetCollideXZ(int32_t collide, int32_t fine)
{
    gCollideXZ = collide;
    gFineCollideXZ = fine;
}

void EGSDisplaySetCollideY(int16_t collide)
{
    gCollideY = collide;
}

void EGSDisplayRegisterFogScrim(int32_t info)
{
    gFogInfo = info;
    gFrameRate = 1;
}

void EGSDisplaySetFrameRate(int32_t rate)
{
    gFrameRate = (uint8_t)rate;
}

void EGSDisplaySetTerrainFog(int32_t first, int32_t second)
{
    gTerrainFog = (second << 16) + (int16_t)first;
}

int32_t EGSDisplaySetFogDepth(uint8_t *display, int16_t start, int32_t depth)
{
    *(int16_t *)(display + 228) = start;
    *(int32_t *)(display + 232) = depth;
    return 0;
}

int32_t EGSDisplaySetAmbient(uint8_t *display, uint8_t red, uint8_t green, uint8_t blue)
{
    display[224] = red;
    display[225] = green;
    display[226] = blue;
    return 0;
}

int32_t EGSDebugInit(int32_t flag)
{
    gEGSDebugFlag = (uint8_t)flag;
    return 0;
}

void EGSDisplaySetFlashTime(int32_t time)
{
    gFlashEffect = time;
    gFlashIntensity[0] = 120;
}

void EGSDisplayFlashEffect(int32_t time, int32_t intensity)
{
    gFlashEffect = time;
    gFlashIntensity[0] = intensity;
}

void EGSDisplayRedFlashEffect(void)
{
}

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

void EGSMemSetHeap(uint32_t address)
{
    gStaticChunkCurrent = address;
}

uint32_t EGSMemGetHeap(void)
{
    return gStaticChunkCurrent;
}

void EGSDisplayRegisterSectorFaceCollisionArray(void *array)
{
    gSectorsCollidedArray = array;
}

int32_t EGSDeviceGraphicsSetColorMode(int32_t mode)
{
    return EGSDeviceGraphicsReInit(SfScreenWidth, SfScreenHeight, mode);
}

int32_t EGSDeviceGraphicsGetColorMode(int32_t *mode)
{
    *mode = SfGraphicsColorMode;
    return 0;
}

/* SoundRegisterVABCompleteCallback / SetXACallbackFunction (SIPHON.MAP): store a callback and its two data words
 * (prototype globals gVABDoneCallback/Data_1/Data_2 and gUserXACallback/Frame/Data). */
void SoundRegisterVABCompleteCallback(void *callback, int32_t data_1, int32_t data_2)
{
    gVABDoneCallback = callback;
    gVABDoneCallbackData_1 = data_1;
    gVABDoneCallbackData_2 = data_2;
}

void SetXACallbackFunction(void *callback, int32_t frame, int32_t data)
{
    gUserXACallback = callback;
    gUserXACallbackFrame = frame;
    gUserXACallbackData = data;
}

/* EGSDisplayDeleteAllSprites / EGSDisplaySetFlashlightFrame / EGSMemDumpHeap (SIPHON.MAP): empty in the retail build. */
int32_t EGSDisplayDeleteAllSprites(void)
{
    return 0;
}

void EGSDisplaySetFlashlightFrame(void *frame)
{
    (void)frame;
}

void EGSMemDumpHeap(void)
{
}

/* EGSFileSetErrorCallback (SIPHON.MAP): install the file error callback that fileCallErrorCallback invokes. */
int32_t EGSFileSetErrorCallback(void (*callback)(int32_t error))
{
    SfFileCallback = callback;
    return 0;
}

/* Both routines pass s/egsmem.c to EGSDebugAssert. Names and heap cursor symbols are in SIPHON.MAP. */
void EGSMemFree(uint32_t address)
{
    extern const char SfEgsmemSourceFile[];
    if (!gStaticChunkCurrent)
        EGSDebugAssert(1, 0, SfEgsmemSourceFile, 108);
    gStaticChunkCurrent = address;
}

void EGSMemRegisterVariableOverlayEnd(uint32_t address)
{
    extern uint32_t gStaticChunk;
    extern const char SfEgsmemSourceFile[];
    if (address & 3)
        EGSDebugAssert(1, 0, SfEgsmemSourceFile, 71);
    gStaticChunk = address;
}
