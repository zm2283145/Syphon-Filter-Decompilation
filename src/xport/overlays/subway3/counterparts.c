/* Guest twins of the SUBWAY3.OVL counterpart routines in src/recovered/overlay_subway3_counterparts.c. */
#include "sf/overlay_subway3.h"

/* SUBWAY3 0x80146948; authored name; retail-only bank, counterpart of SUBWAY prototype func_80141720 (flashlight and train state init). */
void sf_Subway3FlashlightInit(sint32 nearValue, sint32 farValue, sint32 a, sint32 b, sint32 c)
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

/* SUBWAY3 0x801469F8; authored name; retail-only bank, counterpart of the SUBWAY routine at prototype label AnimateMemCardScreen (registers a train). The host guest updates the same guest RAM. */
void sf_Subway3RegisterTrain(uint32 object)
{
#ifdef SF_PS1_MATCHING
    struct SfS3Path { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 nearTrain : 1; uint8 shaking : 1; };
    struct SfSwVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfSwFrame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfSwAnim { uint8 opaque00[12]; struct SfSwFrame *frame_0c; };
    struct SfSwRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; uint8 opaque04[4]; struct SfSwAnim *anim_08;
                         uint8 opaque0c[22]; uint8 npcState_22; uint8 flags_23; };
    struct SfSwObject { uint8 opaque00[48]; sint16 ref_30; uint8 opaque32[2]; struct SfSwRuntime *gobj_34; uint8 opaque38[20]; };
    extern sint32 sf_subway3_gLevelGameObjCount_80116A5C;
    extern struct SfSwVec sf_subway3_car_pos_80148B84[2][5];
    extern uint16 sf_subway3_car_ids_80148CB4[2][5];
    extern uint16 sf_subway3_train_ids_80148CC8[2];
    extern uint8 sf_subway3_car_counts_80148CCC[2];
    extern struct SfS3Path Subway3FlashlightPath[];
    struct SfSwRuntime *rt = (struct SfSwRuntime *)object;
    struct SfSwRuntime *other;
    struct SfSwObject *info;
    int n;
    int i;
    sint16 ref;
    uint8 found;

    n = 0;
    Subway3FlashlightPath->current = 0;
    sf_subway3_train_ids_80148CC8[Subway3FlashlightPath->count] = rt->id_02;
    rt->flags_01 = Subway3FlashlightPath->count;
    do {
        sf_subway3_car_ids_80148CB4[Subway3FlashlightPath->count][n] = rt->id_02;
        (*(sf_subway3_car_pos_80148B84[0] + Subway3FlashlightPath->count * 5 + n)).vx = rt->anim_08->frame_0c->x_14;
        found = 0;
        (*(sf_subway3_car_pos_80148B84[0] + Subway3FlashlightPath->count * 5 + n)).vy = rt->anim_08->frame_0c->y_18;
        (*(sf_subway3_car_pos_80148B84[0] + Subway3FlashlightPath->count * 5 + n)).vz = rt->anim_08->frame_0c->z_1c;
        (*(sf_subway3_car_pos_80148B84[0] + Subway3FlashlightPath->count * 5 + n)).vy = -(*(sf_subway3_car_pos_80148B84[0] + Subway3FlashlightPath->count * 5 + n)).vy;
        info = (struct SfSwObject *)gameObjectsInfo;
        for (i = 0; i < sf_subway3_gLevelGameObjCount_80116A5C; i++, info++) {
            other = info->gobj_34;
            if (other != 0 && other->npcState_22 == 7) {
                ref = ((struct SfSwObject *)gameObjectsInfo)[other->id_02].ref_30;
                if (ref != -1 && ((struct SfSwObject *)gameObjectsInfo)[ref].gobj_34 == rt) {
                    rt = other;
                    found = 1;
                    rt->flags_01 = Subway3FlashlightPath->count;
                    break;
                }
            }
        }
        n++;
    } while (found);
    sf_subway3_car_counts_80148CCC[Subway3FlashlightPath->count] = n;
    Subway3FlashlightPath->count++;
