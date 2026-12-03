/* Authored SUBWAY2 overlay grouping; original translation units/types unknown. */
#include "sf/overlay_subway2.h"

/* Authored name; no prototype MAP counterpart. */
sint32 sf_Subway2GetWord(void)
{
    return sf_subway2_word_80147878;
}

/* Authored name; no prototype MAP counterpart. */
void sf_Subway2CompleteObjective(void)
{
    sf_subway2_byte_801478C4 = 0;
    LevelObjectiveComplete(1);
}
