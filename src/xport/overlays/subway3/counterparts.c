/* Guest twins of the SUBWAY3.OVL counterpart routines in src/recovered/overlay_subway3_counterparts.c. */
#include "sf/overlay_subway3.h"

/* SUBWAY3 0x80146948; authored name; retail-only bank, counterpart of SUBWAY prototype func_80141720 (flashlight and train state init). */
void sf_Subway3FlashlightInit(sint32 nearValue, sint32 farValue, sint32 a, sint32 b, sint32 c)
{
    struct SfS3Path { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 nearTrain : 1; uint8 shaking : 1; };
    extern uint32 Subway3Flashlight[];
    extern sint32 Subway3FlashlightWord;
    extern sint32 Subway3FlashlightNear;
    extern sint32 Subway3FlashlightFar;
    extern struct SfS3Path Subway3FlashlightPath[];

    EGSDisplayFlashlightInit((uint32_t)Subway3Flashlight);
    EGSDisplayFlashlightParams((uint32_t)Subway3Flashlight, a, b, c);
    Subway3FlashlightWord = 0x28;
    Subway3FlashlightNear = nearValue;
    Subway3FlashlightFar = farValue;
    Subway3FlashlightPath->count = 0;
    Subway3FlashlightPath->stopped = 0;
}
