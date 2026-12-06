/* Guest twins of the PARK.OVL counterpart routines in src/recovered/overlay_park_counterparts.c. */
#include "sf/overlay_park.h"

/* PARK 0x801469E8; authored name; prototype func_801413B8 (objectives-remaining message). */
void sf_ParkObjectivesRemaining(void)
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
