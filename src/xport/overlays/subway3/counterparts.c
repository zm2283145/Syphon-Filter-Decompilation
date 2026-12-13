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

/* SUBWAY3 0x80147A5C; authored name; counterpart of SUBWAY prototype func_8014399C (select the train, put its cars at their start positions and slow it when the player is far; retail also clears the car motion words). */
void sf_Subway3TrainPlace(sint32 train, uint8 notify)
{
    struct SfS3Path { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 nearTrain : 1; uint8 shaking : 1; };
    struct SfS3Vec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfS3Move { struct SfS3Vec pos_00; uint8 opaque10[340]; sint32 unk_164; sint32 unk_168; sint32 unk_16c; };
    struct SfS3Anim { uint8 opaque00[12]; void *frame_0c; };
    struct SfS3Runtime { uint8 flags_00; uint8 opaque01[7]; struct SfS3Anim *anim_08; struct SfS3Move *move_0c; uint8 opaque10[19]; uint8 flags_23; };
    struct SfS3Object { uint8 opaque00[52]; struct SfS3Runtime *gobj_34; uint8 opaque38[20]; };
    extern struct SfS3Runtime *sf_subway3_gObjPlayer_80116B9C;
    extern struct SfS3Vec sf_subway3_car_pos_80148B84[2][5];
    extern sint32 sf_subway3_far_80148CAC;
    extern uint16 sf_subway3_car_ids_80148CB4[2][5];
    extern uint8 sf_subway3_car_counts_80148CCC[2];
    extern struct SfS3Path Subway3FlashlightPath[];
    extern void sf_subway3_SysPostMessage(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, sint32 g, sint32 h);
    extern sint32 sf_subway3_GameSysFuzzyMathXZDistance(struct SfS3Vec *a, struct SfS3Vec *b);
    extern void sf_subway3_EGSFrameSetPosition(void *frame, sint32 mode, struct SfS3Vec *pos);
    extern void sf_subway3_Subway3TrainSetSpeed(sint32 train, uint8 fast);
    struct SfS3Vec pos;
    struct SfS3Runtime *rt;
    int i;
    uint16 id;

    Subway3FlashlightPath->current = train;
    for (i = 0; i < sf_subway3_car_counts_80148CCC[train]; i++) {
        id = sf_subway3_car_ids_80148CB4[train][i];
        rt = ((struct SfS3Object *)gameObjectsInfo)[id].gobj_34;
        rt->flags_00 |= 8;
        sf_subway3_EGSFrameSetPosition(rt->anim_08->frame_0c, 0, &sf_subway3_car_pos_80148B84[train][i]);
        rt->move_0c->unk_164 = 0;
        rt->move_0c->unk_16c = 0;
        rt->move_0c->unk_168 = 0;
        rt->flags_23 &= ~2;
        if (notify) {
            sf_subway3_SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
        }
    }
    pos = sf_subway3_gObjPlayer_80116B9C->move_0c->pos_00;
    if (sf_subway3_far_80148CAC < sf_subway3_GameSysFuzzyMathXZDistance(&pos, &sf_subway3_car_pos_80148B84[train][0])) {
        sf_subway3_Subway3TrainSetSpeed(train, 0);
    }
}