#else
    /* Host build: the same registration on guest RAM (train bits at 0x80148CD0: count 0-1, current 2-3;
     * head ids 0x80148CC8, car ids 0x80148CB4 [2][5], car positions 0x80148B84 [2][5] x 16 bytes,
     * car counts 0x80148CCC; 0x4C-byte gameObjectsInfo records, runtime at +0x34, link at +0x30). */
    uint8 *flags = SF_DRAFT_PTR(uint8, 0x80148CD0u);
    uint32 rt = object;
    uint32 objects;
    uint32 info;
    uint32 other;
    uint32 frame;
    uint32 pos;
    uint32 count;
    sint32 total;
    sint16 ref;
    int n = 0;
    int i;
    uint8 found;

    *flags = (uint8)(*flags & 0xF3u);
    count = *flags & 3u;
    SF_DRAFT_PTR(uint16, 0x80148CC8u)[count] = *SF_DRAFT_PTR(uint16, rt + 2u);
    *SF_DRAFT_PTR(uint8, rt + 1u) = (uint8)count;
    do {
        SF_DRAFT_PTR(uint16, 0x80148CB4u)[count * 5u + (uint32)n] = *SF_DRAFT_PTR(uint16, rt + 2u);
        frame = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, rt + 8u) + 0xCu);
        pos = 0x80148B84u + (count * 5u + (uint32)n) * 16u;
        *SF_DRAFT_PTR(sint32, pos) = *SF_DRAFT_PTR(sint32, frame + 0x14u);
        *SF_DRAFT_PTR(sint32, pos + 4u) = -*SF_DRAFT_PTR(sint32, frame + 0x18u);
        *SF_DRAFT_PTR(sint32, pos + 8u) = *SF_DRAFT_PTR(sint32, frame + 0x1Cu);
        found = 0;
        objects = *SF_DRAFT_PTR(uint32, 0x80115CCCu);
        total = *SF_DRAFT_PTR(sint32, 0x80116A5Cu);
        for (i = 0, info = objects; i < total; i++, info += 0x4Cu) {
            other = *SF_DRAFT_PTR(uint32, info + 0x34u);
            if (other != 0 && *SF_DRAFT_PTR(uint8, other + 0x22u) == 7) {
                ref = *SF_DRAFT_PTR(sint16, objects + (uint32)(sint32)*SF_DRAFT_PTR(sint16, other + 2u) * 0x4Cu + 0x30u);
                if (ref != -1 && *SF_DRAFT_PTR(uint32, objects + (uint32)(sint32)ref * 0x4Cu + 0x34u) == rt) {
                    rt = other;
                    found = 1;
                    *SF_DRAFT_PTR(uint8, rt + 1u) = (uint8)count;
                    break;
                }
            }
        }
        n++;
    } while (found);
    SF_DRAFT_PTR(uint8, 0x80148CCCu)[count] = (uint8)n;
    *flags = (uint8)((*flags & 0xFCu) | ((count + 1u) & 3u));
#endif
}

