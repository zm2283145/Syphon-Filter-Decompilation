/* Guest twins of the SUBWAY.OVL counterpart routines in src/overlays/subway.c. */
#include "sf/overlay_subway.h"

#ifdef SF_PS1_MATCHING
/* SUBWAY 0x80148CBC; see SubwayCommArrayCheckFacing in MrSapps/UnfilteredSyphon 76bbd940. */
void sf_SubwayShowFacingMessage(void *runtime, void *position)
{
    struct Vector { int32_t x, y, z; };
    struct Runtime { uint8_t flags, pad; int16_t id; };
    struct Matrix { int16_t m[3][3]; };
    struct Transform { uint8_t pad[12]; struct Matrix *matrix; };
    struct Player { uint8_t pad[8]; struct Transform *transform; };
    extern struct Player *sf_subway_player_80116B9C;
    extern struct Vector sf_subway_caption_origin_801498FC;
    extern char *sf_subway_caption_text_80116310;
    extern uint16_t TextAddMarker(uint16_t message, char *text, int32_t ticks, void *sprites);
    struct Runtime *state = runtime;
    struct Vector *pos = position;
    struct Vector forward;
    int32_t dot;

    if (!(state->flags & 0x20)) {
        forward.x = sf_subway_player_80116B9C->transform->matrix->m[0][2];
        forward.y = sf_subway_player_80116B9C->transform->matrix->m[1][2];
        forward.z = sf_subway_player_80116B9C->transform->matrix->m[2][2];
        forward.y = -forward.y;
        dot = (sf_subway_caption_origin_801498FC.x - pos->x) * forward.x
            + (sf_subway_caption_origin_801498FC.z - pos->z) * forward.z;
        if (dot >= 0) {
            state->flags |= 0x20;
            TextAddMarker(state->id, sf_subway_caption_text_80116310, 60, 0);
        }
    }
}

/* SUBWAY 0x801488C8; see SubwaySpecialObjectCallback in MrSapps/UnfilteredSyphon 76bbd940. */
void sf_SubwayPrepareExitMovie(int16_t id)
{
    typedef struct {
        int32_t definition;
        uint8_t opaque04[32];
        uint16_t flags;
        uint8_t opaque26[10];
        int32_t linked_id;
        uint8_t opaque34[24];
    } Record;
    typedef struct {
        int16_t type;
        uint8_t opaque02[18];
    } Definition;
    typedef struct {
        uint8_t opaque00[24];
        uint32_t objectives;
    } Objectives;
    typedef struct {
        char name[128];
        int16_t width, height, channel, half_size;
        uint8_t true_color, reserved;
        int32_t trigger, source;
        uint8_t opaque94[8];
    } Movie;
    extern Record *sf_subway_exit_records;
    extern Definition *sf_subway_exit_definitions;
    extern Objectives *sf_subway_exit_objectives;
    struct SfSwState { uint8_t keep0 : 2; uint8_t switchUsed : 1; uint8_t rest : 5; uint8_t opaque01[3]; };
    extern struct SfSwState sf_subway_exit_flags[];
    extern Movie sf_subway_movie_80149914;
    extern int32_t sf_subway_exit_index_801499B0;
    extern const char *D_SUBWAY_80149858[33];
    extern char sf_subway_exit_stall_name[];
    extern char *strcpy(char *, const char *);
    extern void LevelObjectiveAdd(int32_t, int32_t);
    extern uint16_t ObjectDoQuip(int32_t);
    extern void SysStall(char *, int32_t, void (*)(void));
    extern void SubwayShutdown(void);
    extern int32_t SysSetMusicExciteLevel(uint8_t);
    int32_t linked = sf_subway_exit_records[id].linked_id;

    if (linked != -1) {
        int32_t type = linked == 666 ? 666 : sf_subway_exit_definitions[sf_subway_exit_records[linked].definition].type;
        int32_t objective;
        if (type == 46) {
            objective = SubwayObjectiveResult(linked);
            if (sf_subway_exit_objectives && (sf_subway_exit_objectives->objectives & (1u << objective)))
                return;
        } else if (sf_subway_exit_flags[0].switchUsed) {
            if (type == 84)
                return;
            goto quip;
        } else {
            sf_subway_exit_flags[0].switchUsed = 1;
            objective = 2;
        }
        LevelObjectiveAdd(objective, id);
        return;
    quip:
        ObjectDoQuip(id);
    } else {
        sf_subway_exit_records[id].flags &= ~0x20u;
        sf_subway_exit_index_801499B0 = 0;
        strcpy(sf_subway_movie_80149914.name, D_SUBWAY_80149858[0]);
        sf_subway_movie_80149914.half_size = 40;
        sf_subway_movie_80149914.width = 320;
        sf_subway_movie_80149914.height = SF_VIEW_HEIGHT;
        sf_subway_movie_80149914.channel = 0;
        sf_subway_movie_80149914.reserved = 0;
        sf_subway_movie_80149914.trigger = id;
        sf_subway_movie_80149914.source = id;
        sf_subway_movie_80149914.true_color = 1;
        SysStall(sf_subway_exit_stall_name, 14, SubwayShutdown);
        SysSetMusicExciteLevel(1);
    }
}

/* SUBWAY 0x80148AC0; movie-end callback installed by SubwayShutdown. */
void sf_SubwayExitCallback(void)
{
    typedef struct {
        uint8 opaque00[4];
        uint16 buttons;
    } Controller;
    extern sint32 EGSDeviceControllerRead(void *, uint32);
    extern char *strcpy(char *, const char *);
    extern void SysPlayMovie(uint8 *);
    extern uint8 sf_subway_exit_movie_request[156];
    extern const char *D_SUBWAY_80149858[33];
    extern sint32 sf_subway_exit_index_801499B0;
    Controller *controller;

    EGSDeviceControllerRead(&controller, 0);
    if (controller->buttons != 2048) {
        if (++sf_subway_exit_index_801499B0 < 33) {
            strcpy((char *)SubwayExitWindow, D_SUBWAY_80149858[sf_subway_exit_index_801499B0]);
            SysPlayMovie(sf_subway_exit_movie_request);
            SubwayExitHook = (void *)sf_SubwayExitCallback;
        }
    }
}

/* SUBWAY 0x80148DB4; authored name. */
uintptr_t sf_SubwayHandleUseMessage(sint16 id, sint16 type)
{
    typedef struct {
        sint32 x, y, z, pad;
    } Position;
    typedef struct {
        uint8 opaque00[12];
        Position *position;
    } Player;
    typedef struct {
        sint32 definition;
        uint8 opaque04[44];
        sint32 linked_id;
        uint8 opaque34[24];
    } Record;
    typedef struct {
        sint16 type;
        uint8 opaque02[18];
    } Definition;
    extern Record *sf_subway_use_records;
    extern Definition *sf_subway_use_definitions;
    extern Player *sf_subway_use_player;
    extern void *sf_subway_use_runtime;
    extern uintptr_t sf_subway_use_message_a, sf_subway_use_message_b;
    extern uint8 sf_subway_use_label[];
    extern void sf_subway_func_80148CBC(void *, Position *);

    if (type == 4) {
        sint32 linked = sf_subway_use_records[id].linked_id;
        if (linked != 666 && sf_subway_use_definitions[sf_subway_use_records[linked].definition].type == 11)
            return sf_subway_use_message_a;
        return sf_subway_use_message_b;
    }
    if (type == 1) {
        Position position = *sf_subway_use_player->position;
        sf_subway_func_80148CBC(sf_subway_use_runtime, &position);
        return (uintptr_t)sf_subway_use_label;
    }
    return 0;
}
#endif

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

/* SUBWAY 0x80147D88; authored name (header overlay_subway.h); objective result from the objective object's frame Y (retail: 32-bit objective). The host guest reads the object chain from guest RAM. */
sint16 sf_SubwayObjectiveResult(sint32 objective)
{
#ifdef SF_PS1_MATCHING
    struct SfSwFrame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfSwAnim { uint8 opaque00[12]; struct SfSwFrame *frame_0c; };
    struct SfSwRuntime { uint8 opaque00[8]; struct SfSwAnim *anim_08; };
    struct SfSwObject { uint8 opaque00[52]; struct SfSwRuntime *gobj_34; uint8 opaque38[20]; };
    sint32 pos[3];
    sint32 ret;

    if (objective == -1) {
        return 0;
    }
    pos[0] = ((struct SfSwObject *)gameObjectsInfo)[objective].gobj_34->anim_08->frame_0c->x_14;
    pos[1] = ((struct SfSwObject *)gameObjectsInfo)[objective].gobj_34->anim_08->frame_0c->y_18;
    pos[2] = ((struct SfSwObject *)gameObjectsInfo)[objective].gobj_34->anim_08->frame_0c->z_1c;
    ret = 3;
    pos[1] = -pos[1];
    if (pos[1] >= 0x4BA) {
        ret = 1;
    }
    return ret;
#else
    /* Host build: gameObjectsInfo (0x80115CCC) and the object -> runtime -> anim -> frame chain are
     * read from guest RAM; each object record is 0x4C bytes, the frame's Y word is at +0x18. */
    uint32 object;
    uint32 frame;
    sint32 y;

    if (objective == -1) {
        return 0;
    }
    object = *SF_DRAFT_PTR(uint32, 0x80115CCCu) + (uint32)objective * 0x4Cu;
    frame = *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, *SF_DRAFT_PTR(uint32, object + 0x34u) + 8u) + 0xCu);
    y = -*SF_DRAFT_PTR(sint32, frame + 0x18u);
    return (sint16)(y >= 0x4BA ? 1 : 3);