/* SUBWAY3 0x801469F8; authored name; same body as SUBWAY 0x80146DA0 (prototype MAP label AnimateMemCardScreen is stale): builds a train from its head car, recording car ids and start positions. */
void sf_Subway3BuildTrain(void *object)
{
    struct SfS3Path { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 nearTrain : 1; uint8 shaking : 1; };
    struct SfS3Pos { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfS3Frame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfS3Anim { uint8 opaque00[12]; struct SfS3Frame *frame_0c; };
    struct SfS3Runtime { uint8 flags_00; uint8 flags_01; sint16 id_02; uint8 opaque04[4]; struct SfS3Anim *anim_08; uint8 opaque0c[22]; uint8 state_22; };
    struct SfS3Object { uint8 opaque00[48]; sint16 link_30; uint8 opaque32[2]; struct SfS3Runtime *gobj_34; uint8 opaque38[20]; };
#ifdef SF_PS1_MATCHING
    extern struct SfS3Object *sfS3Info __asm__("gameObjectsInfo");
#else
#define sfS3Info (*(struct SfS3Object * *)sf_draft_guest_ptr(0x80115CCCu))
#endif
#ifdef SF_PS1_MATCHING
    extern sint32 sf_subway3_count_80116A5C;
#else
#define sf_subway3_count_80116A5C (*(sint32 *)sf_draft_guest_ptr(0x80116A5Cu))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfS3Pos sf_subway3_car_pos_80148B84[][5];
#else
#define sf_subway3_car_pos_80148B84 ((struct SfS3Pos (*)[5])sf_draft_guest_ptr(0x80148B84u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint16 sf_subway3_car_ids_80148CB4[][5];
#else
#define sf_subway3_car_ids_80148CB4 ((uint16 (*)[5])sf_draft_guest_ptr(0x80148CB4u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint16 sf_subway3_train_ids_80148CC8[2];
#else
#define sf_subway3_train_ids_80148CC8 ((uint16 *)sf_draft_guest_ptr(0x80148CC8u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint8 sf_subway3_car_counts_80148CCC[];
#else
#define sf_subway3_car_counts_80148CCC ((uint8 *)sf_draft_guest_ptr(0x80148CCCu))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfS3Path Subway3FlashlightPath[];
#else
#define Subway3FlashlightPath ((struct SfS3Path *)sf_draft_guest_ptr(0x80148CD0u))
#endif
    struct SfS3Runtime *rt = (struct SfS3Runtime *)object;
    struct SfS3Runtime *other;
    struct SfS3Object *info;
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
        info = sfS3Info;
        for (i = 0; i < sf_subway3_count_80116A5C; i++, info++) {
            other = info->gobj_34;
            if (other != 0 && other->state_22 == 7) {
                ref = sfS3Info[other->id_02].link_30;
                if (ref != -1 && sfS3Info[ref].gobj_34 == rt) {
                    rt = other;
                    found = 1;
                    rt->flags_01 = Subway3FlashlightPath->count;
                    break;
                }
            }
        }
        n++;
    } while (found);
    sf_subway3_car_counts_80148CCC[Subway3FlashlightPath->count] = (uint8)n;
    Subway3FlashlightPath->count++;
#ifndef SF_PS1_MATCHING
#undef sf_subway3_count_80116A5C
#undef sf_subway3_car_pos_80148B84
#undef sf_subway3_car_ids_80148CB4
#undef sf_subway3_train_ids_80148CC8
#undef sf_subway3_car_counts_80148CCC
#undef Subway3FlashlightPath
#undef sfS3Info
#endif
}

