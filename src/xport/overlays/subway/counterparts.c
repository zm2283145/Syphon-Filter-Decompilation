/* Guest twins of the SUBWAY.OVL counterpart routines in src/recovered/overlay_subway_counterparts.c. */
#include "sf/overlay_subway.h"

/* SUBWAY 0x80146C18; authored name; prototype func_80141648 (start the two texture animations once). */
void sf_SubwayStartTextureAnimations(void)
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