#endif
}

/* SUBWAY 0x80146C88; authored name; prototype func_801416B8 (stop the two texture animations). */
void sf_SubwayStopTextureAnimations(void)
{
    extern SfTextureAnimation *SubwayTextureAnimA;
    extern SfTextureAnimation *SubwayTextureAnimB;
    extern uint8 SubwayTextureAnimAStarted;
    extern uint8 SubwayTextureAnimBStarted;

    if (SubwayTextureAnimAStarted) {
        EGSDisplayStopTextureAnimation(SubwayTextureAnimA);
        SubwayTextureAnimAStarted = 0;
    }
    if (SubwayTextureAnimBStarted) {
        EGSDisplayStopTextureAnimation(SubwayTextureAnimB);
        SubwayTextureAnimBStarted = 0;
    }
}

/* SUBWAY 0x80146CF0; authored name; prototype func_80141720 (flashlight setup; fog bitfields cleared in one byte). */
void sf_SubwayFlashlightSetup(sint32 near, sint32 far, sint32 a, sint32 b, sint32 c)
{
    struct SfSwFog { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 near : 1; uint8 shaking : 1; uint8 sound_01; uint8 opaque02[2]; };
    extern uint32 sf_subway_light_80149A54[6];
    extern sint32 sf_subway_light_param_80149A6C;
    extern sint32 sf_subway_near_80149ADC;
    extern sint32 sf_subway_far_80149AE0;
    extern struct SfSwFog sf_subway_fog_80149B00[];
    extern sint32 sf_subway_EGSDisplayFlashlightInit(uint32 *light);
    extern void sf_subway_EGSDisplayFlashlightParams(uint32 *light, sint32 a, sint32 b, sint32 c);

    sf_subway_EGSDisplayFlashlightInit(sf_subway_light_80149A54);
    sf_subway_EGSDisplayFlashlightParams(sf_subway_light_80149A54, a, b, c);
    sf_subway_light_param_80149A6C = 0x28;
    sf_subway_near_80149ADC = near;
    sf_subway_far_80149AE0 = far;
    sf_subway_fog_80149B00[0].count = 0;
    sf_subway_fog_80149B00[0].stopped = 0;
}

/* SUBWAY 0x8014860C; authored name; prototype func_8014277C (switch objective; retail XA 0x66). */
sint32 sf_SubwaySwitchObjectiveResult(sint16 id)
{
    struct SfSwState { uint8 keep0 : 2; uint8 switchUsed : 1; uint8 rest : 5; uint8 opaque01[3]; };
    struct SfSwObject { uint8 opaque00[48]; sint32 link_30; uint8 opaque34[24]; };
    extern struct SfSwState sf_subway_state_80149910[];
    sint32 ref;

    ref = ((struct SfSwObject *)gameObjectsInfo)[id].link_30;
    if ((ref != 666 ? gameObjectsModelInfo[gameObjectsInfo[ref].definition_00].class_00 : 666) != 11) {
        SysPlayXA(0x66, 0, 1);
        sf_subway_state_80149910[0].switchUsed = 1;
        LevelObjectiveComplete(2);
        return 1;
    }
    return 3;
}

/* SUBWAY 0x801486DC; authored name; prototype func_8014284C (watch the player near the point; re-queued every 5 ticks). */
void sf_SubwayWatchPlayer(void *object)
{
    struct SfSwVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfSwMove { struct SfSwVec pos_00; };
    struct SfSwHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfSwRuntime { uint8 flags_00; uint8 opaque01[11]; struct SfSwMove *move_0c; uint8 opaque10[8]; struct SfSwHealth *health_18; };
    extern struct SfSwRuntime *sf_subway_gObjPlayer_80116B9C;
    extern struct SfSwVec sf_subway_point_801498FC;
    extern void sf_subway_EGSGeometry_GetFuzzyXZDistancePoint2Point(struct SfSwVec *a, struct SfSwVec *b, sint32 *dist);
    extern void sf_subway_func_80148CBC(struct SfSwRuntime *rt, struct SfSwVec *pos);
    extern void sf_subway_SysExeTickQueueTimer(void (*fn)(void *object), sint32 delay, void *object);
    struct SfSwRuntime *rt = (struct SfSwRuntime *)object;
    struct SfSwVec pos;
    sint32 dist;

    if (!(rt->flags_00 & 0x20) && rt->health_18->health_08 > 0) {
        if (rt->flags_00 & 0x40) {
            pos = sf_subway_gObjPlayer_80116B9C->move_0c->pos_00;
            sf_subway_EGSGeometry_GetFuzzyXZDistancePoint2Point(&pos, &sf_subway_point_801498FC, &dist);
            if (dist < 0xA0) {
                sf_subway_func_80148CBC(rt, &pos);
            }
        }
        if (!(rt->flags_00 & 0x20)) {
            sf_subway_SysExeTickQueueTimer(sf_SubwayWatchPlayer, 5, rt);
        }
    }
}

