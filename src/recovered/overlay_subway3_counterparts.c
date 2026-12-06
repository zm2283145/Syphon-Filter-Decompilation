/* SUBWAY3.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_subway3.h"

#ifdef SF_PS1_MATCHING
/* SUBWAY3 0x80146948; authored name; retail-only bank, counterpart of SUBWAY prototype func_80141720 (flashlight and train state init). */
void Subway3FlashlightInit(sint32 nearValue, sint32 farValue, sint32 a, sint32 b, sint32 c)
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

#else
typedef int sf_overlay_subway3_counterparts_ps1_only;
#endif
