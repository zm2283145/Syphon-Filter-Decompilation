/* Authored CHOPPER overlay grouping; original translation units/types unknown. */
#include "sf/overlay_chopper.h"

/* Called before their definitions (the header declares them only outside prototype builds). */
void ChopperTimerTick(void);
void ChopperResumeState(void);

/* Authored name; no prototype MAP counterpart. */
sint32 ChopperGetWord(void)
{
    return sf_chopper_word_8014AF78;
}

/* Authored name; no prototype MAP counterpart. */
void ChopperStopChannel13(void)
{
    if (sf_chopper_channel_state == 0x13) {
        sf_chopper_channel_state = -1;
        sub_8006BE10(0, 0x13);
    }
}

/* Authored name; no prototype MAP counterpart. */
void ChopperStartGenerator13(void)
{
    if (sf_chopper_channel_state != 0x13) {
        sf_chopper_channel_state = 0x13;
        sub_8006BC98(0, 0x13, 0, 0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void ChopperStopChannels(void)
{
    sub_8006BE10(0, 0x12);
    ChopperStopChannel13();
}

/* Authored name; no prototype MAP counterpart. */
void ChopperStopAll(void)
{
    ChopperStopChannels();
}

/* Authored name; no prototype MAP counterpart. */
void ChopperPostMessage(void)
{
    sint32 id = *(sint16 *)(sf_chopper_object + 2);
    SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
}

/* Authored name; no prototype MAP counterpart. */
void ChopperSetObjectFlags(void)
{
    sf_chopper_object[0x23] |= 2;
    sf_chopper_object[0x23] &= ~1;
    sub_80073DF8(sf_chopper_object);
}

/* Authored name; no prototype MAP counterpart. */
uint8 ChopperCheckGenerator(sint32 index)
{
    uint32 generator = *(uint32 *)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x30);
    sint32 r;
    NPCEnableGenerator(generator);
    r = NPCCheckGenerators();
    NPCDisableGenerator(generator);
    return (uint8)r;
}

/* Authored name; no prototype MAP counterpart. */
sint32 ChopperDamageObject(sint16 index)
{
    sint32 hp = *(sint16 *)(*(uint8 **)(*(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(index) + 0x34) + 0x18) + 8);
    if (hp > 0)
        sub_80069CB0(-1, sf_chopper_half_80116AB0, index, hp, 0xF);
    return 0;
}

/* Authored name; no prototype MAP counterpart. */
void ChopperStartTimer(void)
{
    uint16 message;
    SysExeTickQueueTimer((void *)ChopperTimerTick, 0, 0);
    sf_chopper_byte_8014AFDA = 0;
    if (sf_chopper_status_text != sf_chopper_text_8014AF5C) {
        sf_chopper_status_text = sf_chopper_text_8014AF5C;
        message = (uint16)TextStatusMessage(sf_chopper_word_801162E4, 0);
        if (message != 0xFFFF)
            sub_800861AC(message, 1);
    }
    ChopperResumeState();
}

/* Authored name; no prototype MAP counterpart. */
void ChopperSpawnEffect(void)
{
    uint32 n;
    if (sf_chopper_byte_8014AFCD && (sf_chopper_flags_80116A88 & 4) && (n = *(uint32 *)(sf_chopper_object + 4)) != 0) {
        if (n < 3)
            sub_8004FB1C(-1, sf_chopper_data_8014BC00, sf_chopper_data_8010B780, 0x1000, 1);
        else
            sub_8004F6DC(-1, sf_chopper_data_8014BC00, sf_chopper_data_8010B780, 0x1000, 0);
    }
}

/* Authored name; no prototype MAP counterpart. */
void ChopperTimerTick(void)
{
    uint16 message;
    if ((uint8)SysSoundIsXAPlaying()) {
        SysExeTickQueueTimer((void *)ChopperTimerTick, 0x14, 0);
        return;
    }
    SysExeTickQueueTimer((void *)ChopperStartTimer, 0, 0);
    sf_chopper_byte_8014AFDA = 0;
    if (sf_chopper_status_text != sf_chopper_text_8014AF5C) {
        sf_chopper_status_text = sf_chopper_text_8014AF5C;
        message = (uint16)TextStatusMessage(sf_chopper_word_801162E4, 0);
        if (message != 0xFFFF)
            sub_800861AC(message, 1);
    }
    ChopperResumeState();
}

/* Authored name; no prototype MAP counterpart. */
void ChopperResumeState(void)
{
    if (gObjectives && (*(sint32 *)(gObjectives + 0x10) & 1)) {
        ChopperRoutine_80146BBC();
        sub_8006BC98(0, 0x12, 0, 0);
    } else {
        EGSDisplayFlashlightOff(sf_chopper_light_8014BA84);
    }
    sf_chopper_object[0x23] &= ~2;
    sf_chopper_object[0x23] |= 1;
    sub_80073CD8(sf_chopper_object, 1, 0, 0);
    SysExeTickQueueTimer((void *)ChopperPostMessage, 1, 0);
}

/* Authored name; no prototype MAP counterpart. */
void ChopperDestroyObjective(sint16 id)
{
    uint8 *flags;
    if (id == 0x29A)
        return;
    if (SF_LEVEL_INVISIBLE_MODEL(SF_LEVEL_INVISIBLE_OBJECT(id)->definition_00)->class_00 != 4)
        return;
    flags = *(uint8 **)((uint8 *)SF_LEVEL_INVISIBLE_OBJECT(id) + 0x34);
    if (gObjectives && (*(sint32 *)(gObjectives + 0x10) & 1))
        return;
    *flags |= 0x20;
    sub_8006C620(0x25, 0, 1);
    SysExeTickQueueTimer((void *)ChopperStartTimer, 0x1CC, 0);
    SysExeTickQueueTimer((void *)ChopperTimerTick, 0x14, 0);
    sf_chopper_byte_8014AFDA = 1;
    if (gObjectives) {
        if (!(*(sint32 *)(gObjectives + 0x18) & 1))
            sub_80017ED8(0, -1);
        *(sint32 *)(gObjectives + 0x10) |= 1;
    }
    sub_80017ED8(1, -1);
    LevelObjectiveComplete(0);
}

/* Authored name; no prototype MAP counterpart. */
void ChopperAimAtPoint(SfChopperVec12 *point)
{
    sub_80048108(sf_chopper_object, point, 0);
    sf_chopper_aim.x = point->x - sf_chopper_origin.x;
    sf_chopper_aim.y = point->y - sf_chopper_origin.y;
    sf_chopper_aim.z = point->z - sf_chopper_origin.z;
    sub_800C720C(&sf_chopper_aim, &sf_chopper_aim);
}

/* Authored name; no prototype MAP counterpart. */
void ChopperFireGun(void)
{
    uint8 *model;
    void *sprite;
    if (sf_chopper_byte_8014AFDB && (uint8)GameSysIsTime(sf_chopper_timer_8014B9FC[0], (sf_chopper_word_8010C658 >> 26) & 0x1F)) {
        sf_chopper_timer_8014B9FC[0] = sf_chopper_flags_80116A88;
        sub_800CCC08(*(sint32 *)(sf_chopper_object + 8), 3);
        model = *(uint8 **)(sf_chopper_object + 0x14);
        if (*(sint16 *)(model + 0x5A) >= 0) {
            sub_80069CB0(*(sint16 *)(sf_chopper_object + 2), *(sint16 *)(sf_chopper_object + 2),
                         *(sint16 *)(*(uint8 **)(sf_chopper_object + 0x14) + 0x5A), sf_chopper_half_8014AFDC,
                         (sint16)sub_80046A3C(0x16));
        } else {
            sint32 id = *(sint16 *)(sf_chopper_object + 2);
            uint8 *from = model + 0x64;
            uint8 *to = model + 0x84;
            sint32 kind = 9;
            sprite = (void *)BulletTextureGet(kind);
            if (sprite)
                EGSDisplayRegisterDamage(from, to, &sf_chopper_aim, sprite, 0);
            DamageTerrain(id, from, to, &sf_chopper_aim, kind);
        }
        sub_8006BC98(1, 9, 0, 0);
    }
}