/* SUBWAY3 0x80148774; iSubway3Init (prototype name); level init: flashlight, train line normal, objectives, callbacks, train build scan, Aramov setup. */
void sf_iSubway3Init(sint32 mode)
{
    struct SfS3Path { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 nearTrain : 1; uint8 shaking : 1; };
    struct SfS3State { sint8 side : 2; uint8 waits : 1; uint8 timing : 1; uint8 rest : 4; };
    struct SfS3Vec { sint32 vx; sint32 vy; sint32 vz; };
    struct SfS3Npc { uint8 opaque00[71]; uint8 name_47; };
    struct SfS3Runtime { uint8 opaque00[2]; sint16 id_02; uint8 opaque04[24]; struct SfS3Npc *npc_1c; uint8 opaque20[2]; uint8 state_22; uint8 flags_23; };
    struct SfS3Object { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; struct SfS3Runtime *gobj_34; uint8 opaque38[20]; };
    struct SfS3Model { sint16 type_00; uint8 opaque02[18]; };
    struct SfS3Objectives { uint8 opaque00[36]; sint32 flags_24; };
    extern struct SfS3Runtime *sf_s3init_aramov_80148B7C;
    extern struct SfS3State sf_subway3_state_80148B80[];
    extern struct SfS3Path Subway3FlashlightPath[];
    extern struct SfS3Vec sf_subway3_line_normal_80148B6C;
    extern uint8 sf_subway3_timers_80148A78[];
    extern struct SfS3Objectives *sf_s3init_objectives_8011699C;
    extern void (*sf_subway3_movie_done_80115C80)();
    extern sint32 sf_s3init_count_80116A5C;
    extern struct SfS3Object *sfS3iInfo __asm__("gameObjectsInfo");
    extern struct SfS3Model *sfS3iModels __asm__("gameObjectsModelInfo");
    extern sint16 sf_s3init_npc_id_80116AAE;
    extern sint32 sf_subway3_npc_name_80116934;
    extern sint32 sf_subway3_gAramovMsg_8011633C;
    extern sint16 sf_subway3_dmgfx_80116A20;
    extern void sf_subway3_SysStopSong(sint32 kind, sint32 channel);
    extern void sf_subway3_VectorNormal(struct SfS3Vec *in, struct SfS3Vec *out);
    extern void sf_subway3_SaveObjectivesNTimersReinit(void *timers, sint32 *timer);
    extern void sf_subway3_LevelObjectiveAdd(sint32 objective, sint32 arg);
    extern void sf_subway3_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_subway3_SetCallback8001746C(void (*cb)());
    extern void sf_subway3_WeaponSetWeaponFiredCallback(void (*cb)());
    extern void ObjectMakeMinimumBox(struct SfS3Runtime *rt, sint32 a, sint32 b, sint32 c);
    extern void sf_subway3_NPCSetAwarenessLevel(struct SfS3Runtime *rt, sint32 level, sint32 a, sint32 b);
    void Subway3FlashlightInit(sint32 nearValue, sint32 farValue, sint32 a, sint32 b, sint32 c);
    void Subway3NpcKilled(sint16 id, sint16 by);
    void Subway3BuildTrain(void *object);
    void Subway3TrainPlace(sint32 train, uint8 notify);
    struct SfS3Runtime *rt;
    int i;
    sint16 type;

    sf_s3init_aramov_80148B7C = 0;
    sf_subway3_state_80148B80->side = -2;
    sf_subway3_state_80148B80->waits = 0;
    sf_subway3_state_80148B80->timing = 0;
    Subway3FlashlightInit(0x3200, 0x1900, 120, 13, 7);
    Subway3FlashlightPath->stopped = 1;
    Subway3FlashlightPath->reverse = 0;
    sf_subway3_SysStopSong(0, 0x18);
    sf_subway3_line_normal_80148B6C.vx = -0xD651;
    sf_subway3_line_normal_80148B6C.vy = 0;
    sf_subway3_line_normal_80148B6C.vz = 0x7C8C;
    sf_subway3_VectorNormal(&sf_subway3_line_normal_80148B6C, &sf_subway3_line_normal_80148B6C);
    sf_subway3_SaveObjectivesNTimersReinit(sf_subway3_timers_80148A78, 0);
    sf_subway3_LevelObjectiveAdd(0, -1);
    if (sf_s3init_objectives_8011699C != 0) {
        sf_s3init_objectives_8011699C->flags_24 |= 1;
    }
    if (mode == 3) {
        Subway3QueuePlayXA225();
    } else {
        sf_subway3_movie_done_80115C80 = Subway3QueuePlayXA225;
    }
    sf_subway3_DamageSetDestroyedCallback((void (*)())Subway3NpcKilled);
    sf_subway3_SetCallback8001746C(Subway3StopSong24);
    sf_subway3_WeaponSetWeaponFiredCallback((void (*)())Subway3FailOnAction);
    for (i = 0; i < sf_s3init_count_80116A5C; i++) {
        rt = sfS3iInfo[i].gobj_34;
        type = i == 666 ? 666 : sfS3iModels[sfS3iInfo[i].model_00].type_00;
        if (rt != 0 && rt->state_22 == 7) {
            if (sfS3iInfo[rt->id_02].ref_30 == -1) {
                Subway3BuildTrain(rt);
            } else {
                ObjectMakeMinimumBox(rt, 430, 32, 32);
            }
        } else if (type == 2) {
            sf_s3init_aramov_80148B7C = rt;
        }
    }
    Subway3TrainPlace(0, 1);
    if (sf_s3init_aramov_80148B7C != 0) {
        sf_s3init_npc_id_80116AAE = sf_s3init_aramov_80148B7C->id_02;
        sf_subway3_npc_name_80116934 = sf_subway3_gAramovMsg_8011633C;
        sf_s3init_aramov_80148B7C->npc_1c->name_47 = 9;
        sf_subway3_NPCSetAwarenessLevel(sf_s3init_aramov_80148B7C, 2, 1, 0);
        sf_s3init_aramov_80148B7C->flags_23 |= 1;
    }
    sf_subway3_dmgfx_80116A20 = 11;
}