/* SUBWAY3 0x80146C50; authored name; counterpart of SUBWAY prototype func_80141C44 (nearest moving car of a train to an object). */
void *sf_Subway3NearestCar(sint32 train, void *object)
{
    struct SfS3Vec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfS3Move { struct SfS3Vec pos_00; };
    struct SfS3Frame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfS3Anim { uint8 opaque00[12]; struct SfS3Frame *frame_0c; };
    struct SfS3Runtime { uint8 flags_00; uint8 opaque01[7]; struct SfS3Anim *anim_08; struct SfS3Move *move_0c; };
    struct SfS3Object { uint8 opaque00[52]; struct SfS3Runtime *gobj_34; uint8 opaque38[20]; };
    extern uint16 sf_subway3_car_ids_80148CB4[2][5];
    extern uint8 sf_subway3_car_counts_80148CCC[2];
    extern sint32 sf_subway3_GameSysFuzzyMathXZDistance(struct SfS3Vec *a, struct SfS3Vec *b);
    struct SfS3Runtime *obj = (struct SfS3Runtime *)object;
    struct SfS3Vec pos;
    struct SfS3Vec carPos;
    struct SfS3Runtime *car;
    struct SfS3Runtime *best;
    sint32 bestDist;
    sint32 dist;
    int i;
    uint8 count;

    bestDist = 0x7FFFFFFF;
    best = 0;
    count = sf_subway3_car_counts_80148CCC[train];
    pos = obj->move_0c->pos_00;
    for (i = 0; i < count; i++) {
        car = ((struct SfS3Object *)gameObjectsInfo)[sf_subway3_car_ids_80148CB4[train][i]].gobj_34;
        if (car->flags_00 & 0x40) {
            carPos.vx = car->anim_08->frame_0c->x_14;
            carPos.vy = car->anim_08->frame_0c->y_18;
            carPos.vz = car->anim_08->frame_0c->z_1c;
            carPos.vy = -carPos.vy;
            dist = sf_subway3_GameSysFuzzyMathXZDistance(&pos, &carPos);
            if (dist < bestDist) {
                bestDist = dist;
                best = car;
            }
        }
    }
    return best;
}

/* SUBWAY3 0x80146DC4; authored name; counterpart of SUBWAY prototype func_80141DB8 (train flags of the head car vertically nearest the player). The host guest reads the same guest RAM. */
uint8 sf_Subway3NearestTrainFlags(void)
{
#ifdef SF_PS1_MATCHING
    struct SfS3Path { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 nearTrain : 1; uint8 shaking : 1; };
    struct SfSwVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfSwMove { struct SfSwVec pos_00; };
    struct SfSwFrame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfSwAnim { uint8 opaque00[12]; struct SfSwFrame *frame_0c; };
    struct SfSwTrain { uint8 flags_00; uint8 flags_01; uint8 opaque02[6]; struct SfSwAnim *anim_08; };
    struct SfSwPlayer { uint8 opaque00[12]; struct SfSwMove *move_0c; };
    struct SfSwObject { uint8 opaque00[52]; struct SfSwTrain *gobj_34; uint8 opaque38[20]; };
    extern struct SfSwPlayer *sf_subway3_gObjPlayer_80116B9C;
    extern uint16 sf_subway3_train_ids_80148CC8[2];
    extern struct SfS3Path Subway3FlashlightPath[];
    struct SfSwVec pos;
    struct SfSwVec heads[2];
    struct SfSwTrain *head;
    struct SfSwTrain *best;
    sint32 bestDist;
    sint32 dist;
    int i;

    bestDist = 0x7FFFFFFF;
    i = 0;
    best = 0;
    pos = sf_subway3_gObjPlayer_80116B9C->move_0c->pos_00;
    for (; i < Subway3FlashlightPath->count; i++) {
        head = ((struct SfSwObject *)gameObjectsInfo)[sf_subway3_train_ids_80148CC8[i]].gobj_34;
        (heads + i)->vx = head->anim_08->frame_0c->x_14;
        (heads + i)->vy = head->anim_08->frame_0c->y_18;
        (heads + i)->vz = head->anim_08->frame_0c->z_1c;
        (heads + i)->vy = -(heads + i)->vy;
        dist = pos.vy - heads[i].vy;
        if (dist < 0) {
            dist = -dist;
        }
        if (dist < bestDist) {
            bestDist = dist;
            best = head;
        }
    }
    return best->flags_01;
#else
    /* Host build: the same search on guest RAM (gObjPlayer 0x80116B9C, train head ids 0x80148CC8,
     * train count bits 0-1 of 0x80148CD0, 0x4C-byte gameObjectsInfo records, runtime at +0x34). */
    uint32 objects = *SF_DRAFT_PTR(uint32, 0x80115CCCu);
    uint32 player = *SF_DRAFT_PTR(uint32, 0x80116B9Cu);
    sint32 posY = *SF_DRAFT_PTR(sint32, *SF_DRAFT_PTR(uint32, player + 0xCu) + 4u);
    uint32 best = 0;
    sint32 bestDist = 0x7FFFFFFF;
    sint32 dist;
    uint32 head;
    int i;

    for (i = 0; i < (*SF_DRAFT_PTR(uint8, 0x80148CD0u) & 3); i++) {
        head = *SF_DRAFT_PTR(uint32, objects + (uint32)SF_DRAFT_PTR(uint16, 0x80148CC8u)[i] * 0x4Cu + 0x34u);
        dist = posY + *SF_DRAFT_PTR(sint32, *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, head + 8u) + 0xCu) + 0x18u);
        if (dist < 0) {
            dist = -dist;
        }
        if (dist < bestDist) {
            bestDist = dist;
            best = head;
        }
    }
    return *SF_DRAFT_PTR(uint8, best + 1u);
