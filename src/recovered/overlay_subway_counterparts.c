/* SUBWAY.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_subway.h"

#ifdef SF_PS1_MATCHING
/* SUBWAY 0x80146C18; authored name; prototype func_80141648 (start the two texture animations once). */
void SubwayStartTextureAnimations(void)
{
    extern SfTextureAnimation *SubwayTextureAnimA;
    extern SfTextureAnimation *SubwayTextureAnimB;
    extern uint8 SubwayTextureAnimAStarted;
    extern uint8 SubwayTextureAnimBStarted;

    if (!SubwayTextureAnimAStarted) {
        EGSDisplayStartTextureAnimation(SubwayTextureAnimA);
        SubwayTextureAnimAStarted = 1;
    }
    if (!SubwayTextureAnimBStarted) {
        EGSDisplayStartTextureAnimation(SubwayTextureAnimB);
        SubwayTextureAnimBStarted = 1;
    }
}

#else
typedef int sf_overlay_subway_counterparts_ps1_only;
#endif
