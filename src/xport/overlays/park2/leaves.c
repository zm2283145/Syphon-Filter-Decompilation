/* Authored PARK2 overlay grouping; original translation units/types unknown. */
#include "sf/overlay_park2.h"

/* Authored name; no prototype MAP counterpart. */
void sf_Park2InitState(void)
{
    sf_park2_byte_8012ADB0 = 1;
    sf_park2_word_8012ADBC = 2;
    sf_park2_word_8012ADC0 = 2;
}

/* Authored name; no prototype MAP counterpart. */
void sf_Park2BombDamaged(sint16 entity, sint16 id)
{
    if (id == sf_park2_word_80116AB0)
        ObjectBombDamagedCallback(entity);
}

/* Authored name; no prototype MAP counterpart. */
void sf_Park2MessageOnCode(sint32 object, sint16 code)
{
    (void)object;
    if (!sf_park2_byte_80116B24) {
        if (code == 0x13 || code == 0x10)
            Park2Routine_80091B9C(0, 0x6B, 0);
    }
}

void sf_BossCASInit(uint8 *object, sint32 mode)
{
    Park2InitState();
    if (*(uint8 **)(object + 0x10) == 0)
        CASInit(*(sint16 *)(object + 2), sf_park2_cas_data_80149154, sf_park2_cas_data_80129A90, 5);
    else
        CASReset(*(sint16 *)(object + 2));
    (*(uint8 **)(object + 0x10))[8] = 1;
    if (mode == 2)
        (*(uint8 **)(object + 0x10))[9] = 3;
    else if (mode == 1)
        (*(uint8 **)(object + 0x10))[9] = 2;
    else if (mode == 0)
        (*(uint8 **)(object + 0x10))[9] = 1;
    else if (mode == 4)
        (*(uint8 **)(object + 0x10))[9] = 4;
}

/* Authored name; no prototype MAP counterpart. */
sint32 sf_Park2BossAttackTimer(void)
{
    uint8 *boss = sf_park2_boss;
    uint8 *o = *(uint8 **)(boss + 0x1C);
    if (*(sint16 *)(*(uint8 **)(gObjPlayer + 0x18) + 8) > 0 && (*(sint32 *)(o + 0x20) & 0x100)) {
        if (o[0x41])
            return o[0x41] != 0;
        if (*(sint16 *)(*(uint8 **)(boss + 0x14) + 0x58) > 100) {
            o[0x41] = rand() & 0x1F;
            sub_8006BC98(0, 0x11, (sint32)(uintptr_t)sf_park2_boss, 0);
            sub_8006BC98(0, 0x12, (sint32)(uintptr_t)sf_park2_boss, 0);
        }
    } else if (o[0x41]) {
        o[0x41]--;
    }
    return o[0x41] != 0;
}

/* Authored name; no prototype MAP counterpart. */
void sf_Park2ObjectTrigger(sint16 id)
{
    sint16 cls;
    if (id == sf_park2_word_80116AB0) {
        if (!sf_park2_byte_80116B24)
            sub_8006C620(0x4D, 0, 1);
        return;
    }
    if (id == 0x29A)
        return;
    cls = SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(id)->definition_00)->class_00;
    if (cls == 0x2E) {
        if (!sf_park2_byte_80116B24) {
            sf_park2_byte_8014A404 = 1;
            Park2Routine_80091B9C(0, 0x6B, 0);
        }
        return;
    }
    if (cls != 0x3C)
        return;
    if (!sf_park2_byte_80116B24 && (uint8)SysSoundIsXAPlaying())
        sub_8006C7CC();
    SoundPlayRandomXAFromTable(sf_park2_data_80148DB8, sf_park2_boss);
    if (sf_park2_byte_80116B24)
        return;
    if (gObjectives) {
        if (!(*(sint32 *)(gObjectives + 0x18) & 1))
            LevelObjectiveAdd(0, -1);
        *(sint32 *)(gObjectives + 0x10) |= 1;
    }
    sub_80017698(0);
}