#endif
}

/* SUBWAY3 0x80147800; authored name; counterpart of SUBWAY prototype func_80143740 (restore car speeds and re-place the cars behind the head; retail speed at +0x180). */
void sf_Subway3TrainRestart(sint32 train)
{
    struct SfS3Vec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfS3Move { uint8 opaque00[384]; sint32 speed_180; };
    struct SfS3Frame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfS3Anim { uint8 opaque00[12]; struct SfS3Frame *frame_0c; };
    struct SfS3Runtime { uint8 flags_00; uint8 opaque01[3]; sint32 speed_04; struct SfS3Anim *anim_08; struct SfS3Move *move_0c; };
    struct SfS3Object { uint8 opaque00[52]; struct SfS3Runtime *gobj_34; uint8 opaque38[20]; };
    extern struct SfS3Vec sf_subway3_car_pos_80148B84[2][5];
    extern uint16 sf_subway3_car_ids_80148CB4[2][5];
    extern uint8 sf_subway3_car_counts_80148CCC[2];
    extern void sf_subway3_EGSFrameSetPosition(void *frame, sint32 mode, struct SfS3Vec *pos);
    struct SfS3Vec head;
    struct SfS3Vec pos;
    struct SfS3Runtime *car;
    int i;

    for (i = 0; i < sf_subway3_car_counts_80148CCC[train]; i++) {
        car = ((struct SfS3Object *)gameObjectsInfo)[sf_subway3_car_ids_80148CB4[train][i]].gobj_34;
        car->move_0c->speed_180 = car->speed_04;
        if (i != 0) {
            pos.vx = head.vx - sf_subway3_car_pos_80148B84[train][0].vx + sf_subway3_car_pos_80148B84[train][i].vx;
            pos.vy = head.vy;
            pos.vz = head.vz - sf_subway3_car_pos_80148B84[train][0].vz + sf_subway3_car_pos_80148B84[train][i].vz;
            sf_subway3_EGSFrameSetPosition(car->anim_08->frame_0c, 0, &pos);
        } else {
            head.vx = car->anim_08->frame_0c->x_14;
            head.vy = car->anim_08->frame_0c->y_18;
            head.vz = car->anim_08->frame_0c->z_1c;
            head.vy = -head.vy;
        }
    }
}

