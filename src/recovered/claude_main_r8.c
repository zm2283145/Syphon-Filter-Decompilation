/* Claude match-main round 8 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40 (clean C, no forcing
   constructs). Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8006A4B8: DamageRadius (prototype SIPHON.MAP name, damage.c; the existing external binding DamageRadius used by LIGHTObjDispatch and the demo-map matches becomes this definition; inventory entry sub_8006A4B8). Radius damage: walks the displayed animations of the camera list and then the player, skips non-object animations, the owner unless self is set, dead or untargetable objects, model type 2 (except object 666) and non-NPCs for kind 18; takes the fuzzy distance from the blast centre to the object (the player uses mLosOverride while its word 3 is set), drops objects beyond outer, line-of-sight tests the player against geometry and blocking objects, then applies full damage inside inner (setting NPCs on fire and counting survivors for large kind 17 blasts) or linear falloff to outer, records the blast origin (SfDamageBlastOrigin) and returns 1 at once for kind 18. Returns the survivor count. Retail differs from the prototype in the line-of-sight and mLosOverride steps (as in SF2), the object 666 exemption and the early return. The blocking-object test is the static inline SfDamageGobjBlocksBlast from sf/main_a_inline.h (as the SF2 DamageRadius match found; written as an expression the loop hoists the 0x90000 constant). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
int32_t DamageRadius(int16_t id, int32_t *pos, int32_t damage, int32_t inner, int32_t outer, int32_t kind, uint8_t self)
{
    typedef struct SfDrVec { int32_t x, y, z, pad; } SfDrVec;
    typedef struct SfDrFrame { uint8_t pad00[20]; int32_t x, y, z; } SfDrFrame;
    typedef struct SfDrAnim { uint8_t pad00[12]; SfDrFrame *frame; uint8_t pad10[4]; uint16_t id; } SfDrAnim;
    typedef struct SfDrNode { SfDrAnim *anim; uint8_t pad04[4]; struct SfDrNode *next; } SfDrNode;
    typedef struct SfDrDisplay { uint8_t pad00[140]; SfDrNode *anims; } SfDrDisplay;
    typedef struct SfDrHealth { uint8_t pad00[8]; int16_t health; } SfDrHealth;
    typedef struct SfDrNpc { uint8_t pad00[32]; int32_t flags; } SfDrNpc;
    typedef struct SfDrGobj {
        uint8_t pad00[8];
        SfDrAnim *anim;
        uint8_t pad0c[8];
        void *target;
        SfDrHealth *healthInfo;
        SfDrNpc *npc;
        union { uint32_t flags; struct { uint8_t pad[2]; uint8_t npcState; } b; } u;
    } SfDrGobj;
    typedef struct SfDrInfo { int32_t model; uint8_t pad04[48]; SfDrGobj *runtime; uint8_t pad38[20]; } SfDrInfo;
    typedef struct SfDrModel { int16_t type; uint8_t pad02[18]; } SfDrModel;
    typedef struct SfDrHit { uint32_t pad00; uint32_t depth; uint32_t type; uint8_t pad0c[60]; SfDrAnim *object; } SfDrHit;
    typedef struct SfDrQuery {
        SfDrVec *from;
        SfDrVec *to;
        int32_t a;
        int32_t b;
        int32_t pad10[3];
        uint8_t *result;
        int32_t c[5];
        int32_t pad34;
    } SfDrQuery;
    extern SfDrInfo *gameObjectsInfo_ __asm__("gameObjectsInfo");
    extern SfDrModel *gameObjectsModelInfo_ __asm__("gameObjectsModelInfo");
    extern SfDrDisplay **gCamera_ __asm__("gCamera");
    extern SfDrVec mLosOverride_ __asm__("mLosOverride");
    extern SfDrVec SfDamageBlastOrigin;
    extern uint32_t losSortedCount_ __asm__("losSortedCount");
    extern SfDrHit *losHitsSorted_[] __asm__("losHitsSorted");

    extern void _LOSPoint2Point(SfDrQuery *q);
    extern void EGSGeometry_GetFuzzyDistancePoint2Point_(SfDrVec *a, SfDrVec *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void DamageGOBJ(int16_t from, int16_t by, int16_t to, int16_t amount, int16_t type);
    extern void NPCPutFireOnNPCMove(int32_t id);
    SfDrVec center;
    SfDrVec at;
    int32_t dist;
    SfDrGobj *gobj = gameObjectsInfo_[id].runtime;
    SfDrNode *node;
    SfDrAnim *anim;
    SfDrGobj *other;
    SfDrVec *ppt;
    int32_t idx;
    uint16_t objId;
    uint8_t isNpc;
    int32_t hits = 0;
    uint8_t playerSeen = 0;
    uint8_t blocked;
    int32_t amount;

    if (pos == 0) {
        center.x = gobj->anim->frame->x;
        center.y = gobj->anim->frame->y;
        center.z = gobj->anim->frame->z;
        center.y = -center.y;
    } else {
        center = *(SfDrVec *)pos;
    }
    node = (*gCamera_)->anims;
    while (node != 0 || !playerSeen) {
        if (node == 0) {
            anim = ((SfDrGobj *)gObjPlayer)->anim;
        } else {
            anim = node->anim;
        }
        objId = anim->id;
        if (objId & 0x2000) {
            idx = objId & 0x3FF;
            other = gameObjectsInfo_[idx].runtime;
            isNpc = (uint32_t)(other->u.b.npcState - 1) < 2;
            if (idx == gPlayerOffset) {
                playerSeen = 1;
            }
            if ((self || id != idx) && other->healthInfo->health > 0 && other->target != 0
                && (idx == 666 || gameObjectsModelInfo_[gameObjectsInfo_[idx].model].type != 2)
                && (kind != 18 || isNpc)) {
                if (playerSeen && mLosOverride_.pad != 0) {
                    at = mLosOverride_;
                } else {
                    at.x = anim->frame->x;
                    at.y = anim->frame->y;
                    at.z = anim->frame->z;
                    at.y = -at.y;
                }
                ppt = &at;
                EGSGeometry_GetFuzzyDistancePoint2Point_(ppt, &center, &dist);
                if (dist <= 0) {
                    dist = 1;
                }
                if (dist <= outer) {
                    blocked = 0;
                    if (idx == gPlayerOffset) {
                        SfDrQuery query;
                        uint8_t result[8];
                        uint32_t i;

                        query.from = ppt;
                        query.to = &center;
                        query.a = 0;
                        query.b = 0;
                        query.result = result;
                        query.c[0] = 0;
                        query.c[1] = 0;
                        query.c[2] = 0;
                        query.c[3] = 0;
                        query.c[4] = 0;
                        _LOSPoint2Point(&query);
                        for (i = 0; i < losSortedCount_; i++) {
                            SfDrHit *hit = losHitsSorted_[i];
                            int32_t hid;

                            if ((uint32_t)dist < hit->depth) {
                                break;
                            }
                            if (hit->type == 0) {
                                blocked = 1;
                                break;
                            }
                            hid = hit != 0 && hit->type == 1 ? hit->object->id & 0x3FF : -1;
                            if (hid != -1 && SfDamageGobjBlocksBlast(gameObjectsInfo_[hid].runtime)) {
                                blocked = 1;
                                break;
                            }
                        }
                    }
                    if (!blocked) {
                        if (dist <= inner) {
                            DamageGOBJ(-1, id, idx, damage, kind);
                            if (inner >= 0x100 && dist < inner >> 1 && kind == 17) {
                                if (isNpc && !(other->npc->flags & 4) && other->healthInfo->health != 0x7FFF) {
                                    NPCPutFireOnNPCMove(idx);
                                }
                                if (other->healthInfo->health >= 2) {
                                    hits++;
                                }
                            }
                        } else {
                            amount = damage * (outer - dist) / (outer - inner);
                            DamageGOBJ(-1, id, idx, amount > 0 ? amount : 1, kind);
                        }
                        SfDamageBlastOrigin.x = center.x;
                        SfDamageBlastOrigin.y = center.y;
                        SfDamageBlastOrigin.z = center.z;
                        if (kind == 18) {
                            return 1;
                        }
                    }
                }
            }
        }
        if (node != 0) {
            node = node->next;
        }
    }
    return hits;
}
#endif

/* 0x80062BC0: sub_80062BC0 (counterpart of the prototype SIPHON.MAP NPCLosUpdateOtherStuff, npc.c; inventory name kept). Per-object NPC update: copies the player position to pcPos; for the player refreshes the fogged-out visibility and activation distances (level 3, 7 and 10 overrides), counts active NPCs, runs the generators outside level 9 and clears the strafe target when it died or stopped attacking; for an NPC copies its position to SfNpcViewOrigin and, while alive, measures the path-point and player distances, updates the view-cone bit (cleared while the player is invisible) and runs NPCIQ, otherwise contacts the living and drops its pickups when the player comes within 160 (or when its collision flag 0x100000 is set), stopping its sound loop; then TargetCalcProb, the attention refresh for aware NPCs, TargetSetThreatLevel and the level alert generator delay. The drop is written as nested tests with the drop code in both arms (the compiler cross-jumps the shared tail). Started from a Copilot draft (sol-local round203) with names fixed; reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_80062BC0(int32_t index)
{
    typedef struct { int32_t x, y, z, pad; } Vector;
    typedef struct { uint8_t reserved[8]; int16_t health; } Health;
    typedef struct {
        uint8_t reserved[32];
        uint32_t flags;
        uint8_t reserved36[8];
        int16_t player_distance, path_distance;
        uint8_t reserved48[19];
        uint8_t path_index;
        uint8_t reserved68[4];
        uint8_t mode;
        uint8_t reserved73[9];
        uint8_t sound;
    } Brain;
    typedef struct {
        Vector position;
        uint8_t reserved[252];
        Vector upper_position;
        uint8_t reserved284[120];
        uint32_t flags;
    } Transform;
    typedef struct {
        uint8_t reserved[20];
        int32_t x, y, z;
    } CollisionPosition;
    typedef struct { uint8_t reserved[12]; CollisionPosition *position; } Collision;
    typedef struct { uint8_t reserved[88]; int16_t attention; } Target;
    typedef struct {
        uint8_t reserved[2];
        int16_t id;
        uint8_t flags[4];
        Collision *collision;
        Transform *transform;
        uint8_t reserved16[4];
        Target *target;
        Health *health;
        Brain *brain;
    } Actor;
    typedef struct {
        uint8_t reserved[52];
        Actor *actor;
        uint8_t reserved56[20];
    } ActorEntry;
    typedef struct { int16_t x, y, z, reserved[3]; } Waypoint;
    extern ActorEntry *encounter_actors __asm__("gameObjectsInfo");
    extern Vector player_position[] __asm__("pcPos");
    extern Vector npc_position[] __asm__("SfNpcViewOrigin");
    extern int32_t gActivationDistance;
    extern int32_t npcVisibilityDistance;
    extern int16_t gSysInfo, SfNpcStrafeGobjId;
    extern uint8_t npcPCInvisibleFlag, NPCLevelAlertGenDelay;
    extern uint8_t gNPCLevelAlertFlag;
    extern void NPCGetNumActive(void);
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, int32_t *second);
    extern void EGSGeometry_GetFuzzyDistancePoint2Point_(void *a, void *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern void NPCCheckGenerators(void);
    extern void NPCDeadContactTheLiving(Actor *);
    extern int32_t NPCViewConeCheck(Actor *);
    extern void NPCIQ(Actor *);
    extern void NPCDropPickupStuff(int16_t);
    extern void sub_8006C328(uint8_t);
    extern void TargetCalcProb(int32_t);
    extern void TargetSetThreatLevel(int32_t);

    *player_position = encounter_actors[gPlayerOffset].actor->transform->position;
    if (index == gPlayerOffset) {
        int32_t distance = EGSDisplayGetFuzzyFoggedOutDistance();
        int32_t level = gSysInfo;
        gActivationDistance = distance;
        npcVisibilityDistance = distance;
        if (level == 3) {
            npcVisibilityDistance = 2560;
            gActivationDistance = distance + 960;
        } else if (level == 7 || level == 10) {
            npcVisibilityDistance = 2560;
            gActivationDistance = distance + 256;
        }
        NPCGetNumActive();
        if (gSysInfo != 9) {
            NPCCheckGenerators();
        }
        if (SfNpcStrafeGobjId >= 0) {
            Actor *owner = encounter_actors[SfNpcStrafeGobjId].actor;
            if (owner->health->health <= 0 ||
                (owner->brain->mode != 2 && !(owner->brain->flags & 16))) {
                SfNpcStrafeGobjId = -1;
            }
        }
    } else {
        Actor *npc = encounter_actors[index].actor;
        Brain *brain = npc->brain;

        *npc_position = npc->transform->position;
        if (npc->health->health > 0) {
            Vector point;
            int32_t path_start, path_address;
            int32_t distance;
            const Waypoint *path;

            LevelGetPathInfo(npc->id, &path_start, &path_address);
            path = (const Waypoint *)(uintptr_t)path_address;
            point.x = path[brain->path_index].x;
            point.y = path[brain->path_index].y;
            point.z = path[brain->path_index].z;
            EGSGeometry_GetFuzzyDistancePoint2Point_(&point, player_position, &distance);
            brain->path_distance = distance;
            EGSGeometry_GetFuzzyDistancePoint2Point_(npc_position, player_position, &distance);
            brain->player_distance = distance;
            if (NPCViewConeCheck(npc)) {
                brain->flags |= 256;
            } else {
                brain->flags &= ~256u;
            }
            if (npcPCInvisibleFlag) {
                brain->flags &= ~256u;
            }
            NPCIQ(npc);
        } else {
            Vector body, player;
            int32_t distance;

            NPCDeadContactTheLiving(npc);
            player = encounter_actors[gPlayerOffset].actor->transform->upper_position;
            body.x = npc->collision->position->x;
            body.y = npc->collision->position->y;
            body.z = npc->collision->position->z;
            body.y = -body.y;
            EGSGeometry_GetFuzzyDistancePoint2Point_(&body, &player, &distance);
            brain->player_distance = distance;
            if (npc->health->health == 0) {
                if (distance < 160) {
                NPCDropPickupStuff(npc->id);
                if ((int32_t)npc->brain->flags < 0) {
                    sub_8006C328(brain->sound);
                    npc->brain->flags &= 0x7fffffffu;
                }
                }
            } else if (npc->transform->flags & 0x100000) {
                NPCDropPickupStuff(npc->id);
                if ((int32_t)npc->brain->flags < 0) {
                    sub_8006C328(brain->sound);
                    npc->brain->flags &= 0x7fffffffu;
                }
            }
        }
    }

    TargetCalcProb(index);
    if (index != gPlayerOffset) {
        Actor *npc = encounter_actors[index].actor;
        if ((npc->brain->flags & 0x8010) == 16) {
            npc->target->attention = 200;
        }
    }
    TargetSetThreatLevel(index);
    if (gNPCLevelAlertFlag && NPCLevelAlertGenDelay) {
        --NPCLevelAlertGenDelay;
    }
}
#endif

/* 0x800145B4: MainLoop (prototype SIPHON.MAP name, main.c; the existing external binding MainLoop becomes this definition; inventory entry sub_800145B4). The frame loop: clears the tick and two retail-only flags, then forever runs the halted-state handling (halt state 2 resets the state depth, otherwise pops; halt state 5 pushes state 4, else SysInit) and the per-frame dispatch on the system state (movie stop or message, SysExecute plus the player re-add, the TITLE and MENU overlay entries with the stream synchronisation, the loading-string pause screen with the demo load from \COMMON\<level>.DEM, and the stall state), clamps the screen shake offset to 16, recentres the display origin from the graphics resolution, then sorts the display (or switches state and clears the player face list). The jump table and the demo path format string are its .rodata (0x80010000, 64 bytes). The halted state is held in a local constant shared by the state tests (as written, the compiler keeps it in a saved register; written as literals the prologue schedules differently, 349/354), and the overlay base is a function-scope pointer. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void MainLoop(void)
{
    typedef struct SfMlPad { uint8_t status; uint8_t pad01[3]; uint8_t buttons[4]; } SfMlPad;
    typedef struct SfMlAnim { uint8_t pad00[10]; uint8_t flags; uint8_t pad0b[29]; void *faceList; } SfMlAnim;
    typedef struct SfMlGobj { uint8_t pad00[8]; SfMlAnim *anim; } SfMlGobj;
    typedef struct SfMlXY { int16_t x, y; } SfMlXY;
    extern uint32_t gSystemTick;
    extern int32_t SfWord_80116B8C;
    extern uint8_t SfByte_80116AF0;
    extern int32_t SfSysState_ __asm__("sf_stream_system_state");
    extern uint8_t gSysHaltState;
    extern int32_t mSystemStateDepth;
    extern uint8_t gMovieOpenFlag;
    extern int32_t SfWord_801163B4;
    extern uint16_t gLoadingString;
    extern uint8_t gSpareTextWindow;
    extern uint8_t *SfWord_801169C4;
    extern char SfData_80115C68[];
    extern int32_t SfWord_80115C6C;
    extern uint8_t SfOverlayLoadBase[];
    extern char *gLevelNames[];
    extern int16_t gSysInfo;
    extern uint16_t SfStreamFlags;
    extern SfMlXY SfMultiOrigin_ __asm__("sf_multi_origin");
    extern uint32_t gExeTick;
    extern void SysStatePop(void);
    extern void SysStatePush(int32_t state);
    extern void SysInit(uint8_t mode);
    extern void EGSDeviceControllerPoll(void);
    extern void SysStopMovie(void);
    extern void sub_80014FF8(void);
    extern int32_t MovementAddGobj_(uint8_t *gobj) __asm__("MovementAddGobj");
    extern int32_t MovementRemoveGobj_(uint8_t *gobj) __asm__("MovementRemoveGobj");
    extern void SfOvlEntry_80149CF4(void);
    extern void MenuExecute(void);
    extern void sub_80082724(void);
    extern void CheckStreamRequests(uint8_t noStart);
    extern uint16_t TextReplaceString_(uint16_t id, char *text) __asm__("TextReplaceString");
    extern void TextRemoveString_(int32_t id) __asm__("TextRemoveString");
    extern int32_t TextRemoveWindowNow_(uint32_t index) __asm__("TextRemoveWindowNow");
    extern void InterfaceForceOff(void);
    extern int sprintf(char *buf, const char *fmt, ...);
    extern int32_t SysLoadData_(const char *name, void **buf, int32_t size) __asm__("SysLoadData");
    extern void TextUpdate(void);
    extern void TextSetStringIntensity_(uint16_t id, uint8_t r, uint8_t g, uint8_t b) __asm__("TextSetStringIntensity");
    extern void sub_80015DC8(void);
    extern uint8_t SfSysStateIsPlaying_80016160(void);
    extern void sub_800C973C(int32_t draw, uint32_t tick);
#define SF_ML_ABS(v) ({ int32_t v_ = (v); if (v_ < 0) { v_ = -v_; } v_; })
    int32_t halted = 2;
    uint8_t *demo = SfOverlayLoadBase;
    SfMlPad *pad;
    uint32_t blink;
    uint8_t paused;
    int32_t state;
    uint16_t x;
    uint16_t y;
    uint16_t w;
    uint16_t h;

    gSystemTick = 0;
    SfWord_80116B8C = 0;
    SfByte_80116AF0 = 0;
    for (;;) {
        do {
            if (SfSysState_ == halted) {
                if (gSysHaltState == halted) {
                    mSystemStateDepth = 1;
                    gSysHaltState = 4;
                } else {
                    SysStatePop();
                }
            }
            if (gSysHaltState == 5) {
                SysStatePush(4);
            } else {
                SysInit(gSysHaltState);
            }
        } while (SfSysState_ == halted);
        do {
            gSystemTick++;
            EGSDeviceControllerPoll();
            switch (SfSysState_) {
            case 3:
                if (!gMovieOpenFlag) {
                    SysStopMovie();
                } else {
                    SysPostMessage(4, 5, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
                }
                break;
            case 0:
            case 5:
                sub_80014FF8();
                SfWord_801163B4++;
                MovementAddGobj_(gObjPlayer);
                break;
            case 4:
                SfOvlEntry_80149CF4();
                break;
            case 7:
                MenuExecute();
                state = SfSysState_;
                if (state != 7) {
                    SfSysState_ = 0;
                    sub_80082724();
                    SfSysState_ = state;
                } else {
                    CheckStreamRequests(0);
                }
                break;
            case 8:
                EGSDeviceControllerRead(&pad, 0);
                if ((pad->status != 0xFF && SF_BIT_ARRAY_TEST(pad->buttons, 6)) || SfByte_80116AF0) {
                    TextRemoveString_(TextReplaceString_(gLoadingString, SfData_80115C68));
                    TextRemoveWindowNow_(gSpareTextWindow);
                    InterfaceForceOff();
                    gLoadingString = 0xFFFF;
                    gSpareTextWindow = 0xFF;
                    EGSDisplayMalloc(EGSMemAvail());
                    SfWord_801169C4 = 0;
                    if (SfByte_80116AF0) {
                        char name[32];

                        SfWord_801169C4 = demo + 0x8000;
                        sprintf(name, "\\COMMON\\%s.DEM;1", gLevelNames[gSysInfo]);
                        SysLoadData_(name, (void **)&SfWord_801169C4, 4096);
                    }
                    SysStatePop();
                    goto blink;
                }
                TextUpdate();
            blink:
                if (!(gSystemTick & 0xF) && gLoadingString != 0xFFFF) {
                    blink = (gSystemTick & 0x10) >> 4;
                    TextSetStringIntensity_(gLoadingString, blink * 200, blink * 200, blink * 255);
                }
                break;
            case 9:
                MovementRemoveGobj_(gObjPlayer);
                SfStreamFlags &= ~1;
                CheckStreamRequests(0);
                sub_80015DC8();
                break;
            }
            y = SfScreenOffset.y;
            x = SfScreenOffset.x;
            if (SF_ML_ABS((int16_t)SfScreenOffset.x) > 16 || SF_ML_ABS((int16_t)y) > 16) {
                x = y = 0;
                SfScreenOffset.y = 0;
                SfScreenOffset.x = 0;
            }
            EGSDeviceGraphicsGetResolution(&w, &h);
            SfMultiOrigin_.x = x + ((int16_t)w >> 1);
            SfMultiOrigin_.y = y + ((int16_t)h >> 1);
            if (SfWord_80115C6C == SfSysState_) {
                paused = SfSysStateIsPlaying_80016160();
                sub_800C973C(paused == 0, paused ? 0x7FFFFFFF : gExeTick);
            } else {
                EGSDisplayNoSort();
                if (SfSysState_ != 6) {
                    SfWord_80115C6C = SfSysState_;
                } else {
                    SysStatePop();
                }
                if (gObjPlayer != 0 && ((SfMlGobj *)gObjPlayer)->anim != 0) {
                    ((SfMlGobj *)gObjPlayer)->anim->faceList = 0;
                    ((SfMlGobj *)gObjPlayer)->anim->flags &= ~2;
                }
            }
        } while (SfSysState_ != halted);
    }
#undef SF_ML_ABS
}
#endif
