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

/* Authored name; no prototype MAP counterpart. */
void sf_Subway2StopChannels(void)
{
    sub_8006BE10(0, 7);
    sub_8006BE10(0, 0xD);
}

/* Authored name; no prototype MAP counterpart. */
void sf_Subway2StartGenerators(void)
{
    sub_8006BC98(0, 7, 0, 0);
    sub_8006BC98(0, 0xD, 0, 0);
}

/* Authored name; no prototype MAP counterpart. */
void sf_Subway2BombDamaged(sint16 entity, sint16 id)
{
    if (id == sf_subway2_word_80116AB0) {
        sub_80066A74(entity, id);
        sf_subway2_ObjectBombDamagedCallback(entity, id);
    }
}

/* Authored name; no prototype MAP counterpart. */
sint32 sf_Subway2SelectMessage(sint16 id, sint16 code)
{
    if (code == 3) {
        if (id != 0x29A && SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(id)->definition_00)->class_00 == 0x57)
            return sf_subway2_word_8010DE88;
        return sf_subway2_word_8014787C;
    }
    if (code == 4)
        return sf_subway2_word_80147880;
    return 0;
}