/* SUBWAY3 0x801479AC; authored name; counterpart of SUBWAY prototype func_801438EC (set the cars slow/fast; retail speed at +0x180). The host guest writes the same guest RAM. */
void sf_Subway3TrainSetSpeed(sint32 train, uint8 fast)
{
#ifdef SF_PS1_MATCHING
    struct SfS3Move { uint8 opaque00[384]; sint32 speed_180; };
    struct SfS3Runtime { uint8 opaque00[12]; struct SfS3Move *move_0c; };
    struct SfS3Object { uint8 opaque00[52]; struct SfS3Runtime *gobj_34; uint8 opaque38[20]; };
    extern uint16 sf_subway3_car_ids_80148CB4[2][5];
    extern uint8 sf_subway3_car_counts_80148CCC[2];
    struct SfS3Move *move;
    int i;

    for (i = 0; i < sf_subway3_car_counts_80148CCC[train]; i++) {
        move = ((struct SfS3Object *)gameObjectsInfo)[sf_subway3_car_ids_80148CB4[train][i]].gobj_34->move_0c;
        if (!fast) {
            move->speed_180 = 0x1388;
        } else {
            move->speed_180 = 0x1D4C;
        }
    }
#else
    /* Host build: the same speed update on guest RAM (car counts 0x80148CCC, car ids 0x80148CB4 [2][5],
     * 0x4C-byte gameObjectsInfo records, runtime at +0x34, movement at runtime +0xC, speed at +0x180). */
    uint32 objects;
    uint32 move;
    int i;

    for (i = 0; i < SF_DRAFT_PTR(uint8, 0x80148CCCu)[train]; i++) {
        objects = *SF_DRAFT_PTR(uint32, 0x80115CCCu);
        move = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, objects + (uint32)SF_DRAFT_PTR(uint16, 0x80148CB4u)[train * 5 + i] * 0x4Cu + 0x34u) + 0xCu);
        *SF_DRAFT_PTR(sint32, move + 0x180u) = !fast ? 0x1388 : 0x1D4C;
    }
#endif
}

/* SUBWAY3 0x80147C48; authored name; counterpart of SUBWAY prototype func_80143B64 (stop shake/sound and put the cars back at their start positions). */
void sf_Subway3TrainReset(sint32 train)
{
    struct SfS3Path { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 nearTrain : 1; uint8 shaking : 1; };
    struct SfS3Vec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfS3Anim { uint8 opaque00[12]; void *frame_0c; };
    struct SfS3Runtime { uint8 flags_00; uint8 opaque01[7]; struct SfS3Anim *anim_08; uint8 opaque0c[23]; uint8 flags_23; };
    struct SfS3Object { uint8 opaque00[52]; struct SfS3Runtime *gobj_34; uint8 opaque38[20]; };
    extern struct SfS3Vec sf_subway3_car_pos_80148B84[2][5];
    extern uint8 sf_subway3_shake_80148C64[68];
    extern uint16 sf_subway3_car_ids_80148CB4[2][5];
    extern uint8 sf_subway3_car_counts_80148CCC[2];
    extern struct SfS3Path Subway3FlashlightPath[];
    extern uint8 sf_subway3_sound_80148CD1;
    extern void sf_subway3_Subway3TrainSetSpeed(sint32 train, uint8 fast);
    extern void sf_subway3_GameCameraShakeStop(uint8 *shake);
    extern void sf_subway3_EGSFrameSetPosition(void *frame, sint32 mode, struct SfS3Vec *pos);
    struct SfS3Runtime *rt;
    int i;

    if (Subway3FlashlightPath->nearTrain) {
        Subway3FlashlightPath->nearTrain = 0;
        sf_subway3_Subway3TrainSetSpeed(train, Subway3FlashlightPath->reverse);
    }
    if (Subway3FlashlightPath->shaking) {
        Subway3FlashlightPath->shaking = 0;
        sf_subway3_GameCameraShakeStop(sf_subway3_shake_80148C64);
    }
    if (sf_subway3_sound_80148CD1 & 1) {
        sf_subway3_sound_80148CD1 &= ~1;
        SysStopSong(0, 0x18);
    }
    for (i = 0; i < sf_subway3_car_counts_80148CCC[train]; i++) {
        rt = ((struct SfS3Object *)gameObjectsInfo)[sf_subway3_car_ids_80148CB4[train][i]].gobj_34;
        rt->flags_00 &= ~8;
        sf_subway3_EGSFrameSetPosition(rt->anim_08->frame_0c, 0, &sf_subway3_car_pos_80148B84[train][i]);
        rt->flags_23 |= 2;
    }
}

