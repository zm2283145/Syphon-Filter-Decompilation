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

/* Authored name; no prototype MAP counterpart. */
sint32 sf_Subway2BombDisarm(sint16 index)
{
    uint8 *object;
    sint32 link;
    sint32 found;
    uint16 handle;
    if (index != 0x29A) {
        if (SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00 == 0x7B) {
            link = *(sint32 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x30);
            if (link != -1) {
                found = ObjectInvisibleMatchToRefID(link, 0x5D);
                if (found != link) {
                    object = (uint8 *)SF_LEVEL_INVISIBLE_OBJECT((sint16)found);
                    if ((*(uint16 *)(object + 0x24) & 0x20) || !sf_subway2_byte_801478CC)
                        sub_8006C620(0x76, 0, 1);
                }
            }
            handle = (uint16)TextStatusMessage(sf_subway2_word_80147884, 0);
            if (handle != 0xFFFF)
                sub_800861AC(handle, 1);
            sf_subway2_byte_801478C8 = 1;
            return 1;
        }
    }
    return 3;
}

/* Authored name; no prototype MAP counterpart. */
void sf_Subway2BombPickup(sint16 index)
{
    sint32 cls;
    uint8 *flags;
    if (index != 0x29A)
        cls = SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00;
    else
        cls = 0x29A;
    if (cls == 0x57) {
        flags = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(sf_subway2_half_801478B8) + 0x34);
        *flags &= 0xEF;
        WeaponAdd(0x18, 1);
        TextStatusMessage(sf_subway2_word_80147874, 0);
        sub_8006C620(0x7B, 0, 1);
        LevelObjectiveComplete(0);
    } else if (cls == 0x58) {
        if (gObjectives && (*(sint32 *)(gObjectives + 0x10) & 1)) {
            sub_800453A4(0x18);
            sf_subway2_byte_801478C0 = 1;
            InterfaceStartCountdown(5, 0, SF_SUBWAY2_FUNC_80146930);
        }
    }
}

/* Authored name; no prototype MAP counterpart. */
void sf_Subway2ObjectHit(sint16 index, sint16 other)
{
    uint8 *flags;
    sint16 cls;
    flags = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x34);
    if (index != 0x29A)
        cls = SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(index)->definition_00)->class_00;
    else
        cls = 0x29A;
    if (cls == 0x35) {
        if (!sf_subway2_byte_80116960)
            sub_80066B08(index, other, *(sint16 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x30), 0, 1);
    } else if (cls == 0x2E) {
        if (!(flags[1] & 0x80))
            ObjectBombDeath(1, 0x6B, 0);
    } else if (cls == 0x58) {
        if ((flags[0] & 0x20) && sf_subway2_byte_801478C0)
            sf_subway2_func_80146930();
    }
}
