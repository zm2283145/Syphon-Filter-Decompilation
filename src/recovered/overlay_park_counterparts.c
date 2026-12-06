/* PARK.OVL routines reconstructed from the US retail overlay (load 0x80146630), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_park.h"

#ifdef SF_PS1_MATCHING
/* PARK 0x801469E8; authored name; prototype func_801413B8 (objectives-remaining message). */
void ParkObjectivesRemaining(void)
{
    extern uint8 ParkRemainingText[];
    extern uint32 ParkRemainingWord;
    extern uint32 gRemainingMsg;
    extern uint32 ParkRemainingFormatMany;
    extern uint32 ParkRemainingFormatLast;
    extern uint8 ParkRemainingTotal;
    extern uint8 ParkRemainingDone;
    extern void StringObjectiveObjectsRemaining2(void *text, uint32 first, uint32 second, uint32 format, uint32 third, uint32 fourth);

    StringObjectiveObjectsRemaining2(ParkRemainingText, ParkRemainingWord, gRemainingMsg,
                                     ParkRemainingDone != ParkRemainingTotal - 1 ? ParkRemainingFormatMany : ParkRemainingFormatLast,
                                     ParkRemainingDone, ParkRemainingTotal);
}

#else
typedef int sf_overlay_park_counterparts_ps1_only;
#endif