/* SUBWAY3 0x80147DC0; authored name; counterpart of SUBWAY prototype func_80143CDC (1 when no car of the train is flagged 0x40). The host guest reads the same guest RAM. */
uint8 sf_Subway3TrainCarsClear(sint32 train)
{
#ifdef SF_PS1_MATCHING
    struct SfS3Runtime { uint8 flags_00; };
    struct SfS3Object { uint8 opaque00[52]; struct SfS3Runtime *gobj_34; uint8 opaque38[20]; };
    extern uint16 sf_subway3_car_ids_80148CB4[2][5];
    extern uint8 sf_subway3_car_counts_80148CCC[2];
    int i;
    uint8 count;

    count = sf_subway3_car_counts_80148CCC[train];
    for (i = 0; i < count; i++) {
        if (((struct SfS3Object *)gameObjectsInfo)[sf_subway3_car_ids_80148CB4[train][i]].gobj_34->flags_00 & 0x40) {
            return 0;
        }
    }
    return 1;
#else
    /* Host build: the same scan on guest RAM (car counts 0x80148CCC, car ids 0x80148CB4 [2][5],
     * 0x4C-byte gameObjectsInfo records, runtime at +0x34, flag 0x40 in its first byte). */
    uint32 objects = *SF_DRAFT_PTR(uint32, 0x80115CCCu);
    uint32 car;
    int i;
    uint8 count;

    count = SF_DRAFT_PTR(uint8, 0x80148CCCu)[train];
    for (i = 0; i < count; i++) {
        car = *SF_DRAFT_PTR(uint32, objects + (uint32)SF_DRAFT_PTR(uint16, 0x80148CB4u)[train * 5 + i] * 0x4Cu + 0x34u);
        if (*SF_DRAFT_PTR(uint8, car) & 0x40) {
            return 0;
        }
    }
    return 1;
#endif
}

/* SUBWAY3 0x80148618; authored name; counterpart of SUBWAY prototype func_801446DC (level NPC killed: complete objective 0 and end the level). */
void sf_Subway3NpcKilled(sint16 id, sint16 by)
{
    struct SfS3Objectives { uint8 opaque00[16]; sint32 completed_10; uint8 opaque14[4]; sint32 flags_18; };
    extern sint16 sf_subway3_npc_id_80116AAE;
    extern struct SfS3Objectives *sf_subway3_gObjectives_8011699C;
    extern void sf_subway3_LevelObjectiveAdd(sint32 objective, sint32 arg);
    extern void sf_subway3_LevelDoEOL(sint32 arg);

    if (!gMissionFailed && sf_subway3_npc_id_80116AAE == id) {
        if (sf_subway3_gObjectives_8011699C != 0) {
            if (!(sf_subway3_gObjectives_8011699C->flags_18 & 1)) {
                sf_subway3_LevelObjectiveAdd(0, -1);
            }
            sf_subway3_gObjectives_8011699C->completed_10 |= 1;
        }
        sf_subway3_LevelDoEOL(0);
    }
}

/* SUBWAY3 0x80147E60; authored name; next path point of Aramov (follows the point link when set). */
void sf_Subway3AramovNextPoint(void *object)
{
    struct SfS3Point { sint16 x; sint16 y; sint16 z; uint8 opaque06[2]; sint8 next_08; uint8 opaque09[3]; };
    struct SfS3Npc { uint8 opaque00[67]; uint8 point_43; };
    struct SfS3Runtime { uint8 opaque00[2]; sint16 id_02; uint8 opaque04[24]; struct SfS3Npc *npc_1c; };
    struct SfS3Vec { sint32 vx; sint32 vy; sint32 vz; };
    extern struct SfS3Runtime *sf_subway3_aramov_80148B7C;
    extern void sf_subway3_LevelGetPathInfo(sint32 id, sint32 *start, struct SfS3Point **path);
    sint32 start;
    struct SfS3Point *path;
    sint32 point;
#define out ((struct SfS3Vec *)object)

    point = sf_subway3_aramov_80148B7C->npc_1c->point_43;
    sf_subway3_LevelGetPathInfo(sf_subway3_aramov_80148B7C->id_02, &start, &path);
    if (path[point].next_08 != -1) {
        point = path[point].next_08;
    }
    out->vx = path[point].x;
    out->vy = path[point].y;
    out->vz = path[point].z;
#undef out
}