/* SUBWAY 0x80146FF8; authored name; prototype func_80141DB8 (train flags of the head car vertically nearest the player). The host guest reads the same guest RAM. */
uint8 sf_SubwayNearestTrainFlags(void)
{
#ifdef SF_PS1_MATCHING
    struct SfSwFog { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 near : 1; uint8 shaking : 1; uint8 sound_01; uint8 opaque02[2]; };
    struct SfSwVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfSwMove { struct SfSwVec pos_00; };
    struct SfSwFrame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfSwAnim { uint8 opaque00[12]; struct SfSwFrame *frame_0c; };
    struct SfSwTrain { uint8 flags_00; uint8 flags_01; uint8 opaque02[6]; struct SfSwAnim *anim_08; };
    struct SfSwPlayer { uint8 opaque00[12]; struct SfSwMove *move_0c; };
    struct SfSwObject { uint8 opaque00[52]; struct SfSwTrain *gobj_34; uint8 opaque38[20]; };
    extern struct SfSwPlayer *sf_subway_gObjPlayer_80116B9C;
    extern uint16 sf_subway_train_ids_80149AF8[2];
    extern struct SfSwFog sf_subway_fog_80149B00[];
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
    pos = sf_subway_gObjPlayer_80116B9C->move_0c->pos_00;
    for (; i < sf_subway_fog_80149B00[0].count; i++) {
        head = ((struct SfSwObject *)gameObjectsInfo)[sf_subway_train_ids_80149AF8[i]].gobj_34;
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
    /* Host build: the same search on guest RAM (gObjPlayer 0x80116B9C, train head ids 0x80149AF8,
     * train count bits 0-1 of 0x80149B00, 0x4C-byte gameObjectsInfo records, runtime at +0x34). */
    uint32 objects = *SF_DRAFT_PTR(uint32, 0x80115CCCu);
    uint32 player = *SF_DRAFT_PTR(uint32, 0x80116B9Cu);
    sint32 posY = *SF_DRAFT_PTR(sint32, *SF_DRAFT_PTR(uint32, player + 0xCu) + 4u);
    uint32 best = 0;
    sint32 bestDist = 0x7FFFFFFF;
    sint32 dist;
    uint32 head;
    int i;

    for (i = 0; i < (*SF_DRAFT_PTR(uint8, 0x80149B00u) & 3); i++) {
        head = *SF_DRAFT_PTR(uint32, objects + (uint32)SF_DRAFT_PTR(uint16, 0x80149AF8u)[i] * 0x4Cu + 0x34u);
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

/* SUBWAY 0x80147E48; authored name; prototype func_80141FC4 (player hits a cop: one-time CBDC agent marker; retail adds the 666 check). */
void sf_SubwayCopDamaged(sint16 id, sint16 by)
{
    struct SfSwFlags { uint8 npcDead : 1; uint8 crateDead : 1; uint8 switchUsed : 1; uint8 inTunnel : 1; uint8 agentMarked : 1; uint8 rest : 3; uint8 opaque01[3]; };
    extern struct SfSwFlags sf_subway_flags_80149910[];
    extern char *sf_subway_gCBCDAgentMsg_80116320;
    extern sint16 sf_subway_level_80130C88;
    extern uint16 sf_subway_TextAddMarker(uint16 marker, char *str, sint32 ticks, void *sprites);
    extern void sf_subway_NPCCopDamagedCallback(sint16 id, sint16 by);
    extern void sf_subway_ObjectBombDamagedCallback(sint16 id, sint16 by);

    if (by == gPlayerOffset) {
        if (!sf_subway_flags_80149910[0].agentMarked && sf_subway_level_80130C88 == 0
            && (id != 666 ? gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 : 666) == 53) {
            sf_subway_flags_80149910[0].agentMarked = 1;
            sf_subway_TextAddMarker(id, sf_subway_gCBCDAgentMsg_80116320, 0x28, 0);
        }
        sf_subway_NPCCopDamagedCallback(id, by);
        sf_subway_ObjectBombDamagedCallback(id, by);
    }
}

/* SUBWAY 0x80147F5C; authored name; prototype func_801420D8 (a moving train kills the guards it touches). */
void sf_SubwayTrainHitGuards(void *object, sint16 by)
{
    struct SfSwVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfSwFrame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfSwAnim { uint8 opaque00[12]; struct SfSwFrame *frame_0c; };
    struct SfSwHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfSwRuntime { uint8 flags_00; uint8 opaque01; sint16 id_02; uint8 opaque04[4]; struct SfSwAnim *anim_08;
                         uint8 opaque0c[12]; struct SfSwHealth *health_18; uint8 opaque1c[7]; uint8 flags_23; };
    struct SfSwDisplayObj { uint8 opaque00[12]; struct SfSwFrame *frame_0c; uint8 opaque10[4]; uint16 idFlags_14; };
    struct SfSwNode { struct SfSwDisplayObj *data_00; uint8 opaque04[4]; struct SfSwNode *next_08; };
    struct SfSwDisplay { uint8 opaque00[140]; struct SfSwNode *objects_8c; };
    struct SfSwObject { uint8 opaque00[52]; struct SfSwRuntime *gobj_34; uint8 opaque38[20]; };
    extern void *sf_subway_gCamera_80115D84;
    extern void sf_subway_CameraGetDisplay(void *camera, struct SfSwDisplay **display);
    extern void sf_subway_EGSGeometry_GetFuzzyDistancePoint2Point(struct SfSwVec *a, struct SfSwVec *b, sint32 *dist);
    extern void sf_subway_DamageGOBJ(sint32 a, sint16 by, sint16 id, sint32 health, sint32 kind);
    struct SfSwRuntime *rt = (struct SfSwRuntime *)object;
    struct SfSwVec pos;
    struct SfSwVec other;
    struct SfSwDisplay *display;
    sint32 dist;
    struct SfSwNode *node;
    struct SfSwDisplayObj *obj;
    struct SfSwFrame *frame;
    struct SfSwRuntime *guard;
    sint32 id;
    uint16 flags;

    if (!(rt->flags_00 & 0x80)) {
        pos.vx = rt->anim_08->frame_0c->x_14;
        pos.vy = rt->anim_08->frame_0c->y_18;
        pos.vz = rt->anim_08->frame_0c->z_1c;
        pos.vy = -pos.vy;
        sf_subway_CameraGetDisplay(sf_subway_gCamera_80115D84, &display);
        for (node = display->objects_8c; node != 0; node = node->next_08) {
            obj = node->data_00;
            flags = obj->idFlags_14;
            frame = obj->frame_0c;
            if ((flags & 0x2000) && rt->id_02 != (id = flags & 0x3FF) && id != 666
                && gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 == 77) {
                guard = ((struct SfSwObject *)gameObjectsInfo)[id].gobj_34;
                if (guard->health_18->health_08 > 0) {
                    other.vx = frame->x_14;
                    other.vy = frame->y_18;
                    other.vz = frame->z_1c;
                    other.vy = -other.vy;
                    sf_subway_EGSGeometry_GetFuzzyDistancePoint2Point(&other, &pos, &dist);
                    if (dist < 0x20 && !(guard->flags_00 & 0x80)) {
                        guard->flags_00 |= 0x80;
                        sf_subway_DamageGOBJ(-1, by, id, guard->health_18->health_08, 0xF);
                        guard->flags_23 |= 2;
                    }
                }
            }
        }
    }
}

/* SUBWAY 0x80148BAC; authored name; prototype func_80142B6C (tunnel zone: fog, scrim and texture animations; retail calls 0x80147C68 / 0x80147B68(0)). */
void sf_SubwayTunnelZone(sint16 id, sint32 type)
{
    struct SfSwFlags { uint8 npcDead : 1; uint8 crateDead : 1; uint8 switchUsed : 1; uint8 inTunnel : 1; uint8 agentMarked : 1; uint8 rest : 3; uint8 opaque01[3]; };
    struct SfSwLevData { uint8 opaque00; uint8 fogArg_01; sint16 fogDist_02; };
    struct SfSwObject { uint8 opaque00[40]; sint32 pathStart_28; uint8 opaque2c[32]; };
    extern struct SfSwLevData *sf_subway_gLevData_80116A60;
    extern struct SfSwFlags sf_subway_flags_80149910[];
    extern void sf_subway_GameCameraSetScrimOnFlag(uint8 on);
    extern void sf_subway_GameCameraSetScrimScrollRate(sint32 rate);
    extern void sf_subway_SubwayStartTextureAnimations(void);
    extern void sf_subway_SubwayStopTextureAnimations(void);
    extern void sf_subway_func_80147C68(void);
    extern void sf_subway_func_80147B68(sint32 arg);

    if (((struct SfSwObject *)gameObjectsInfo)[id].pathStart_28 == 1) {
        sf_subway_flags_80149910[0].inTunnel = 0;
        EGSDisplaySetTerrainFog(sf_subway_gLevData_80116A60->fogDist_02, sf_subway_gLevData_80116A60->fogArg_01);
        sf_subway_GameCameraSetScrimOnFlag(1);
        sf_subway_GameCameraSetScrimScrollRate(0);
        sf_subway_SubwayStartTextureAnimations();
        sf_subway_func_80147C68();
    } else {
        sf_subway_flags_80149910[0].inTunnel = 1;
        EGSDisplaySetTerrainFog(0x384, sf_subway_gLevData_80116A60->fogArg_01);
        sf_subway_GameCameraSetScrimOnFlag(0);
        sf_subway_GameCameraSetScrimScrollRate(1);
        sf_subway_SubwayStopTextureAnimations();
        sf_subway_func_80147B68(0);
    }
}

/* SUBWAY 0x801484CC; authored name; no prototype counterpart paired (level exit check: XA 0x10F when objectives 1, 0 and 3 are done). */
sint32 sf_SubwayExitCheck(void)
{
    struct SfSwObjectives { uint8 opaque00[16]; sint32 completed_10; };
    extern uint8 sf_subway_mission_failed_80116B24;
    extern struct SfSwObjectives *sf_subway_gObjectives_8011699C;
    extern void sf_subway_SysPlayXA(sint32 track, sint32 entity, sint32 force);
    extern void sf_subway_LevelReportMissionFailed(void);
#define SF_SW_DONE(n) (sf_subway_gObjectives_8011699C != 0 ? (sf_subway_gObjectives_8011699C->completed_10 & (1 << (n))) : 0)

    if (!sf_subway_mission_failed_80116B24 && SF_SW_DONE(1) && SF_SW_DONE(0) && SF_SW_DONE(3)) {
        sf_subway_SysPlayXA(0x10F, 0, 1);
        return 1;
    }
    sf_subway_LevelReportMissionFailed();
    return 0;
#undef SF_SW_DONE
}

/* SUBWAY 0x80147A18; authored name; prototype counterpart of the object group reset (positions restored, optional message 10). */
void sf_SubwayResetGroup(sint32 group, uint8 post)
{
    struct SfSwPos { sint32 v[4]; };
    struct SfSwMove { uint8 opaque000[356]; sint32 a_164; sint32 b_168; sint32 c_16c; };
    struct SfSwAnim { uint8 opaque00[12]; void *frame_0c; };
    struct SfSwRuntime { uint8 flags_00; uint8 opaque01[7]; struct SfSwAnim *anim_08; struct SfSwMove *move_0c; };
    struct SfSwObject { uint8 opaque00[52]; struct SfSwRuntime *gobj_34; uint8 opaque38[20]; };
    extern struct SfSwObject *sfSwInfo __asm__("gameObjectsInfo");
    extern uint16 sf_subway_group_ids_80149AE4[][5];
    extern struct SfSwPos sf_subway_group_pos_801499B4[][5];
    extern uint8 sf_subway_group_count_80149AFC[];
    extern void sf_subway_SysPostMessage(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, sint32 g, sint32 h);
    extern void sf_subway_EGSFrameSetPosition(void *frame, sint32 a, struct SfSwPos *pos);
    struct SfSwRuntime *rt;
    uint16 id;
    sint32 i;

    for (i = 0; i < sf_subway_group_count_80149AFC[group]; i++) {
        id = sf_subway_group_ids_80149AE4[group][i];
        rt = sfSwInfo[id].gobj_34;
        rt->flags_00 |= 8;
        sf_subway_EGSFrameSetPosition(rt->anim_08->frame_0c, 0, &sf_subway_group_pos_801499B4[group][i]);
        rt->move_0c->a_164 = 0;
        rt->move_0c->c_16c = 0;
        rt->move_0c->b_168 = 0;
        if (post) {
            sf_subway_SysPostMessage(10, 4, id, id, 0, 0, 0, 0);
        }
    }
}

/* SUBWAY 0x80146DA0; authored name; prototype MAP name AnimateMemCardScreen at the counterpart address is a stale label: builds a train from its head car, recording car ids and start positions for each linked car (state 7). */
void sf_SubwayBuildTrain(void *object)
{
    struct SfSwFog { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 rest : 3; uint8 opaque01[3]; };
    struct SfSwPos { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfSwFrame { uint8 opaque00[20]; sint32 x_14; sint32 y_18; sint32 z_1c; };
    struct SfSwAnim { uint8 opaque00[12]; struct SfSwFrame *frame_0c; };
    struct SfSwRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; uint8 opaque04[4]; struct SfSwAnim *anim_08; uint8 opaque0c[22]; uint8 state_22; };
    struct SfSwObject { uint8 opaque00[48]; sint16 link_30; uint8 opaque32[2]; struct SfSwRuntime *gobj_34; uint8 opaque38[20]; };
#ifdef SF_PS1_MATCHING
    extern struct SfSwObject *sfSwInfo __asm__("gameObjectsInfo");
#else
#define sfSwInfo (*(struct SfSwObject * *)sf_draft_guest_ptr(0x80115CCCu))
#endif
#ifdef SF_PS1_MATCHING
    extern sint32 sf_subway_count_80116A5C;
#else
#define sf_subway_count_80116A5C (*(sint32 *)sf_draft_guest_ptr(0x80116A5Cu))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfSwPos sf_subway_group_pos_801499B4[][5];
#else
#define sf_subway_group_pos_801499B4 ((struct SfSwPos (*)[5])sf_draft_guest_ptr(0x801499B4u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint16 sf_subway_group_ids_80149AE4[][5];
#else
#define sf_subway_group_ids_80149AE4 ((uint16 (*)[5])sf_draft_guest_ptr(0x80149AE4u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint16 sf_subway_train_ids_80149AF8[2];
#else
#define sf_subway_train_ids_80149AF8 ((uint16 *)sf_draft_guest_ptr(0x80149AF8u))
#endif
#ifdef SF_PS1_MATCHING
    extern uint8 sf_subway_group_count_80149AFC[];
#else
#define sf_subway_group_count_80149AFC ((uint8 *)sf_draft_guest_ptr(0x80149AFCu))
#endif
#ifdef SF_PS1_MATCHING
    extern struct SfSwFog sf_subway_fog_80149B00[];
#else
#define sf_subway_fog_80149B00 ((struct SfSwFog *)sf_draft_guest_ptr(0x80149B00u))
#endif
    struct SfSwRuntime *rt = (struct SfSwRuntime *)object;
    struct SfSwRuntime *other;
    struct SfSwObject *info;
    int n;
    int i;
    sint16 ref;
    uint8 found;

    n = 0;
    sf_subway_fog_80149B00[0].current = 0;
    sf_subway_train_ids_80149AF8[sf_subway_fog_80149B00[0].count] = rt->id_02;
    rt->flags_01 = sf_subway_fog_80149B00[0].count;
    do {
        sf_subway_group_ids_80149AE4[sf_subway_fog_80149B00[0].count][n] = rt->id_02;
        (*(sf_subway_group_pos_801499B4[0] + sf_subway_fog_80149B00[0].count * 5 + n)).vx = rt->anim_08->frame_0c->x_14;
        found = 0;
        (*(sf_subway_group_pos_801499B4[0] + sf_subway_fog_80149B00[0].count * 5 + n)).vy = rt->anim_08->frame_0c->y_18;
        (*(sf_subway_group_pos_801499B4[0] + sf_subway_fog_80149B00[0].count * 5 + n)).vz = rt->anim_08->frame_0c->z_1c;
        (*(sf_subway_group_pos_801499B4[0] + sf_subway_fog_80149B00[0].count * 5 + n)).vy = -(*(sf_subway_group_pos_801499B4[0] + sf_subway_fog_80149B00[0].count * 5 + n)).vy;
        info = sfSwInfo;
        for (i = 0; i < sf_subway_count_80116A5C; i++, info++) {
            other = info->gobj_34;
            if (other != 0 && other->state_22 == 7) {
                ref = sfSwInfo[other->id_02].link_30;
                if (ref != -1 && sfSwInfo[ref].gobj_34 == rt) {
                    rt = other;
                    found = 1;
                    rt->flags_01 = sf_subway_fog_80149B00[0].count;
                    break;
                }
            }
        }
        n++;
    } while (found);
    sf_subway_group_count_80149AFC[sf_subway_fog_80149B00[0].count] = (uint8)n;
    sf_subway_fog_80149B00[0].count++;
#ifndef SF_PS1_MATCHING
#undef sf_subway_count_80116A5C
#undef sf_subway_group_pos_801499B4
#undef sf_subway_group_ids_80149AE4
#undef sf_subway_train_ids_80149AF8
#undef sf_subway_group_count_80149AFC
#undef sf_subway_fog_80149B00
#undef sfSwInfo
#endif
}

/* SUBWAY 0x80147B68; authored name; prototype func_80141B3C counterpart (marks the trains stopped and puts every train back at its start; retail adds the post argument and the car flag 8 test). */
void sf_SubwayParkTrains(uint8 post)
{
    struct SfSwFog { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 near : 1; uint8 shaking : 1; uint8 sound_01; uint8 opaque02[2]; };
    struct SfSwRuntime { uint8 flags_00; };
    struct SfSwObject { uint8 opaque00[52]; struct SfSwRuntime *gobj_34; uint8 opaque38[20]; };
    extern struct SfSwObject *sfSwInfo __asm__("gameObjectsInfo");
    extern uint16 sf_subway_group_ids_80149AE4[][5];
    extern struct SfSwFog sf_subway_fog_80149B00[];
    extern void sf_subway_SubwayResetGroup(sint32 group, uint8 post);
    int i;

    if (!sf_subway_fog_80149B00[0].stopped) {
        sf_subway_fog_80149B00[0].near = 0;
        sf_subway_fog_80149B00[0].shaking = 0;
        sf_subway_fog_80149B00[0].sound_01 &= ~1;
        sf_subway_fog_80149B00[0].stopped = 1;
        for (i = 0; i < sf_subway_fog_80149B00[0].count; i++) {
            sf_subway_SubwayResetGroup(i, post || !(sfSwInfo[sf_subway_group_ids_80149AE4[i][0]].gobj_34->flags_00 & 8));
        }
    }
}

/* SUBWAY 0x80147C68; authored name; prototype func_80141BC8 counterpart (releases the trains: clears near/shake state, retail also clears car flag 8 on every car). */
void sf_SubwayReleaseTrains(void)
{
    struct SfSwFog { uint8 count : 2; uint8 current : 2; uint8 stopped : 1; uint8 reverse : 1; uint8 near : 1; uint8 shaking : 1; uint8 sound_01; uint8 opaque02[2]; };
    struct SfSwRuntime { uint8 flags_00; };
    struct SfSwObject { uint8 opaque00[52]; struct SfSwRuntime *gobj_34; uint8 opaque38[20]; };
    extern struct SfSwObject *sfSwInfo __asm__("gameObjectsInfo");
    extern uint8 sf_subway_shake_80149A94[68];
    extern uint16 sf_subway_group_ids_80149AE4[][5];
    extern uint8 sf_subway_group_count_80149AFC[];
    extern struct SfSwFog sf_subway_fog_80149B00[];
    extern void sf_subway_GameCameraShakeStop(uint8 *shake);
    int t;
    int i;

    if (sf_subway_fog_80149B00[0].stopped) {
        if (sf_subway_fog_80149B00[0].near) {
            sf_subway_fog_80149B00[0].near = 0;
        }
        if (sf_subway_fog_80149B00[0].shaking) {
            sf_subway_fog_80149B00[0].shaking = 0;
            sf_subway_GameCameraShakeStop(sf_subway_shake_80149A94);
        }
        sf_subway_fog_80149B00[0].stopped = 0;
        for (t = 0; t < sf_subway_fog_80149B00[0].count; t++) {
            for (i = 0; i < sf_subway_group_count_80149AFC[t]; i++) {
                sfSwInfo[sf_subway_group_ids_80149AE4[t][i]].gobj_34->flags_00 &= ~8;
            }
        }
    }
}

/* SUBWAY 0x801487C4; authored name; prototype func_80142934 counterpart (quip check: quip 0x61 schedules SubwayWatchPlayer, quip 0x6F sets objective flag 0x10; retail asks SysSoundIsThisRightQuip). */
sint32 sf_SubwayQuipCheck(sint16 id)
{
    struct SfSwSysInfo { sint16 level; uint8 opaque02[30]; };
    struct SfSwObjectives { uint8 opaque00[28]; sint32 flags_1c; };
    struct SfSwObject { uint8 opaque00[40]; sint32 xa_28; sint32 opaque2c; sint32 ref_30; uint8 opaque34[24]; };
    extern struct SfSwSysInfo sf_subway_gSysInfo_80130C88;
    extern struct SfSwObjectives *sf_subway_gObjectives_8011699C;
    extern void *sf_subway_comm_8014990C;
    extern uint8 sf_subway_SysSoundIsThisRightQuip(sint32 level, sint32 quip, sint32 xa);
    extern void sf_subway_SysExeTickQueueTimer(void (*fn)(void *object), sint32 delay, void *object);
    extern void sf_subway_SubwayWatchPlayer(void *object);
    struct SfSwObject *info;
    uint8 ret;
    sint32 n;

    ret = 1;
    info = (struct SfSwObject *)(id * sizeof(struct SfSwObject) + (uint32)gameObjectsInfo);
    if (info->ref_30 == -1) {
        n = info->xa_28;
        if (n >= 100) {
            n -= 100;
        }
        if (sf_subway_SysSoundIsThisRightQuip(sf_subway_gSysInfo_80130C88.level, 0x61, n)) {
            sf_subway_SysExeTickQueueTimer(sf_subway_SubwayWatchPlayer, 5, sf_subway_comm_8014990C);
            ret = 1;
        } else if (sf_subway_SysSoundIsThisRightQuip(sf_subway_gSysInfo_80130C88.level, 0x6F, n) && sf_subway_gObjectives_8011699C != 0) {
            sf_subway_gObjectives_8011699C->flags_1c |= 0x10;
        }
    }
    return ret;
}

/* SUBWAY 0x80147144; name TRAINObjDispatch (MrSapps/UnfilteredSyphon subway.c reconstruction, used as orientation; retail decides). Train car dispatcher (41-entry jump table 0x80146B6C): message 10 runs the near/pass checks against the player (camera shake, train song, headlight frame), path handling and the reset/place of the train line; messages 5/6 remove/add the collision boxes, 26 crushes the player, 41/42 save/restore the flags, 2 creates the car. FORCED (duplicate_alias): see the FORCED comment in the body. */
void sf_TRAINObjDispatch(void *message)
{
    struct SfSwtVec { sint32 vx; sint32 vy; sint32 vz; };
    struct SfSwtMsg { uint16 id_00; uint8 opaque02[2]; sint32 from_04; sint32 to_08; void *data0_0c; void *data1_10; };
    struct SfSwtFrame { uint8 opaque00[20]; struct SfSwtVec pos_14; };
    struct SfSwtModel { uint8 opaque00[40]; uint32 flags_28; };
    struct SfSwtAnim { uint8 opaque00[9]; uint8 rate_09; uint8 flags_0a; uint8 opaque0b; struct SfSwtFrame *frame_0c; struct SfSwtModel *model_10; };
    struct SfSwtHealth { uint8 opaque00[8]; sint16 health_08; };
    struct SfSwtGobj { uint8 flags0_00; uint8 flags1_01; sint16 id_02; uint8 opaque04[4]; struct SfSwtAnim *anim_08; void *move_0c;
        uint8 opaque10[8]; struct SfSwtHealth *health_18; uint8 opaque1c[5]; uint8 unk_21; uint8 unk_22; };
    struct SfSwtObj { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; struct SfSwtGobj *runtime_34; uint8 opaque38[20]; };
    struct SfSwtType { sint16 type_00; uint8 opaque02[18]; };
    struct SfSwtFlags { uint8 low : 6; uint8 near : 1; uint8 shaking : 1; };
    struct SfSwtSound { uint8 playing : 1; uint8 rest : 7; uint8 pad[3]; };
    struct SfSwtTunnel { uint8 low : 3; uint8 in_tunnel : 1; uint8 rest : 4; };
    extern struct SfSwtObj *sf_swtrain_info;
    extern struct SfSwtType *sf_swtrain_models;
    extern struct SfSwtGobj *sf_swtrain_player_80116B9C;
    extern struct SfSwtFlags sf_swtrain_flags_80149B00[];
    extern uint8 sf_swtrain_sound_80149B01[];
    extern uint8 sf_swtrain_soundbyte_80149B01; /* FORCED: duplicate_alias - second (scalar) view of the sound flag byte; retail clears it with absolute lbu/sb while the set goes through the array (la) */
    extern struct SfSwtTunnel sf_swtrain_tunnel_80149910;
    extern uint16 sf_swtrain_cars_80149AE4[2][5];
    extern uint8 sf_swtrain_count_80149AFC[2];
    extern sint32 sf_swtrain_near_80149ADC;
    extern sint32 sf_swtrain_far_80149AE0;
    extern uint8 sf_swtrain_shake_80149A94[];
    extern uint8 sf_swtrain_shakeparm_801498DC[];
    extern sint32 sf_swtrain_light_80149A54;
    extern struct SfSwtFrame *sf_swtrain_frame_80149AD8;
    extern uint8 sf_swtrain_pathscale_8010B760[];
    extern sint32 sf_swtrain_playerid_80116AB0;
    extern sint32 SubwayNearestTrainFlags(void);
    extern sint32 sf_swtrain_FuzzyXZDistance(struct SfSwtVec *a, struct SfSwtVec *b);
    extern void sf_swtrain_GameCameraShakeStart(void *shake, sint32 a, sint32 b, void *parm, struct SfSwtFrame *frame, sint32 d);
    extern void sf_swtrain_SysPlaySong(sint32 a, sint32 song, sint32 b, sint32 c);
    extern void sf_swtrain_EGSDisplayFlashlightFrame(void *light, struct SfSwtFrame *frame, sint32 a);
    extern void sf_swtrain_EGSDisplayFlashlightOn(void *light);
    extern void sf_swtrain_GameCameraShakeStop(void *shake);
    extern void sf_swtrain_SysStopSong(sint32 a, sint32 song);
    extern void sf_swtrain_EGSDisplayFlashlightOff(void *light);
    extern void sf_swtrain_PathHandleEx(struct SfSwtGobj *gobj, void *scale, sint32 a, sint32 b, sint32 c, sint32 d, uint8 *out);
    extern void sf_swtrain_ResetGroup(sint32 group, sint32 mode);
    extern void sf_swtrain_SysPostMessage(sint32 kind, sint32 type, sint32 from, sint32 to, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_swtrain_CobjAddBulletCollisionBoxGobj(struct SfSwtGobj *gobj, sint32 a, sint32 b, sint32 c);
    extern void sf_swtrain_CobjAddCollisionBoxGobj(struct SfSwtGobj *gobj, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_swtrain_CobjRemoveBulletCollisionBoxGobj(struct SfSwtGobj *gobj);
    extern void sf_swtrain_CobjRemoveCollisionBoxGobj(struct SfSwtGobj *gobj);
    extern void sf_swtrain_crush_8006A330(struct SfSwtGobj *victim, struct SfSwtGobj *by, sint32 fx);
    extern void sf_swtrain_ParkTrains(sint32 mode);
    extern void LevelCreateGOBJ(sint32 id, sint32 mode);
    extern void InitAttachObjectPath(struct SfSwtGobj *gobj, sint32 mode);
    struct SfSwtMsg *msg = (struct SfSwtMsg *)message;
    struct SfSwtVec player;
    struct SfSwtVec car;
    struct SfSwtVec end;
    uint8 done;
    struct SfSwtGobj *rt;
    struct SfSwtGobj *last;
    struct SfSwtFrame *frame;
    sint32 dy;
    sint32 dist;
    sint16 type;
    struct SfSwtFlags *fl;
    rt = sf_swtrain_info[msg->to_08].runtime_34;
    type = rt->id_02 != 666 ? sf_swtrain_models[sf_swtrain_info[rt->id_02].model_00].type_00 : 666;
    switch (msg->id_00) {
    case 10:
        if (rt->move_0c == 0 || !(rt->flags0_00 & 8)) {
            break;
        }
        if (rt->flags1_01 == SubwayNearestTrainFlags()) {
            if (sf_swtrain_info[rt->id_02].ref_30 == -1) {
                player.vx = sf_swtrain_player_80116B9C->anim_08->frame_0c->pos_14.vx;
                player.vy = sf_swtrain_player_80116B9C->anim_08->frame_0c->pos_14.vy;
                player.vz = sf_swtrain_player_80116B9C->anim_08->frame_0c->pos_14.vz;
                player.vy = -player.vy;
                if (!sf_swtrain_flags_80149B00[0].near) {
                    frame = rt->anim_08->frame_0c;
                    last = sf_swtrain_info[sf_swtrain_cars_80149AE4[rt->flags1_01][sf_swtrain_count_80149AFC[rt->flags1_01] - 1]].runtime_34;
                    car.vx = frame->pos_14.vx;
                    car.vy = frame->pos_14.vy;
                    car.vz = frame->pos_14.vz;
                    car.vy = -car.vy;
                    end.vx = last->anim_08->frame_0c->pos_14.vx;
                    end.vy = last->anim_08->frame_0c->pos_14.vy;
                    end.vz = last->anim_08->frame_0c->pos_14.vz;
                    end.vy = -end.vy;
                    dy = player.vy - car.vy;
                    if (dy < 0) {
                        dy = -dy;
                    }
                    if (dy < 0x460) {
                        dist = sf_swtrain_FuzzyXZDistance(&player, &car);
                        if (dist < sf_swtrain_near_80149ADC) {
                            if (dist < sf_swtrain_FuzzyXZDistance(&player, &end)) {
                                sf_swtrain_flags_80149B00[0].near = 1;
                                if (!sf_swtrain_flags_80149B00[0].shaking && sf_swtrain_tunnel_80149910.in_tunnel) {
                                    sf_swtrain_flags_80149B00[0].shaking = 1;
                                    sf_swtrain_GameCameraShakeStart(sf_swtrain_shake_80149A94, -1, 1, sf_swtrain_shakeparm_801498DC,
                                        sf_swtrain_info[sf_swtrain_cars_80149AE4[rt->flags1_01][2]].runtime_34->anim_08->frame_0c, 0);
                                }
                                ((struct SfSwtSound *)sf_swtrain_sound_80149B01)->playing = 1;
                                sf_swtrain_SysPlaySong(0, 24, 0, 0);
                                sf_swtrain_frame_80149AD8 = frame;
                                sf_swtrain_EGSDisplayFlashlightFrame(&sf_swtrain_light_80149A54, frame, 0);
                                sf_swtrain_EGSDisplayFlashlightOn(&sf_swtrain_light_80149A54);
                            }
                        }
                    }
                }
            } else if (sf_swtrain_flags_80149B00[0].near) {
                if (rt == sf_swtrain_info[sf_swtrain_cars_80149AE4[rt->flags1_01][sf_swtrain_count_80149AFC[rt->flags1_01] - 1]].runtime_34) {
                    last = sf_swtrain_info[sf_swtrain_cars_80149AE4[rt->flags1_01][0]].runtime_34;
                    frame = last->anim_08->frame_0c;
                    end.vx = frame->pos_14.vx;
                    end.vy = frame->pos_14.vy;
                    end.vz = frame->pos_14.vz;
                    end.vy = -end.vy;
                    car.vx = rt->anim_08->frame_0c->pos_14.vx;
                    car.vy = rt->anim_08->frame_0c->pos_14.vy;
                    car.vz = rt->anim_08->frame_0c->pos_14.vz;
                    car.vy = -car.vy;
                    player.vx = sf_swtrain_player_80116B9C->anim_08->frame_0c->pos_14.vx;
                    player.vy = sf_swtrain_player_80116B9C->anim_08->frame_0c->pos_14.vy;
                    player.vz = sf_swtrain_player_80116B9C->anim_08->frame_0c->pos_14.vz;
                    player.vy = -player.vy;
                    dy = player.vy - car.vy;
                    if (dy < 0) {
                        dy = -dy;
                    }
                    if (dy < 0x460) {
                        dist = sf_swtrain_FuzzyXZDistance(&player, &car);
                    } else {
                        dist = sf_swtrain_near_80149ADC + 1;
                    }
                    if (dy >= 0x460 || (dist >= sf_swtrain_far_80149AE0 && dist < sf_swtrain_FuzzyXZDistance(&player, &end))) {
                        sf_swtrain_flags_80149B00[0].near = 0;
                        if (sf_swtrain_flags_80149B00[0].shaking) {
                            sf_swtrain_flags_80149B00[0].shaking = 0;
                            sf_swtrain_GameCameraShakeStop(sf_swtrain_shake_80149A94);
                        }
                        sf_swtrain_soundbyte_80149B01 &= ~1;
                        sf_swtrain_SysStopSong(0, 24);
                        sf_swtrain_EGSDisplayFlashlightOff(&sf_swtrain_light_80149A54);
                    }
                }
            }
        }
        sf_swtrain_PathHandleEx(rt, sf_swtrain_pathscale_8010B760, 2, 0, -1, -1, &done);
        if (sf_swtrain_info[rt->id_02].ref_30 == -1 && done) {
            sf_swtrain_ResetGroup(rt->flags1_01, 0);
        }
        if (rt->flags0_00 & 8) {
            sf_swtrain_SysPostMessage(10, 4, rt->id_02, rt->id_02, 0, 0, 0, 0);
        }
        break;    case 6:
        sf_swtrain_CobjAddBulletCollisionBoxGobj(rt, 1, 0, 0);
        sf_swtrain_CobjAddCollisionBoxGobj(rt, 1, 0, 1, sf_swtrain_info[rt->id_02].ref_30 != -1);
        rt->flags0_00 |= 0x40;
        break;
    case 5:
        sf_swtrain_CobjRemoveBulletCollisionBoxGobj(rt);
        sf_swtrain_CobjRemoveCollisionBoxGobj(rt);
        rt->flags0_00 &= ~0x40;
        break;
    case 26:
        if (sf_swtrain_player_80116B9C->health_18->health_08 > 0 && sf_swtrain_playerid_80116AB0 == msg->from_04) {
            sf_swtrain_crush_8006A330(sf_swtrain_player_80116B9C, rt, 96);
        }
        break;
    case 18:
        if (!(rt->flags0_00 & 8) && type == 30) {
            sf_swtrain_ParkTrains(0);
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
        rt->unk_21 = 0x96;
        break;
    }
}

/* SUBWAY 0x80148168; authored name (SUBWAY counterpart of PARK ParkObjectKilled). Destroyed-object callback: the hostage NPC (sets the npc-dead flag and completes the objective once the crate is gone too), cops (NPCCopKilledWashington with the objective result), guards killed by a train or by weapon 6/7 or a class-1 weapon (SubwayTrainHitGuards), bombs, the detonator (mission failed, big explosion, fire wave, kill everyone) and the crate. FORCED (asm_barrier, shaping_local): see the FORCED comments in the body. */
void sf_SubwayObjectKilled(sint16 id, sint16 by, sint32 arg2, sint32 arg3)
{
    struct SfSwFlags { uint8 npcDead : 1; uint8 crateDead : 1; uint8 switchUsed : 1; uint8 inTunnel : 1; uint8 agentMarked : 1; uint8 rest : 3; uint8 opaque01[3]; };
    struct SfSwVec { sint32 vx; sint32 vy; sint32 vz; sint32 pad; };
    struct SfSwWeapon { uint32 flags_00; uint8 opaque04[28]; };
    struct SfSwRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; uint8 opaque04[30]; uint8 npcState_22; uint8 flags_23; };
    struct SfSwObject { uint8 opaque00[36]; union { uint8 weapon; uint32 flags; } u_24; uint8 opaque28[8]; sint16 ref_30; uint8 opaque32[2]; struct SfSwRuntime *gobj_34; uint8 opaque38[20]; };
    extern sint16 sf_subway_npc_id_80116AAE;
    extern uint8 sf_subway_detonated_80116960;
    extern uint8 sf_subway_mission_failed_80116B24;
    extern uint16 sf_subway_current_weapon_80115FB8;
    extern struct SfSwWeapon sf_subway_weapon_info_8010C390[];
    extern struct SfSwFlags sf_subway_flags_80149910[];
    extern sint16 sf_subway_SubwayObjectiveResult(sint32 objective);
    extern void sf_subway_NPCCopKilledWashington(sint16 id, sint16 by, sint16 ref, sint32 zero, sint16 result);
    extern void sf_subway_SubwayTrainHitGuards(void *object, sint16 by);
    extern void sf_subway_ObjectBombDeath(sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_subway_ParticleFireWaveDeath(void);
    extern void sf_subway_DamageKillAllPeople(sint32 by, sint32 kind);
    extern void sf_subway_SysPlayXA(sint32 track, sint32 entity, sint32 force);
    extern void sf_subway_LevelObjectiveComplete(sint32 objective);
    struct SfSwVec pos;
    struct SfSwRuntime *rt;
    struct SfSwRuntime *attacker;
    sint32 type;
    sint16 ref;
    uint16 weapon;
    sint32 bits;

    rt = ((struct SfSwObject *)gameObjectsInfo)[id].gobj_34;
    {
        /* FORCED: shaping_local - the block temp t (class_00 is already sint16, 666 fits) is a no-op in C; it makes retail's
           lhu + shared sll/sra 16 after the ternary join. Writing the ternary straight into type: 860/868 bytes, 35/217 words
           (also with a (sint16) cast); declaring type as sint16 instead: 868/868, 210/217 words. */
        sint16 t = id != 666 ? gameObjectsModelInfo[gameObjectsInfo[id].definition_00].class_00 : 666;
        type = t;
    }
    if (type == 1) {
        if (id == sf_subway_npc_id_80116AAE && !sf_subway_detonated_80116960) {
            sf_subway_flags_80149910[0].npcDead = 1;
            if (sf_subway_flags_80149910[0].crateDead) {
                sf_subway_SysPlayXA(0x62, 0, 1);
                sf_subway_LevelObjectiveComplete(0);
            }
        }
    } else if (type == 53) {
        if (!sf_subway_detonated_80116960) {
            ref = ((struct SfSwObject *)gameObjectsInfo)[id].ref_30;
            sf_subway_NPCCopKilledWashington(id, by, ref, 0, sf_subway_SubwayObjectiveResult(ref));
        }
    } else if (type == 77) {
        if (by != -1) {
            if (by != gPlayerOffset) {
                attacker = ((struct SfSwObject *)gameObjectsInfo)[by].gobj_34;
                if (rt->npcState_22 == 2) {
                    type = attacker->id_02;
                    weapon = ((struct SfSwObject *)gameObjectsInfo)[type].u_24.weapon;
                    if (((struct SfSwObject *)gameObjectsInfo)[type].u_24.weapon == 0) {
                        bits = ((struct SfSwObject *)gameObjectsInfo)[type].u_24.flags & 0x3000;
                        if (bits != 0x1000) {
                            weapon = bits == 0x2000 ? 0x14 : 0;
                        } else {
                            weapon = 0x13;
                        }
                    }
                } else {
                    weapon = 0;
                }
            } else {
                weapon = sf_subway_current_weapon_80115FB8;
            }
            /* FORCED: asm_barrier - hides the 16-bit range of weapon so the (uint16)(weapon - 6) < 2 test keeps retail's andi 0xffff (natural best 864/868: identical except that andi) */
            __asm__("" : "=r"(weapon) : "0"(weapon));
            if (((sf_subway_weapon_info_8010C390[(sint16)weapon].flags_00 >> 8) & 7) == 1 || (uint16)(weapon - 6) < 2) {
                sf_subway_SubwayTrainHitGuards(rt, by);
            }
        }
    } else if (type == 46) {
        if (!(rt->flags_01 & 0x80)) {
            sf_subway_ObjectBombDeath(1, 0x6B, 0, arg3);
        }
    } else if (type == 88) {
        sf_subway_mission_failed_80116B24 = 1;
        sf_subway_detonated_80116960 = 1;
        ObjectBigExplosionFX(id, &pos, 0x1000, 5, 10);
        sf_subway_ParticleFireWaveDeath();
        sf_subway_DamageKillAllPeople(gPlayerOffset, 0x11);
    } else if (type == 5) {
        sf_subway_flags_80149910[0].crateDead = 1;
        if (sf_subway_flags_80149910[0].npcDead) {
            sf_subway_SysPlayXA(0x62, 0, 1);
            sf_subway_LevelObjectiveComplete(0);
        }
    }
}

/* SUBWAY 0x80148ED0; prototype SIPHON.MAP name iSubwayInit (prototype subway.c func_80142E90 at the iSubwayInit address; MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Level init: platform texture animations, objective flags, viral radar, flashlight, objectives and level callbacks, then the object scan (target NPC, cars, platform bump, train build, switches, quip timer, zoom object, virus, crate position, bomb/cop innocents count, fog zones), parked trains, the active fog zone and the target NPC name. Retail adds the zoom object (pathStart 5), the right-quip check (SysSoundIsThisRightQuip) and the computer callback, and parks trains with an argument. The flag byte is reached through an unsized array view (retail keeps its address in a register). */
void sf_iSubwayInit(void)
{
    struct SfSwFlags { uint8 npcDead : 1; uint8 crateDead : 1; uint8 switchUsed : 1; uint8 bit3 : 1; uint8 agentMarked : 1; };
    struct SfSwVec { sint32 x, y, z, pad; };
    struct SfSwTexAnim { uint8 opaque00[9]; uint8 unk09; };
    struct SfSwHealth { uint8 opaque00[8]; sint16 health; };
    struct SfSwFrame { uint8 opaque00[20]; sint32 pos[3]; };
    struct SfSwModel { uint8 opaque00[20]; sint32 unk14; };
    struct SfSwAnim { uint8 opaque00[8]; uint8 unk08; uint8 opaque09[3]; struct SfSwFrame *frame; struct SfSwModel *model; };
    struct SfSwNpc { uint8 opaque00[71]; uint8 nameMsgId; };
    struct SfSwRt { uint8 flags0; uint8 opaque01; sint16 id; uint8 opaque04[4]; struct SfSwAnim *anim; uint8 opaque0C[12];
        struct SfSwHealth *healthInfo; struct SfSwNpc *npc; uint8 opaque20[2]; uint8 npcState; };
    struct SfSwObj { sint32 model; uint8 opaque04[32]; uint16 flags24; uint8 opaque26[2]; sint32 pathStart; uint8 opaque2C[4]; sint32 refId;
        struct SfSwRt *runtime; uint8 opaque38[20]; };
    struct SfSwModelInfo { sint16 type; uint8 opaque02[18]; };
    struct SfSwObjectives { uint8 opaque00[8]; sint32 count; uint8 opaque0C[4]; uint32 completed; uint8 opaque14[4]; uint32 unk18; uint32 unk1C; uint8 opaque20[4]; uint32 unk24; };
    struct SfSwObjData { sint32 unk00; void **texts; };
    extern struct SfSwTexAnim *sf_swinit_animA_801498EC;
    extern struct SfSwTexAnim *sf_swinit_animB_801498F0;
    extern uint8 sf_swinit_animAOn_801498F4;
    extern uint8 sf_swinit_animBOn_801498F8;
    extern sint32 sf_swinit_animAFrames_80149808;
    extern sint32 sf_swinit_animATimes_8014980C[4];
    extern sint32 sf_swinit_animBFrames_8014981C;
    extern sint32 sf_swinit_animBTimes_80149820[4];
    extern struct SfSwFlags sf_swinit_flags_80149910[];
    extern struct SfSwRt *sf_swinit_crate_8014990C;
    extern sint32 sf_swinit_zoom_80149B04;
    extern struct SfSwVec sf_swinit_cratePos_801498FC;
    extern struct SfSwObjData sf_swinit_objdata_80149830;
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    extern char *SfRescueMsg;
#else
    extern uint8 sf_swinit_msg_80127D70[];
#endif
    extern struct SfSwObjectives *sf_swinit_objectives_8011699C;
    extern sint32 sf_swinit_count_80116A5C;
    extern struct SfSwObj *sf_swinit_info_80115CCC;
    extern struct SfSwModelInfo *sf_swinit_models_80116B98;
    extern sint16 sf_swinit_npcid_80116AAE;
    extern sint16 sf_swinit_level_80130C88;
    extern sint32 sf_swinit_innocents_8011698C;
    extern uint16 sf_swinit_groups_80149AE4;
    extern void *sf_swinit_npcname_80149804;
    extern void *sf_swinit_npcname_80116934;
    extern sint16 sf_swinit_dmgfx_80116A20;    extern struct SfSwTexAnim *sf_swinit_EGSDisplayInitTextureAnimation(sint32 *frames, sint32 *times, sint32 a, sint32 b, sint32 c);
    extern void sf_swinit_npcSetLevelAlert(void);
    extern void sf_swinit_InterfaceViralRadarInit(void);
    extern void sf_swinit_SubwayFlashlightSetup(sint32 nearz, sint32 farz, sint32 a, sint32 b, sint32 c);
    extern void sf_swinit_SaveObjectivesNTimersReinit(struct SfSwObjData *data, sint32 mode);
    extern void sf_swinit_LevelObjectiveAdd(sint32 a, sint32 b);
    extern void sf_swinit_SysExeTickQueueTimer(void (*cb)(), sint32 ticks, sint32 arg);
    extern void sf_swinit_GameCamCheckScriptCamDoneCallback();
    extern void sf_swinit_LevelAddingObjectiveInstruction();
    extern void sf_swinit_SysStopSong(sint32 a, sint32 b);
    extern void sf_swinit_DamageSetDamagedCallback(void (*cb)());
    extern void sf_swinit_DamageSetDestroyedCallback(void (*cb)());
    extern void sf_swinit_LevelSetEOLCallback(void (*cb)());
    extern void sf_swinit_SetCallback8001746C(void (*cb)());
    extern void sf_swinit_LevelSetObjectiveInstructionsCallback(void (*cb)());
    extern void sf_swinit_NPCSetCopDeactivateCallback(void (*cb)());
    extern void sf_swinit_cop_80066848();
    extern void sf_swinit_UseSetSwitchCallback(void (*cb)());
    extern void sf_swinit_UseSetComputerCallback(void (*cb)());
    extern void sf_swinit_ObjectSetQuipObjectCallback(void (*cb)());
    extern void sf_swinit_ObjectSetSpecialObjectCallback(void (*cb)());
    extern void sf_swinit_ObjectSetSpecialAmbientCallback(void (*cb)());
    extern void sf_swinit_SetLockedStringCallback(void (*cb)());
    extern void sf_swinit_SetUseStringCallback(void (*cb)());
    extern void sf_swinit_ObjectSetupCar(sint16 id);
    extern void sf_swinit_SubwayBuildTrain(struct SfSwRt *rt);
    extern uint8 sf_swinit_SysSoundIsThisRightQuip(sint16 level, sint32 quip, sint32 id);
    extern sint16 sf_swinit_SubwayObjectiveResult(sint32 id);
    extern struct SfSwRt *sf_swinit_ObjectMatchToRefID(sint16 id, sint32 type);
    extern void sf_swinit_SubwayParkTrains(sint32 park);
    extern void sf_swinit_ObjectUpdateAmbientObjectSetting(sint32 id, sint32 type);
    extern void sf_swinit_SubwayTunnelZone();
    extern void sf_swinit_cb_80147E48();
    extern void sf_swinit_cb_80148168();
    extern void sf_swinit_cb_801484CC();
    extern void sf_swinit_cb_80148548();
    extern void sf_swinit_cb_80148590();
    extern void sf_swinit_cb_801485B8();
    extern void sf_swinit_cb_8014860C();
    extern void sf_swinit_cb_801487C4();
    extern void sf_swinit_cb_801488C8();
    extern void sf_swinit_cb_80148C98();
    extern void sf_swinit_cb_80148DB4();
    extern void sf_swinit_cb_801486DC();
#define GOBJ_TYPE(i) ((i) == 666 ? 666 : sf_swinit_models_80116B98[sf_swinit_info_80115CCC[i].model].type)
    struct SfSwRt *rt;
    struct SfSwObj *info;
    int i;
    int type;
    sint32 count;
    int fogOut;
    int fogIn;
    int fog;
    int bumped;
    sint32 ref;
    uint32 flags;

    bumped = 0;
    sf_swinit_animA_801498EC = sf_swinit_EGSDisplayInitTextureAnimation(&sf_swinit_animAFrames_80149808, sf_swinit_animATimes_8014980C, 4, 2, 0);
    sf_swinit_animA_801498EC->unk09 = 0x20;
    sf_swinit_animAOn_801498F4 = 1;
    sf_swinit_animB_801498F0 = sf_swinit_EGSDisplayInitTextureAnimation(&sf_swinit_animBFrames_8014981C, sf_swinit_animBTimes_80149820, 4, 2, 0);
    sf_swinit_animB_801498F0->unk09 = 0x20;
    fogIn = -1;
    sf_swinit_animBOn_801498F8 = 1;
    sf_swinit_crate_8014990C = 0;
    sf_swinit_zoom_80149B04 = -1;
    sf_swinit_flags_80149910[0].npcDead = 0;
    sf_swinit_flags_80149910[0].crateDead = 0;
    sf_swinit_flags_80149910[0].switchUsed = 0;
    sf_swinit_flags_80149910[0].agentMarked = 0;
    sf_swinit_npcSetLevelAlert();
    fogOut = -1;
    sf_swinit_InterfaceViralRadarInit();
    sf_swinit_SubwayFlashlightSetup(0x1680, 0x1680, 0x78, 0xD, 6);
    sf_swinit_SaveObjectivesNTimersReinit(&sf_swinit_objdata_80149830, 0);
    i = 0;
    if (sf_swinit_objectives_8011699C->unk18 == 0) {
        sf_swinit_LevelObjectiveAdd(0, -1);
        sf_swinit_LevelObjectiveAdd(4, -1);
        if (sf_swinit_objectives_8011699C != 0) {
            sint32 j;
            count = sf_swinit_objectives_8011699C->count;
            for (j = i; j < count; j++) {
                if (sf_swinit_objectives_8011699C != 0) {
                    sf_swinit_objectives_8011699C->unk24 |= 1 << j;
                }
            }
            if (sf_swinit_objectives_8011699C != 0) {
                sf_swinit_objectives_8011699C->unk1C &= ~0x10;
            }
        }
        sf_swinit_SysExeTickQueueTimer(sf_swinit_GameCamCheckScriptCamDoneCallback, 0x14, (sint32)sf_swinit_LevelAddingObjectiveInstruction);
    }
#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    sf_swinit_objdata_80149830.texts[4] = SfRescueMsg;
#else
    sf_swinit_objdata_80149830.texts[4] = sf_swinit_msg_80127D70;
#endif
    sf_swinit_SysStopSong(0, 0x18);
    sf_swinit_DamageSetDamagedCallback(sf_swinit_cb_80147E48);
    sf_swinit_DamageSetDestroyedCallback(sf_swinit_cb_80148168);
    sf_swinit_LevelSetEOLCallback(sf_swinit_cb_801484CC);
    sf_swinit_SetCallback8001746C(sf_swinit_cb_80148548);
    sf_swinit_LevelSetObjectiveInstructionsCallback(
        sf_swinit_objectives_8011699C == 0 || (!((flags = sf_swinit_objectives_8011699C->unk18) & 2) && !(sf_swinit_objectives_8011699C->unk18 & 8))
            ? sf_swinit_cb_80148590 : 0);
    sf_swinit_NPCSetCopDeactivateCallback(sf_swinit_cop_80066848);
    sf_swinit_UseSetSwitchCallback(sf_swinit_cb_801485B8);
    sf_swinit_UseSetComputerCallback(sf_swinit_cb_8014860C);
    sf_swinit_ObjectSetQuipObjectCallback(sf_swinit_cb_801487C4);
    sf_swinit_ObjectSetSpecialObjectCallback(sf_swinit_cb_801488C8);
    sf_swinit_ObjectSetSpecialAmbientCallback(sf_swinit_SubwayTunnelZone);
    sf_swinit_SetLockedStringCallback(sf_swinit_cb_80148C98);
    sf_swinit_SetUseStringCallback(sf_swinit_cb_80148DB4);
    for (i = 0; i < sf_swinit_count_80116A5C; i++) {
        rt = sf_swinit_info_80115CCC[i].runtime;
        type = GOBJ_TYPE(i);
        if (type == 1) {
            if (rt->id == sf_swinit_npcid_80116AAE && rt->healthInfo->health <= 0) {
                sf_swinit_flags_80149910[0].npcDead |= 1;
            }
        } else if (type == 0x38) {
            sf_swinit_ObjectSetupCar(i);
        } else if (type == 0x2C && !bumped) {
            bumped = 1;
            rt->anim->model->unk14 += 0x20;
        } else if (rt->npcState == 7 && sf_swinit_info_80115CCC[i].refId == -1) {
            sf_swinit_SubwayBuildTrain(rt);
        } else if (type == 0x1D || type == 0x7C) {
            if (rt->flags0 & 0x20) {
                sf_swinit_flags_80149910[0].switchUsed = 1;
            }
        } else if (type == 0x5D) {
            if (sf_swinit_SysSoundIsThisRightQuip(sf_swinit_level_80130C88, 97, i) && ((info = &sf_swinit_info_80115CCC[(sint16)i])->flags24 & 0x20) &&
                (sf_swinit_objectives_8011699C == 0 || !(sf_swinit_objectives_8011699C->completed & 1))) {
                sf_swinit_SysExeTickQueueTimer(sf_swinit_cb_801486DC, 5, (sint32)sf_swinit_crate_8014990C);
            }
        } else if (type == 0x5F) {
            ref = sf_swinit_info_80115CCC[i].refId;
            if (ref != -1 && GOBJ_TYPE(ref) != 46 && ((info = &sf_swinit_info_80115CCC[(sint16)i])->flags24 & 0x20)) {
                sf_swinit_flags_80149910[0].switchUsed = 1;
            } else if (sf_swinit_info_80115CCC[i].pathStart == 5) {
                sf_swinit_zoom_80149B04 = i;
            }
        } else if (type == 0x58) {
            rt->anim->unk08 &= ~8;
            rt->flags0 |= 0x20;
        } else if (type == 5) {
            sf_swinit_crate_8014990C = rt;
            rt->flags0 |= 8;
            sf_swinit_cratePos_801498FC.x = sf_swinit_crate_8014990C->anim->frame->pos[0];
            sf_swinit_cratePos_801498FC.y = sf_swinit_crate_8014990C->anim->frame->pos[1];
            sf_swinit_cratePos_801498FC.z = sf_swinit_crate_8014990C->anim->frame->pos[2];
            sf_swinit_cratePos_801498FC.y = -sf_swinit_cratePos_801498FC.y;
            if (sf_swinit_crate_8014990C->healthInfo->health <= 0) {
                sf_swinit_flags_80149910[0].crateDead = 1;
            }
        } else if (type == 46) {
            if (sf_swinit_SubwayObjectiveResult(i) == 1 && sf_swinit_ObjectMatchToRefID(i, 53)->healthInfo->health <= 0) {
                sf_swinit_innocents_8011698C++;
            }
        } else if (type == 0x73) {
            if (sf_swinit_info_80115CCC[i].pathStart == 1) {
                fogIn = i;
            } else {
                fogOut = i;
            }
        }
    }
    rt = sf_swinit_info_80115CCC[sf_swinit_groups_80149AE4].runtime;
    if (rt != 0 && (rt->flags0 & 8)) {
        sf_swinit_SubwayParkTrains(1);
    }
    if (fogIn != -1 && fogOut != -1) {
        if (!((info = &sf_swinit_info_80115CCC[(sint16)fogOut])->flags24 & 0x20)) {
            fog = fogIn;
        } else {
            fog = fogOut;
        }
        sf_swinit_ObjectUpdateAmbientObjectSetting(fog, 0x73);
        sf_swinit_SubwayTunnelZone((sint16)fog, 0x73);
    }
    if (sf_swinit_npcid_80116AAE != -1) {
        if (sf_swinit_info_80115CCC[sf_swinit_npcid_80116AAE].runtime->npcState == 2) {
            sf_swinit_npcname_80116934 = sf_swinit_npcname_80149804;
            sf_swinit_info_80115CCC[sf_swinit_npcid_80116AAE].runtime->npc->nameMsgId = 0x5A;
        }
    }
    sf_swinit_dmgfx_80116A20 = 11;
#undef GOBJ_TYPE
}