/* SUBWAY3 0x80146F10; authored name (SUBWAY3 counterpart of SUBWAY TRAINObjDispatch). Train car dispatcher (41-entry jump table 0x801468A4) for the two SUBWAY3 lines: near/pass checks against the player, Aramov update, reset/place of the current line, collision boxes, crush, flag save/restore, car creation. FORCED (asm_barrier): see the FORCED comment in the body. */
void sf_TRAIN3ObjDispatch(void *message)
{
    struct SfS3tVec { sint32 vx; sint32 vy; sint32 vz; };
    struct SfS3tMsg { uint16 id_00; uint8 opaque02[2]; sint32 from_04; sint32 to_08; void *data0_0c; void *data1_10; };
    struct SfS3tFrame { uint8 opaque00[20]; struct SfS3tVec pos_14; };
    struct SfS3tModel { uint8 opaque00[40]; uint32 flags_28; };
    struct SfS3tAnim { uint8 opaque00[9]; uint8 rate_09; uint8 flags_0a; uint8 opaque0b; struct SfS3tFrame *frame_0c; struct SfS3tModel *model_10; };
    struct SfS3tHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfS3tMove { uint8 opaque00[384]; sint32 speed_180; };
    struct SfS3tGobj { uint8 flags0_00; uint8 flags1_01; sint16 id_02; sint32 unk_04; struct SfS3tAnim *anim_08; struct SfS3tMove *move_0c;
        uint8 opaque10[8]; struct SfS3tHealth *health_18; uint8 opaque1c[5]; uint8 unk_21; uint8 unk_22; };
    struct SfS3tObj { uint8 opaque00[48]; sint32 ref_30; struct SfS3tGobj *runtime_34; uint8 opaque38[20]; };
    struct SfS3tFlags { uint8 low : 2; uint8 current : 2; uint8 bit4 : 1; uint8 reverse : 1; uint8 near : 1; uint8 shaking : 1; };
    extern struct SfS3tObj *sf_s3train_info;
    extern struct SfS3tGobj *sf_s3train_player_80116B9C;
    extern struct SfS3tFlags sf_s3train_flags_80148CD0[];
    extern uint8 sf_s3train_sound_80148CD1;
    extern uint16 sf_s3train_cars_80148CB4[2][5];
    extern uint8 sf_s3train_count_80148CCC[2];
    extern sint32 sf_s3train_near_80148CAC;
    extern sint32 sf_s3train_far_80148CB0;
    extern uint8 sf_s3train_shake_80148C64[];
    extern uint8 sf_s3train_shakeparm_80148B5C[];
    extern sint32 sf_s3train_light_80148C24;
    extern struct SfS3tFrame *sf_s3train_frame_80148CA8;
    extern uint8 sf_s3train_pathscale_8010B760[];
    extern sint32 sf_s3train_playerid_80116AB0;
    extern sint32 Subway3NearestTrainFlags(void);
    extern sint32 sf_s3train_FuzzyXZDistance(struct SfS3tVec *a, struct SfS3tVec *b);
    extern void sf_s3train_GameCameraShakeStart(void *shake, sint32 a, sint32 b, void *parm, struct SfS3tFrame *frame, sint32 d);
    extern void sf_s3train_SysPlaySong(sint32 a, sint32 song, sint32 b, sint32 c);
    extern void sf_s3train_EGSDisplayFlashlightFrame(void *light, struct SfS3tFrame *frame, sint32 a);
    extern void sf_s3train_EGSDisplayFlashlightOn(void *light);
    extern void sf_s3train_GameCameraShakeStop(void *shake);
    extern void sf_s3train_SysStopSong(sint32 a, sint32 song);
    extern void sf_s3train_EGSDisplayFlashlightOff(void *light);
    extern void sf_s3train_PathHandleEx(struct SfS3tGobj *gobj, void *scale, sint32 a, sint32 b, sint32 c, sint32 d, uint8 *out);
    extern void sf_s3train_SysPostMessage(sint32 kind, sint32 type, sint32 from, sint32 to, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_s3train_CobjAddBulletCollisionBoxGobj(struct SfS3tGobj *gobj, sint32 a, sint32 b, sint32 c);
    extern void sf_s3train_CobjAddCollisionBoxGobj(struct SfS3tGobj *gobj, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_s3train_CobjRemoveBulletCollisionBoxGobj(struct SfS3tGobj *gobj);
    extern void sf_s3train_CobjRemoveCollisionBoxGobj(struct SfS3tGobj *gobj);
    extern void sf_s3train_crush_8006A330(struct SfS3tGobj *victim, struct SfS3tGobj *by, sint32 fx);
    extern void sf_s3train_Restart(sint32 group);
    extern void sf_s3train_SetSpeed(sint32 group, sint32 reverse);
    extern void sf_s3train_Reset(sint32 group);
    extern void sf_s3train_Place(sint32 group, sint32 reverse);
    extern void sf_s3train_update_801480AC(void);
    extern void LevelCreateGOBJ(sint32 id, sint32 mode);
    extern void InitAttachObjectPath(struct SfS3tGobj *gobj, sint32 mode);
    struct SfS3tMsg *msg = (struct SfS3tMsg *)message;
    struct SfS3tVec player;
    struct SfS3tVec car;
    struct SfS3tVec end;
    uint8 done;
    struct SfS3tGobj *rt;
    struct SfS3tGobj *last;
    struct SfS3tFrame *frame;
    sint32 dist;
    struct SfS3tFlags *fl;
    rt = sf_s3train_info[msg->to_08].runtime_34;
    switch (msg->id_00) {
    case 10:
        if (rt->move_0c == 0 || !(rt->flags0_00 & 8)) {
            break;
        }
        if (rt->flags1_01 == Subway3NearestTrainFlags() || rt->flags1_01 == sf_s3train_flags_80148CD0[0].current) {
            if (sf_s3train_info[rt->id_02].ref_30 == -1) {
                player.vx = sf_s3train_player_80116B9C->anim_08->frame_0c->pos_14.vx;
                player.vy = sf_s3train_player_80116B9C->anim_08->frame_0c->pos_14.vy;
                player.vz = sf_s3train_player_80116B9C->anim_08->frame_0c->pos_14.vz;
                player.vy = -player.vy;
                if (!sf_s3train_flags_80148CD0[0].near) {
                    frame = rt->anim_08->frame_0c;
                    last = sf_s3train_info[sf_s3train_cars_80148CB4[rt->flags1_01][sf_s3train_count_80148CCC[rt->flags1_01] - 1]].runtime_34;
                    car.vx = frame->pos_14.vx;
                    car.vy = frame->pos_14.vy;
                    car.vz = frame->pos_14.vz;
                    car.vy = -car.vy;
                    end.vx = last->anim_08->frame_0c->pos_14.vx;
                    end.vy = last->anim_08->frame_0c->pos_14.vy;
                    end.vz = last->anim_08->frame_0c->pos_14.vz;
                    end.vy = -end.vy;
                    dist = sf_s3train_FuzzyXZDistance(&player, &car);
                    if (dist < sf_s3train_near_80148CAC) {
                        sf_s3train_Restart(rt->flags1_01);
                        if (dist < sf_s3train_FuzzyXZDistance(&player, &end)) {
                            sf_s3train_flags_80148CD0[0].near = 1;
                            if (!sf_s3train_flags_80148CD0[0].shaking) {
                                sf_s3train_flags_80148CD0[0].shaking = 1;
                                sf_s3train_GameCameraShakeStart(sf_s3train_shake_80148C64, -1, 1, sf_s3train_shakeparm_80148B5C,
                                    sf_s3train_info[sf_s3train_cars_80148CB4[rt->flags1_01][2]].runtime_34->anim_08->frame_0c, 0);
                            }
                            sf_s3train_sound_80148CD1 |= 1;
                            sf_s3train_SysPlaySong(0, 24, 0, 0);
                            sf_s3train_frame_80148CA8 = frame;
                            sf_s3train_EGSDisplayFlashlightFrame(&sf_s3train_light_80148C24, frame, 0);
                            sf_s3train_EGSDisplayFlashlightOn(&sf_s3train_light_80148C24);
                        }
                    } else if (sf_s3train_flags_80148CD0[0].reverse && rt->move_0c->speed_180 > 5000 && dist < 0x4600) {
                        sf_s3train_SetSpeed(rt->flags1_01, sf_s3train_flags_80148CD0[0].reverse);
                    }
                }
            } else if (sf_s3train_flags_80148CD0[0].near) {
                if (rt == sf_s3train_info[sf_s3train_cars_80148CB4[rt->flags1_01][sf_s3train_count_80148CCC[rt->flags1_01] - 1]].runtime_34) {
                    last = sf_s3train_info[sf_s3train_cars_80148CB4[rt->flags1_01][0]].runtime_34;
                    frame = last->anim_08->frame_0c;
                    end.vx = frame->pos_14.vx;
                    end.vy = frame->pos_14.vy;
                    end.vz = frame->pos_14.vz;
                    end.vy = -end.vy;
                    car.vx = rt->anim_08->frame_0c->pos_14.vx;
                    car.vy = rt->anim_08->frame_0c->pos_14.vy;
                    car.vz = rt->anim_08->frame_0c->pos_14.vz;
                    car.vy = -car.vy;
                    player.vx = sf_s3train_player_80116B9C->anim_08->frame_0c->pos_14.vx;
                    player.vy = sf_s3train_player_80116B9C->anim_08->frame_0c->pos_14.vy;
                    player.vz = sf_s3train_player_80116B9C->anim_08->frame_0c->pos_14.vz;
                    player.vy = -player.vy;
                    dist = sf_s3train_FuzzyXZDistance(&player, &car);
                    if (dist >= sf_s3train_far_80148CB0 && dist < sf_s3train_FuzzyXZDistance(&player, &end)) {
                        fl = sf_s3train_flags_80148CD0;
                        /* FORCED: asm_barrier - retail copies the flags address into a0 (move a0,s3) and stores through the copy; natural C reuses s3 */
                        __asm__("" : "=r"(fl) : "0"(fl));
                        fl->near = 0;
                        if (fl->shaking) {
                            fl->shaking = 0;
                            sf_s3train_GameCameraShakeStop(sf_s3train_shake_80148C64);
                        }
                        sf_s3train_sound_80148CD1 &= ~1;
                        sf_s3train_SysStopSong(0, 24);
                        sf_s3train_EGSDisplayFlashlightOff(&sf_s3train_light_80148C24);
                        sf_s3train_Reset(rt->flags1_01);
                        if (sf_s3train_flags_80148CD0[0].reverse) {
                            sf_s3train_Place(rt->flags1_01 ^ 1, 1);
                        } else {
                            sf_s3train_Place(rt->flags1_01, 0);
                        }
                    }
                }
            }
        }
        sf_s3train_PathHandleEx(rt, sf_s3train_pathscale_8010B760, 2, 0, -1, -1, &done);
        if (sf_s3train_info[rt->id_02].ref_30 == -1) {
            if (rt->flags1_01 == sf_s3train_flags_80148CD0[0].current) {
                sf_s3train_update_801480AC();
                if (done) {
                    sf_s3train_Reset(rt->flags1_01);
                    if (sf_s3train_flags_80148CD0[0].reverse) {
                        sf_s3train_Place(rt->flags1_01 ^ 1, 1);
                    } else {
                        sf_s3train_Place(rt->flags1_01, 0);
                    }
                }
            }
        }
        if (rt->flags0_00 & 8) {
            sf_s3train_SysPostMessage(10, 4, rt->id_02, rt->id_02, 0, 0, 0, 0);
        }
        break;    case 6:
        sf_s3train_CobjAddBulletCollisionBoxGobj(rt, 1, 0, 0);
        sf_s3train_CobjAddCollisionBoxGobj(rt, 1, 0, 1, sf_s3train_info[rt->id_02].ref_30 != -1);
        rt->flags0_00 |= 0x40;
        break;
    case 5:
        sf_s3train_CobjRemoveBulletCollisionBoxGobj(rt);
        sf_s3train_CobjRemoveCollisionBoxGobj(rt);
        rt->flags0_00 &= ~0x40;
        break;
    case 26:
        if (sf_s3train_player_80116B9C->health_18->health_08 > 0 && sf_s3train_playerid_80116AB0 == msg->from_04) {
            sf_s3train_crush_8006A330(sf_s3train_player_80116B9C, rt, 96);
        }
        break;
    case 41:
        *(uint16 *)msg->data1_10 = rt->flags0_00;
        break;
    case 42:
        rt->flags0_00 = *(uint16 *)msg->data1_10;
        break;
    case 2:
        rt->unk_22 = 7;
        LevelCreateGOBJ(rt->id_02, 0);
        InitAttachObjectPath(rt, 1);
        rt->anim_08->flags_0a |= 0x20;
        rt->anim_08->model_10->flags_28 |= 0x8000;
        rt->flags0_00 &= ~0x48;
        rt->anim_08->rate_09 = 0x80;
        rt->unk_21 = 0xA0;
        rt->unk_04 = rt->move_0c->speed_180;
        break;
    }
}

/* SUBWAY3 0x80147F08; authored name (guess; no SIPHON.MAP entry, SUBWAY3 is not in the prototype). Returns whether Aramov may cross: the last car of the train must be on Aramov's side of the dividing line (dot product with the line normal) and either not be the car nearest to Aramov, or be within 0x140 of the given point (fuzzy XZ distance). The side flag is a separate signed char like the retail move-based test. */
uint8 sf_Subway3AramovNearTrain(sint32 train, void *point)
{
    struct SfS3Vec { sint32 vx; sint32 vy; sint32 vz; };
    struct SfS3Frame { uint8 opaque00[20]; struct SfS3Vec pos; };
    struct SfS3Anim { uint8 opaque00[12]; struct SfS3Frame *frame; };
    struct SfS3Car { uint8 opaque00[8]; struct SfS3Anim *anim; };
    struct SfS3Object { uint8 opaque00[52]; struct SfS3Car *gobj_34; uint8 opaque38[20]; };
    extern uint16 sf_subway3_car_ids_80148CB4[2][5];
    extern uint8 sf_subway3_car_counts_80148CCC[2];
    extern void *sf_s3near_aramov_80148B7C;
    extern struct SfS3Vec sf_subway3_line_origin_80148B0C, sf_subway3_line_normal_80148B6C;
    extern void sf_subway3_GetFuzzyXZDistance(struct SfS3Vec *a, void *b, sint32 *distance);
    void *Subway3NearestCar(sint32 train, void *object);
    void Subway3AramovNextPoint(void *object);
    struct SfS3Vec next, pos;
    sint32 dist;
    struct SfS3Car *last;
    uint8 ret;
    sint8 side;

    last = ((struct SfS3Object *)gameObjectsInfo)[sf_subway3_car_ids_80148CB4[train][sf_subway3_car_counts_80148CCC[train] - 1]].gobj_34;
    pos.vx = last->anim->frame->pos.vx;
    pos.vy = last->anim->frame->pos.vy;
    pos.vz = last->anim->frame->pos.vz;
    pos.vy = -pos.vy;
    Subway3AramovNextPoint(&next);
    side = (next.vx - sf_subway3_line_origin_80148B0C.vx) * sf_subway3_line_normal_80148B6C.vx
           + (next.vz - sf_subway3_line_origin_80148B0C.vz) * sf_subway3_line_normal_80148B6C.vz < 0;
    if ((train == 0 && side) || (train == 1 && !side))
        return 0;
    ret = last != Subway3NearestCar(train, sf_s3near_aramov_80148B7C);
    if (!ret) {
        sf_subway3_GetFuzzyXZDistance(&pos, point, &dist);
        ret = dist < 0x140;
    }
    return ret;
}

/* SUBWAY3 0x801480AC; authored name (guess; no SIPHON.MAP entry). Aramov per-frame AI: random XA taunt, the escape box test (stops when inside or dead), which side of the platform line he is on and whether he has left the path corridor, then the train logic: when he crosses sides (or waits) clear and reset the trains or wait for the near train, otherwise stop the chase near a train or when the player is far (sniper mode forces the near case). FORCED (duplicate_alias): see the comment in the body. */
void sf_Subway3AramovUpdate(void)
{
    struct SfS3Path { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 nearTrain : 1; uint8 shaking : 1; };
    struct SfS3State { sint8 side : 2; uint8 waits : 1; uint8 inBox : 1; uint8 rest : 4; };
    struct SfS3Vec { sint32 vx, vy, vz, pad; };
    struct SfS3Health { uint8 pad00[8]; sint16 health; };
    struct SfS3Npc { uint8 pad00[32]; uint32 flags; uint8 pad24[8]; sint16 distance; uint8 pad2E[6]; sint16 unk34; };
    struct SfS3Move { struct SfS3Vec pos; };
    struct SfS3Rt { uint8 flags0; uint8 pad01; sint16 id; uint8 pad04[8]; struct SfS3Move *move; uint8 pad10[8]; struct SfS3Health *healthInfo;
        struct SfS3Npc *npc; };
    struct SfS3Object { uint8 pad00[52]; struct SfS3Rt *runtime; uint8 tail[20]; };
    extern struct SfS3Rt *sf_s3ai_aramov_80148B7C;
    extern struct SfS3State sf_s3ai_state_80148B80[];
    extern struct SfS3Path sf_s3ai_path_80148CD0[];
    extern uint8 sf_s3ai_xa_80148AA0[];
    extern uint8 sf_s3ai_box_80148AEC[];
    extern struct SfS3Vec sf_s3ai_points_80148B0C[5];
    extern struct SfS3Vec sf_s3ai_normal_80148B6C;
    /* FORCED: duplicate_alias - a second scalar view of the line normal's vx word (same address as sf_s3ai_normal_80148B6C.vx), used by the
       line 1-4 tests, so CSE reloads vx in the side branches like retail while keeping vz in a register. Best natural form: 1380/1388 bytes. */
    extern sint32 sf_s3ai_normalvx_80148B6C;
    extern struct SfS3Rt *sf_s3ai_gObjPlayer;
    extern struct SfS3Object *sf_s3ai_gameObjectsInfo;
    extern sint32 sf_s3ai_gSniperMode;
    extern uint16 sf_s3ai_carids_80148CB4[2][5];
    extern sint32 sf_s3ai_rand(void);
    extern void sf_s3ai_XA(void *list, struct SfS3Rt *rt);
    extern void sf_s3ai_IsIntersectXZPoint2UnrotBox(struct SfS3Vec *p, void *box, sint32 a, uint8 *out);
    extern uint8 sf_s3ai_TrainCarsClear(sint32 train);
    extern void sf_s3ai_TrainReset(sint32 train);
    extern void sf_s3ai_TrainPlace(sint32 train, uint8 notify);
    extern uint8 Subway3AramovNearTrain(sint32 train, void *point);
    extern void sf_s3ai_NPCSetChaseStopFlag(sint16 id, sint32 stop);
#define LINE_SIDE2(p, n) (((p).vx - sf_s3ai_points_80148B0C[n].vx) * sf_s3ai_normalvx_80148B6C \
    + ((p).vz - sf_s3ai_points_80148B0C[n].vz) * sf_s3ai_normal_80148B6C.vz)
#define LINE_SIDE(p, n) (((p).vx - sf_s3ai_points_80148B0C[n].vx) * sf_s3ai_normal_80148B6C.vx \
    + ((p).vz - sf_s3ai_points_80148B0C[n].vz) * sf_s3ai_normal_80148B6C.vz)
    struct SfS3Vec pos;
    struct SfS3Vec player;
    uint8 out;
    uint8 side;
    sint32 train;
    sint32 other;
    uint8 far;

    if (sf_s3ai_aramov_80148B7C->healthInfo->health > 0 && !(sf_s3ai_rand() & 0xFF)) {
        sf_s3ai_XA(sf_s3ai_xa_80148AA0, sf_s3ai_aramov_80148B7C);
    }
    if (sf_s3ai_state_80148B80->inBox) {
        return;
    }
    if (sf_s3ai_aramov_80148B7C->healthInfo->health > 0) {
        if (sf_s3ai_aramov_80148B7C->move != 0) {
            pos = sf_s3ai_aramov_80148B7C->move->pos;
            sf_s3ai_IsIntersectXZPoint2UnrotBox(&pos, sf_s3ai_box_80148AEC, 0, &out);
        } else {
            out = 0;
        }
    } else {
        out = 1;
    }
    sf_s3ai_state_80148B80->inBox = out;
    sf_s3ai_path_80148CD0->reverse = out;
    if (sf_s3ai_state_80148B80->inBox) {
        return;
    }
    player = sf_s3ai_gObjPlayer->move->pos;
    sf_s3ai_aramov_80148B7C->npc->unk34 = 0x7FFF;
    side = sf_s3ai_state_80148B80->side;
    sf_s3ai_state_80148B80->side = (uint32)LINE_SIDE(pos, 0) >> 31;
    if (sf_s3ai_state_80148B80->side) {
        if (LINE_SIDE2(pos, 1) > 0) {
            sf_s3ai_path_80148CD0->reverse = 1;
        } else if (LINE_SIDE2(pos, 2) <= 0) {
            sf_s3ai_path_80148CD0->reverse = 1;
        } else {
            sf_s3ai_path_80148CD0->reverse = 0;
        }
    } else {
        if (LINE_SIDE2(pos, 3) < 0) {
            sf_s3ai_path_80148CD0->reverse = 1;
        } else if (LINE_SIDE2(pos, 4) >= 0) {
            sf_s3ai_path_80148CD0->reverse = 1;
        } else {
            sf_s3ai_path_80148CD0->reverse = 0;
        }
    }
    if (side != sf_s3ai_state_80148B80->side || sf_s3ai_state_80148B80->waits) {
        if (sf_s3ai_state_80148B80->side) {
            train = 1;
            other = 0;
        } else {
            train = 0;
            other = 1;
        }
        if (sf_s3ai_TrainCarsClear(train)) {
            sf_s3ai_TrainReset(train);
            if (!(sf_s3ai_gameObjectsInfo[sf_s3ai_carids_80148CB4[other][0]].runtime->flags0 & 8)) {
                sf_s3ai_TrainPlace(other, 1);
            }
            if (sf_s3ai_state_80148B80->waits) {
                sf_s3ai_state_80148B80->waits = 0;
                sf_s3ai_NPCSetChaseStopFlag(sf_s3ai_aramov_80148B7C->id, 0);
            }
        } else {
            far = Subway3AramovNearTrain(train, &pos);
            sf_s3ai_state_80148B80->side = side;
            sf_s3ai_state_80148B80->waits = far;
            sf_s3ai_NPCSetChaseStopFlag(sf_s3ai_aramov_80148B7C->id, far);
        }
    } else if (sf_s3ai_path_80148CD0->reverse || (sf_s3ai_aramov_80148B7C->npc->flags & 0x80000)) {
        train = sf_s3ai_state_80148B80->side == 0;
        if (sf_s3ai_TrainCarsClear(train) || !Subway3AramovNearTrain(train, &pos)) {
            if (!sf_s3ai_gSniperMode) {
                far = sf_s3ai_aramov_80148B7C->npc->distance >= 0xC81;
            } else {
                far = 0;
            }
            if (!far) {
                sf_s3ai_path_80148CD0->reverse = 0;
            }
            sf_s3ai_NPCSetChaseStopFlag(sf_s3ai_aramov_80148B7C->id, far);
        }
    }
#undef LINE_SIDE
}
