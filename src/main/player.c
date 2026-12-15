/* SF1 unit: character_animation_controls part 2 of 2 */
uint32_t PlayerRightFootCASAnimCB(int16_t first, uint32_t second, uint32_t third)
{
    return sf_lower_player_foot_request(first, second, third, 1u);
}

uint32_t PlayerLeftFootCASAnimCB(int16_t first, uint32_t second, uint32_t third)
{
    return sf_lower_player_foot_request(first, second, third, 0u);
}

uint32_t PlayerJumpCASAnimCB(int16_t index, uint32_t first, uint32_t second, uint32_t third)
{
    return sf_lower_player_jump_request(SF_CAS_OBJECT_STATE((int32_t)index), first, second, third);
}

/* SF1 unit: demo_map_matches part 251 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail animation callback at 0x80024654. Its table entries share one guarded three-byte reset. */
void PlayerResetJumpPhase(int16_t id)
{
    typedef struct {
        uint8_t unused[29];
        uint8_t state[3];
    } ResetState;
    typedef struct {
        uint8_t unused[416];
        ResetState *state;
    } ResetAnimation;
    typedef struct {
        uint8_t unused[12];
        ResetAnimation *animation;
    } ResetRuntime;
    typedef struct {
        uint8_t unused[52];
        ResetRuntime *runtime;
        uint8_t tail[20];
    } ResetObject;
    extern ResetObject *sfResetObjects __asm__("gameObjectsInfo");
    ResetRuntime *runtime = sfResetObjects[id].runtime;
    if (runtime) {
        ResetAnimation *animation = runtime->animation;
        if (animation) {
            ResetState *state = animation->state;
            if (state) {
                state->state[0] = 0;
                state->state[1] = 0;
                state->state[2] = 0;
            }
        }
    }
}
#endif


/* SF1 unit: claude_main_r18_forced part 10 of 14 */
#ifdef SF_PS1_MATCHING
/* 0x800246C0: PlayerJumpCASAnimCB provider. Team jump draft and
 * MrSapps/UnfilteredSyphon 8950f27 player.c:func_800265FC. FORCED:
 * shaping_local packed phase snapshot, separate top/height, projection
 * and XZ scale temporaries, and in-place sfJumpDivideXZ Y passthrough. */
void sub_800246C0(uint8_t *object, uint32_t mode)
{
    typedef struct JumpPhase {
        uint32_t value;
    } __attribute__((packed)) JumpPhase;
    extern const int32_t D_80010B44[5];
    extern JumpPhase D_80115E2C;
    extern void SysPlaySong(int32_t group, int32_t id, uint8_t *object, int32_t flags);
    extern void CollisionGobjPlaneContactTest(uint8_t *object, int32_t radius, int32_t grabRadius,
                             SfGbVec *direction, SfGbVec *origin, SfGbVec *axis,
                             uint8_t *foot, uint8_t *head, SfGbVec *offset);
#define SF_JUMP_MOVE (*(uint8_t **)(object + 12))
    SfGbVec motion;
    JumpPhase phase;
    uint8_t *jump;
    int32_t scale;

    __builtin_memcpy(&motion, D_80010B44, sizeof(motion));
    phase = D_80115E2C;
    jump = *(uint8_t **)(SF_JUMP_MOVE + 416);
    if (jump)
        jump[28] = 1;
    switch (mode) {
    case 6:
        if (jump) {
            jump[29] = 0;
            jump[30] = 0;
            jump[31] = 0;
        }
        break;
    case 7:
        if (jump && (**(uint32_t **)(object + 16) & 0x00100000)) {
            jump[29] = 0;
            jump[30] = 0;
            jump[31] = 0;
        }
        break;
    case 24: {
        uint8_t *kinematics;
        SfGbVec start, origin;
        SfGrabLine line;
        SfGbVec direction, offset;
        uint8_t hit;
        int32_t top;

        if (jump)
            __builtin_memcpy(jump + 29, &phase, sizeof(phase));
        SysPlaySong(0, 38, object, 0);
        kinematics = *(uint8_t **)(SF_JUMP_MOVE + 408);
        start = *(SfGbVec *)SF_JUMP_MOVE;
        line.start = start;
        line.dir = *(SfGbVec *)(kinematics + 156);
        __builtin_memcpy(&direction, D_80010B44, sizeof(direction));
        CollisionGobjPlaneContactTest(object, 48, 4, &direction,
                     (SfGbVec *)(*(uint8_t **)(SF_JUMP_MOVE + 408) + 124),
                     (SfGbVec *)(*(uint8_t **)(SF_JUMP_MOVE + 408) + 140),
                     0, 0, &offset);
        line.start.vx += (uint32_t)offset.vx;
        line.start.vy += (uint32_t)offset.vy;
        line.start.vz += (uint32_t)offset.vz;
        sfGrabProject(&line, (SfGrabEdge *)(kinematics + 124), &hit, &origin, &top);
        if (hit) {
            SfGbVec correction, delta;
            int32_t height;
            int32_t speed;

            height = *(int32_t *)(SF_JUMP_MOVE + 272);
            height = (uint32_t)top - height - 165;
            if (height < 0)
                height = 0;
            top = height;
            speed = (int32_t)(sf_math_square_root12_provider(84144u * top + 27008u) - 10518u) / 2;
            if (speed < 0)
                speed = 0;
            direction.vx = (uint32_t)start.vx - origin.vx;
            direction.vy = 0;
            direction.vz = (uint32_t)start.vz - origin.vz;
            {
                int32_t x = EGSMathFIXMul(*(int32_t *)(kinematics + 156), 8);
                int32_t z;
                correction.vy = *(int32_t *)(kinematics + 160);
                z = *(int32_t *)(kinematics + 164);
                correction.vx = x;
                correction.vz = EGSMathFIXMul(z, 8);
            }
            delta.vx = (uint32_t)correction.vx - direction.vx;
            delta.vy = (uint32_t)correction.vy - direction.vy;
            delta.vz = (uint32_t)correction.vz - direction.vz;
            motion.vx = (0u - 14462u) * delta.vx;
            motion.vy = delta.vy;
            motion.vz = (0u - 14462u) * delta.vz;
            sfJumpDivideXZ(&motion, &motion, speed);
            motion.vy -= (uint32_t)speed;
            /* A projected player jump requires the state installed by InitPlayerCollision. */
            jump[28] = 0;
        }
        break;
    }
    }
    scale = *(int32_t *)(SF_JUMP_MOVE + 260);
    if (scale != 4096) {
        motion.vx = EGSMathFIXMul(motion.vx, scale);
        motion.vy = EGSMathFIXMul(motion.vy, scale);
        motion.vz = EGSMathFIXMul(motion.vz, scale);
    }
    if (jump) {
        *(SfGbVec *)(jump + 12) = motion;
    } else if (object) {
        if (SF_JUMP_MOVE) {
            uint8_t *kinematics = *(uint8_t **)(SF_JUMP_MOVE + 408);
            if (kinematics) {
                *(int32_t *)(kinematics + 172) = 0u - motion.vz;
                *(int32_t *)(kinematics + 176) = 0u - motion.vy;
            }
        }
    }
#undef SF_JUMP_MOVE
}
#endif


/* SF1 unit: demo_map_matches part 15 of 270 */
/* 0x80024C8C: PlayerEdgeGrabWithLeftHand (demo SIPHON.MAP name; not in the prototype MAP, so the name rests on demo address-order alignment only). Puts a live player gobj with an active collision block into edge-grab mode with the left-hand probe. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PlayerEdgeGrabWithLeftHand(uint8_t *gobj)
{
    typedef struct SfEdgeGrabProbe { int32_t w[27]; } SfEdgeGrabProbe;
    extern int32_t CollisionGobjSetModeEdgeGrab(uint8_t *gobj, void *probe);
    extern SfEdgeGrabProbe SfEdgeGrabLeftHandProbe;
    uint8_t *move;

    if (gobj != NULL) {
        move = *(uint8_t **)(gobj + 12);
        if (move != NULL && *(int32_t *)(move + 416) != 0) {
            CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabLeftHandProbe);
        }
    }
}
#endif

/* 0x80024CD8: PlayerEdgeGrabCASAnimCB (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). CAS animation callback for edge grabs: picks the per-frame edge-grab probe table for the current action (0x19-0x1F, 0x5E) and applies it; the 0x1D/0x1E climb actions also play song 36 on the first frame. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PlayerEdgeGrabCASAnimCB(int16_t id, int32_t action, int32_t frame)
{
    typedef struct SfEdgeGrabProbe { int32_t w[27]; } SfEdgeGrabProbe;
    typedef struct SfEdgeGrabRecord {
        int32_t opaque00[13];
        uint8_t *runtime;
        int32_t opaque38[5];
    } SfEdgeGrabRecord;
    extern SfEdgeGrabRecord *sfEdgeObjInfo __asm__("gameObjectsInfo");
    extern int32_t CollisionGobjSetModeEdgeGrab(uint8_t *gobj, void *probe);
    extern void SysPlaySong(int32_t song, int32_t channel, void *gobj, int32_t second);
    extern SfEdgeGrabProbe SfEdgeGrabProbes19[];
    extern SfEdgeGrabProbe SfEdgeGrabProbes1A[];
    extern SfEdgeGrabProbe SfEdgeGrabProbes1B[];
    extern SfEdgeGrabProbe SfEdgeGrabProbes1C[];
    extern SfEdgeGrabProbe SfEdgeGrabProbes1D[];
    extern SfEdgeGrabProbe SfEdgeGrabProbes1E[];
    uint8_t *gobj = sfEdgeObjInfo[id].runtime;

    switch (action) {
    case 0x19:
        CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes19[frame]);
        break;
    case 0x1A:
        CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes1A[frame]);
        break;
    case 0x1B:
    case 0x5E:
        CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes1B[frame]);
        break;
    case 0x1D:
        if (*(*(uint8_t **)(gobj + 16) + 8) == 8) {
            SysPlaySong(0, 36, gobj, 0);
            CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes1D[frame]);
        }
        break;
    case 0x1E:
        if (*(*(uint8_t **)(gobj + 16) + 8) == 8) {
            SysPlaySong(0, 36, gobj, 0);
            CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes1E[frame]);
        }
        break;
    case 0x1C:
    case 0x1F:
        CollisionGobjSetModeEdgeGrab(gobj, &SfEdgeGrabProbes1C[frame]);
        break;
    }
}
#endif


/* SF1 unit: main_a_retail part 216 of 278 */
/* PlayerClimbDownCAS: retail 0x80024E84, 272 bytes; prototype 0x80026A0C (SIPHON.MAP). */
void PlayerClimbDownCAS(int16_t id, int32_t message)
{
    extern void CollisionGobjReleaseModeGrabCAS(int16_t id, int32_t message);
    typedef struct { int32_t x, y, z; } SfClimbVector;
    uint8_t *gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    SfClimbVector v;
#define SF_CLIMB_MATRIX (*(int16_t **)(*(uint8_t **)(gobj + 8) + 12))
    v.x = SF_CLIMB_MATRIX[2];
    v.y = SF_CLIMB_MATRIX[5];
    v.z = SF_CLIMB_MATRIX[8];
    v.y = -v.y;
    v.x = -v.x;
    v.y = -v.y;
    v.z = -v.z;
#undef SF_CLIMB_MATRIX
    EGSGeometryFIX_VectorGetAngleFromXZPlane((SfOffset4 *)&v, (uint32_t *)(*(uint8_t **)(gobj + 12) + 192));
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 196) = ratan2(v.x, v.z);
    *(int32_t *)(*(uint8_t **)(gobj + 12) + 200) = 0;
    CollisionGobjReleaseModeGrabCAS(id, message);
    CASRequestAction(id, 32);
}


/* SF1 unit: main_a_retail part 119 of 278 */
/* PlayerOpenDoorCASAnimCB: retail 0x80024F94, 104 bytes; prototype 0x80026B1C (SIPHON.MAP). */
void PlayerOpenDoorCASAnimCB(int16_t gobj, int32_t event)
{
    extern uint16_t mUseInfo;
    extern int16_t SfUseInfoTarget[];
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    if (event == 48 && mUseInfo != 0 && SfUseInfoTarget[0] != -1)
        SysPostMessage((uint8_t)mUseInfo, 4, gobj, SfUseInfoTarget[0], 0, 0, 0, 0);
}


/* SF1 unit: demo_map_matches part 136 of 270 */
/* 0x80024FFC: PlayerUseObjectLook (authored name; the prototype counterpart func_80026B84 (player.c) is unnamed in the prototype SIPHON.MAP). Player use-object fix-up: when the camera reference is a model type 119 object it snaps the game camera to that object's position, then looks the player at the use target (or at its animation frame position with y negated while the target's runtime is still animating) unless the player's NPC state is 9. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PlayerUseObjectLook(void *object, void *used, int32_t slot, int32_t camera)
{
    typedef struct SfPuV3 { int32_t x, y, z; } SfPuV3;
    typedef struct SfPuFrame { uint8_t unknown_00[20]; SfPuV3 pos; } SfPuFrame;
    typedef struct SfPuAnim { uint8_t unknown_00[12]; SfPuFrame *frame; } SfPuAnim;
    typedef struct SfPuObj { uint8_t unknown_00[8]; SfPuAnim *anim; uint8_t unknown_0C[22]; uint8_t npcState; } SfPuObj;
    typedef struct SfPuInfo { int32_t model; uint8_t unknown_04[20]; SfPuV3 t; uint8_t unknown_24[16]; SfPuObj *runtime; uint8_t unknown_38[20]; } SfPuInfo;
    typedef struct SfPuModel { int16_t type; uint8_t unknown_02[18]; } SfPuModel;
    extern SfPuInfo *sfPuInfos __asm__("gameObjectsInfo");
    extern SfPuModel *sfPuModels __asm__("gameObjectsModelInfo");
    extern int16_t sfPuTarget __asm__("SfUseInfoTarget");
    extern int32_t sfPuSnap(int32_t enabled, int32_t object, SfPuV3 *position, int32_t extra, int32_t option) __asm__("GameCameraSetModeSnapToWall");
    extern void sfPuTeleport(void *gobj, void *position, SfPuV3 *lookAt, int32_t roll) __asm__("MovementGobjTeleport_ByXZLookAtPoint");
    SfPuV3 pos;
    auto inline void sfPuInfoPos(int16_t id, SfPuV3 *out)
    {
        out->x = sfPuInfos[id].t.x;
        out->y = sfPuInfos[id].t.y;
        out->z = sfPuInfos[id].t.z;
    }
    auto inline void sfPuFixOn(int16_t id, int32_t extra, SfPuV3 *out)
    {
        out->x = sfPuInfos[id].t.x;
        out->y = sfPuInfos[id].t.y;
        out->z = sfPuInfos[id].t.z;
        sfPuSnap(1, 0, out, extra, 1);
    }
    auto inline int32_t sfPuInactive(int16_t id)
    {
        SfPuObj *runtime = sfPuInfos[id].runtime;
        int16_t result = 0;
        if (runtime == 0 || runtime->anim == 0) {
            result = 1;
        }
        return result;
    }

    if (camera != -1 && camera != 666 && sfPuModels[sfPuInfos[camera].model].type == 119) {
        sfPuFixOn(camera, slot, &pos);
    }
    if (sfPuInactive(sfPuTarget)) {
        sfPuInfoPos(sfPuTarget, &pos);
    } else {
        pos.x = ((SfPuObj *)used)->anim->frame->pos.x;
        pos.y = ((SfPuObj *)used)->anim->frame->pos.y;
        pos.z = ((SfPuObj *)used)->anim->frame->pos.z;
        pos.y = -pos.y;
    }
    if (((SfPuObj *)used)->npcState != 9) {
        sfPuTeleport(object, 0, &pos, 0);
    }
}
#endif


/* SF1 unit: demo_map_matches part 183 of 270 */
/* 0x80025204: PlayerUseCAS (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). CAS action handler for the player's use button. Action 0x22 starts a use: a queued XA radio call (without the edge flag) clears the queue, drops the contact message, enters letterbox mode, disables the joystick and requests actions 0x23 and 0x5C; otherwise the use-info type picks the door, switch, pickup (sub_8008CDE4), console or terminal action, posting a use message to the target where needed. With nothing started and the sniper idle it falls back to the edge-grab (0x17) or idle (0x4F) action. Completion actions post the use message, take pickups (PickupObjectTake, sub_80090CDC) or simply finish. On completion for the joystick-controlled object it hands control to the used object's camera, teleporting through intermediate objects (16-bit id) and calling PlayerUseObjectLook, or restores the normal camera (GameCameraSetModeSnapToWall). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PlayerUseCAS(int16_t id, int32_t action)
{
    typedef struct SfUcCas { uint32_t flags; uint8_t unknown_04[4]; uint8_t active; } SfUcCas;
    typedef struct SfUcCharMove { uint8_t unknown_00[60]; int32_t stance; } SfUcCharMove;
    typedef struct SfUcMove { uint8_t unknown_00[404]; uint32_t edgeFlags; SfUcCharMove *charMove; } SfUcMove;
    typedef struct SfUcObj { uint8_t unknown_00[2]; int16_t id; int32_t ref; uint8_t unknown_08[4]; SfUcMove *move; SfUcCas *cas; uint8_t unknown_14[14]; uint8_t npcState; } SfUcObj;
    typedef struct SfUcInfo { int32_t model; uint8_t unknown_04[44]; int32_t refId; SfUcObj *runtime; uint8_t unknown_38[20]; } SfUcInfo;
    typedef struct SfUcModel { int16_t type; uint8_t unknown_02[18]; } SfUcModel;
    extern SfUcInfo *sfUcInfos __asm__("gameObjectsInfo");
    extern SfUcModel *sfUcModels __asm__("gameObjectsModelInfo");
    extern int16_t sfUcTarget __asm__("SfUseInfoTarget");
    extern int16_t sfUcTaser __asm__("particleTaserState");
    extern uint16_t sfUcUseInfo __asm__("mUseInfo");
    extern int32_t sfUcSniper __asm__("gSniperMode");
    extern int32_t sfUcJoyId __asm__("gCASJoystickGobjID");
    extern uint8_t SfData_801193F0[];
    extern void sfUcRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern uint8_t sfUcXAQueued(void) __asm__("SysSoundIsXAQueued");
    extern void sfUcClearXA(void) __asm__("SysSoundClearQueuedInterrupt");
    extern void sfUcDropRadio(void) __asm__("LevelRemoveContactMeiXingMsgForRadio");
    extern void sfUcLetterBox(int32_t on) __asm__("GameSysSetLetterBoxMode");
    extern void sfUcJoyOff(void) __asm__("JoystickDeactivate");
    extern void sfUcPost(int32_t msg, int32_t kind, int32_t from, int32_t to, int32_t a, int32_t b, int32_t c, int32_t d) __asm__("SysPostMessage");
    extern uint8_t sub_8008CDE4(int32_t id);
    extern uint8_t sfUcTake(int32_t mode) __asm__("PickupObjectTake");
    extern void sub_80090CDC(int32_t action);
    extern uint8_t sfUcEdge(void *gobj, int32_t edge, uint8_t take) __asm__("sub_8008B164");
    extern void sfUcTeleport(int16_t id, int32_t mode) __asm__("ObjectTeleportPlayer");
    extern int32_t sfUcMatchRef(int32_t id, int32_t type) __asm__("ObjectInvisibleMatchToRefID");
    extern void PlayerUseObjectLook(void *object, void *used, void *slot, int32_t camera);
    extern void sfUcDirOff(int32_t id, int32_t mode) __asm__("JoystickDirInputDeactivate");
    extern uint8_t sfUcCamMode(int32_t mode) __asm__("GameCameraCheckMode");
    extern void sfUcBehind(void) __asm__("GameCameraRequestGetBehind");
    extern int32_t sfUcFixed(int32_t enabled, int32_t object, void *position, void *extra, int32_t option) __asm__("GameCameraSetModeSnapToWall");
    uint8_t started = 0;
    SfUcObj *gobj = sfUcInfos[id].runtime;
    uint8_t done = 0;
    SfUcObj *used;
    int32_t camera;

    switch (action) {
    case 0x22:
        if (!(gobj->cas->flags & 0x200) && sfUcTaser == 0) {
            if (sfUcXAQueued() && !(gobj->move->edgeFlags & 0x100)) {
                sfUcClearXA();
                sfUcDropRadio();
                sfUcLetterBox(1);
                sfUcJoyOff();
                sfUcRequest(id, 0x23);
                sfUcRequest(id, 0x5C);
                started = 1;
            } else {
                switch (sfUcUseInfo) {
                case 0x14:
                    if (!(gobj->cas->flags & 0x100000) && gobj->cas->active != 2) {
                        sfUcRequest(id, 0x2F);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x15:
                    if (!(gobj->cas->flags & 0x100000) && gobj->cas->active != 2) {
                        sfUcRequest(id, 0x32);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x16:
                    if (sub_8008CDE4(sfUcTarget)) {
                        sfUcRequest(id, 0x24);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x17:
                    if (sub_8008CDE4(sfUcTarget)) {
                        if ((gobj->cas->flags & 0x100000) || gobj->cas->active == 2) {
                            sfUcRequest(id, 0x24);
                        } else {
                            sfUcRequest(id, 0x41);
                        }
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x18:
                    if (!(gobj->cas->flags & 0x100000) && gobj->cas->active != 2) {
                        sfUcRequest(id, 0x30);
                        started = 1;
                        done = 1;
                    }
                    break;
                case 0x23:
                    sfUcRequest(id, 0x23);
                    if (sfUcTarget != -1) {
                        sfUcPost((uint8_t)sfUcUseInfo, 4, id, sfUcTarget, 0, 0, 0, 0);
                    }
                    started = 1;
                    break;
                case 0x24:
                    sfUcRequest(id, 0x40);
                    started = 1;
                    done = 1;
                    break;
                }
            }
        }
        if (!started && sfUcSniper != 2 && sfUcSniper != 3) {
            sfUcRequest(id, 0x23);
            if (sfUcTaser == 0) {
                if ((sfUcEdge(gobj, 5, 0) || sfUcEdge(gobj, 6, 0) || sfUcEdge(gobj, 7, 0)) && sfUcSniper == 0) {
                    sfUcRequest(id, 0x17);
                } else {
                    if (gobj->move->charMove->stance == 5) {
                        sfUcRequest(id, 5);
                    }
                    sfUcRequest(id, 0x4F);
                }
            }
        } else if (sfUcSniper != 0) {
            sfUcRequest(id, 0x23);
        }
        break;
    case 0x2F:
    case 0x32:
    case 0x40:
        done = 1;
        if (sfUcUseInfo != 0 && sfUcTarget != -1) {
            sfUcPost((uint8_t)sfUcUseInfo, 4, id, sfUcTarget, 0, 0, 0, 0);
        }
        sfUcRequest(id, 0x23);
        break;
    case 0x24:
    case 0x41:
        done = 1;
        if (sfUcTake(1)) {
            sub_80090CDC(action);
        }
        sfUcRequest(id, 0x23);
        break;
    case 0x31:
        done = 1;
        sfUcRequest(id, 0x23);
        break;
    case 0x23:
        done = 1;
        break;
    default:
        sfUcRequest(id, 0x23);
        break;
    }
    if (done && id >= 0 && id == sfUcJoyId) {
        if (action == 0x22 && sfUcTarget != -1) {
            used = sfUcInfos[sfUcTarget].runtime;
            camera = used->ref;
            if (camera != -1) {
                if (camera != 666 && sfUcModels[sfUcInfos[camera].model].type == 0x22) {
                    sfUcTeleport(camera, used->npcState != 9 ? -2 : -1);
                    camera = sfUcInfos[camera].refId;
                }
                if (camera != 666 && sfUcModels[sfUcInfos[camera].model].type == 0x77) {
                    PlayerUseObjectLook(gobj, used, SfData_801193F0, camera);
                }
            } else if (used->npcState == 2) {
                PlayerUseObjectLook(gobj, used, SfData_801193F0, sfUcMatchRef(used->id, 0x77));
            }
            sfUcDirOff(-1, 0);
        } else {
            sfUcDirOff(0, 0);
            if (sfUcCamMode(4)) {
                sfUcBehind();
            }
            sfUcFixed(0, 0, 0, SfData_801193F0, 1);
        }
    }
}
#endif


/* SF1 unit: counterpart_matches part 97 of 127 */
/* 0x800258B4: PlayerChangeWpnCAS (prototype and demo MAP name). Weapon-change action callback: releases an active taser on the player (WeaponTaser, demo MAP WeaponTaser), then for the holster action (37) clears the weapon selection (InterfaceWeaponSelect), drops the flashlight (sub_80024190), swaps the weapon model and requests the draw action for the weapon hold type (38, 39, 40 or 41; the kind-21 weapon also drives its owner action 43 and relights the flashlight). For the sniper exit action (52) it leaves sniper mode when it is on, clears the zoom state and reselects the weapon. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PlayerChangeWpnCAS(int16_t id, int32_t action)
{
    typedef struct SfWpnGobj { uint8_t pad_0[2]; int16_t owner; uint8_t pad_4[12]; uint32_t *flags; } SfWpnGobj;
    typedef struct SfWpnInfo { uint8_t pad_0[12]; uint32_t flags; uint8_t pad_10[16]; } SfWpnInfo;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfWpnObjects[] __asm__("gameObjectsInfo");
    extern int32_t sfWpnCurrent[] __asm__("gCurrentWeapon");
#define SF_WPN_OBJECTS sfWpnObjects[0]
#define SF_WPN_CURRENT sfWpnCurrent[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gCurrentWeapon[];
#define SF_WPN_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_WPN_CURRENT gCurrentWeapon[0]
#endif
#ifdef SF_PS1_MATCHING
    extern SfWpnInfo sfWpnInfo[] __asm__("gWeaponInfo");
#else
    extern uint8_t gWeaponInfo[];
#define sfWpnInfo ((SfWpnInfo *)(void *)gWeaponInfo)
#endif
    extern int32_t gPlayerOffset;
    extern int16_t particleTaserState;
    extern int32_t gPlayerFlashlight;
    extern int32_t SfWord_80127DA0;
    extern void WeaponTaser(SfWpnGobj *obj, int32_t arg);
    extern uint8_t SniperSetMode(uint8_t on);
    extern void InterfaceWeaponSelect(uint8_t held, int32_t dir);
    extern void sub_80024190(int32_t on);
    extern void WeaponReplace(uint8_t *gobj);
    extern void CASRequestAction(int32_t id, int32_t action);
#define SF_WPN_RECORD(i) (SF_WPN_OBJECTS + (i) * 76)
#define SF_WPN_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
    SfWpnGobj *obj = *(SfWpnGobj **)(SF_WPN_RECORD(id) + 52);
    uint32_t flags;
    int32_t kind;

    if ((obj->owner != gPlayerOffset ? SF_WPN_INDEX(SF_WPN_RECORD(obj->owner)) : SF_WPN_CURRENT) == 14
        && id == gPlayerOffset && particleTaserState != 0) {
        WeaponTaser(obj, 0);
    }
    if (action != 37) {
        if (action == 52) {
        flags = *obj->flags;
        if ((flags & 0x1000200) != 0x1000200) {
            if (flags & 0x200) {
                SniperSetMode(0);
            }
            SfWord_80127DA0 = 0;
            InterfaceWeaponSelect(1, 0);
        }
        }
    } else {
        if (id == gPlayerOffset) {
            InterfaceWeaponSelect(0, 0);
            if (gPlayerFlashlight != 0) {
                sub_80024190(0);
            }
        }
        WeaponReplace((uint8_t *)obj);
        kind = (sfWpnInfo[SF_WPN_INDEX(SF_WPN_RECORD(obj->owner))].flags >> 3);
        kind &= 7;
        switch (kind) {
        case 0:
            CASRequestAction(id, 38);
            break;
        case 4:
            CASRequestAction(id, 39);
            break;
        case 1:
            if (SF_WPN_INDEX(SF_WPN_RECORD(obj->owner)) == 21) {
                CASRequestAction(obj->owner, 43);
                sub_80024190(1);
            }
            CASRequestAction(id, 40);
            break;
        case 2:
            CASRequestAction(id, 41);
            break;
        }
    }
#undef SF_WPN_RECORD
#undef SF_WPN_INDEX
#undef SF_WPN_OBJECTS
#undef SF_WPN_CURRENT
#undef sfWpnInfo
}


/* SF1 unit: main_a_retail part 189 of 278 */
/* PlayerCameraModeCAS: retail 0x80025B90, 116 bytes; prototype 0x800275C4 (SIPHON.MAP). */
void PlayerCameraModeCAS(int16_t id, int32_t event)
{
    extern int32_t gCASJoystickGobjID;
    if (id < 0 || id != gCASJoystickGobjID)
        return;
    switch (event) {
    case 27:
    case 28:
    case 31:
    case 94:
        GameCameraSetModeFixedDirection(1, 0, 0);
        break;
    case 32:
    case 33:
    case 63:
    case 69:
        GameCameraSetModeFixedDirection(0, 0, 0);
        break;
    }
}


/* SF1 unit: claude_main_r5 part 11 of 17 */
/* 0x80025C04: iWeaponShootCB (prototype MAP name, shape 1.000; already bound under this name for its callers; UnfilteredSyphon player.c). Shoot callback: when the player's CAS has flag 0x100 requests action 70 and, for a pending shoot request 2 with a weapon other than the taser (14), action 21; clears mShootReqFlag. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void iWeaponShootCB(void)
{
    typedef struct SfWsCas {
        uint32_t flags;
    } SfWsCas;
    typedef struct SfWsGobj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[12];
        SfWsCas *cas;
    } SfWsGobj;
    typedef struct SfWsInfo {
        uint8_t pad00[36];
        uint8_t weapon;
        uint8_t pad25[15];
        SfWsGobj *runtime;
    } SfWsInfo;
    extern int32_t gCurrentWeapon;
    extern uint8_t mShootReqFlag;
    extern void CASRequestAction(int32_t id, int32_t action);
#define INFO(id) ((SfWsInfo *)&gameObjectsInfo[id])
#define GOBJ_WEAPON_NOT_TASER(g) \
    ((g)->id != gPlayerOffset ? (INFO((g)->id)->weapon == 0 || INFO((g)->id)->weapon != 14) \
                              : gCurrentWeapon != 14)
    SfWsGobj *gobj = INFO(gPlayerOffset)->runtime;

    if (gobj->cas->flags & 0x100) {
        CASRequestAction(gobj->id, 70);
        if (mShootReqFlag == 2 && GOBJ_WEAPON_NOT_TASER(gobj)) {
            CASRequestAction(gobj->id, 21);
        }
    }
    mShootReqFlag = 0;
#undef INFO
#undef GOBJ_WEAPON_NOT_TASER
}
#endif


/* SF1 unit: main_a_retail part 214 of 278 */
/* PlayerShootCASAnimCB: retail 0x80025D04, 248 bytes; prototype 0x80027738 (SIPHON.MAP). */
void PlayerShootCASAnimCB(int16_t id)
{
    extern int32_t gPlayerOffset;
    extern uint8_t mShootReqFlag;
    extern void iWeaponShootCB(void);
    uint8_t *gobj;
    uint32_t flags;
    int32_t delay;
    if (id != gPlayerOffset)
        return;
    gobj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
    flags = **(uint32_t **)(gobj + 16);
    delay = 20;
    if (flags & 2)
        delay = 5;
    else if (flags & 4)
        delay = 20;
    else if (flags & 8)
        delay = 10;
    if (**(uint32_t **)(gobj + 16) & 0x100000)
        delay += 3;
    if (mShootReqFlag == 1) {
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iWeaponShootCB, delay, 0);
        mShootReqFlag = 2;
    } else if (mShootReqFlag == 0) {
        EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iWeaponShootCB, delay, 0);
        mShootReqFlag = 3;
    }
}


/* SF1 unit: claude_main_r7 */
/* Claude match-main round 7 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40 (clean C, no forcing
   constructs). Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80025DFC: iPlayerShoot (counterpart of the prototype SIPHON.MAP iPlayerShoot, player.c; inventory name kept). Player fire button: action 7 (pressed) starts a grenade throw, uses the flashlight/level object/key items, raises the weapon or plays the shoot animation outside sniper mode, fires the taser, and when the weapon's fire delay has passed fires a round (gun flash, sniper or target shot with distance-dependent near/far damage and the hit callback SfWord_80116B0C, consecutive-hit count, fired callback) or reloads / clicks empty, posting message 7 when a burst completes; action 8 (released) toggles the flashlight, stops the taser, lowers weapon 18, throws a primed grenade or reports a short burst. Retail differs from the prototype: weapon 18 requests CAS 61 outside sniper mode 4, hold animations are 59/60, no health test before damage, and the release path checks CAS flags 0x1001400/0x800. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void iPlayerShoot(uint8_t *gobjPtr, int32_t action)
{
    typedef struct SfPsVec {
        int32_t vx, vy, vz, pad;
    } SfPsVec;
    typedef struct SfPsCas {
        uint32_t flags;
        uint32_t flags2;
        uint8_t active;
    } SfPsCas;
    typedef struct SfPsTarget {
        int16_t targetId;
    } SfPsTarget;
    typedef struct SfPsNpc {
        uint8_t pad00[44];
        int16_t playerDist;
    } SfPsNpc;
    typedef struct SfPsFrame {
        uint8_t pad00[20];
        int32_t pos[3];
    } SfPsFrame;
    typedef struct SfPsAnim {
        uint8_t pad00[12];
        SfPsFrame *frame;
    } SfPsAnim;
    typedef struct SfPsGobj {
        uint8_t flags0;
        uint8_t flags1;
        int16_t id;
        int32_t unk04;
        SfPsAnim *anim;
        SfPsVec *move;
        SfPsCas *cas;
        SfPsTarget *target;
        uint8_t *healthInfo;
        SfPsNpc *npc;
    } SfPsGobj;
    typedef struct SfPsInfo {
        int32_t type;
        uint8_t pad04[32];
        union {
            uint8_t weapon;
            uint32_t word;
        } flags24;
        uint8_t pad28[12];
        SfPsGobj *runtime;
        uint8_t pad38[20];
    } SfPsInfo;
    typedef struct SfPsWeapon {
        uint8_t pad00[12];
        uint32_t flags;
        uint8_t pad10[4];
        union {
            uint32_t word;
            struct {
                uint16_t lo;
                uint16_t hi;
            } half;
        } damage;
        uint8_t pad18[4];
        uint32_t flash;
    } SfPsWeapon;
    extern SfPsInfo *sfPsInfos __asm__("gameObjectsInfo");
    extern SfPsWeapon sfPsWeapons[] __asm__("gWeaponInfo");
    extern int32_t gCurrentWeapon;
    extern int32_t gExeTick;
    extern int16_t particleTaserState;
    extern int32_t gPlayerFlashlight;
    extern int32_t SfWord_80116938;
    extern uint8_t mShootReqFlag;
    extern SfPsGobj *mGrenadeGobj[2];
    typedef struct SfPsShoot {
        uint8_t released;
        int32_t burst;
        uint32_t lastTick;
    } SfPsShoot;
    extern SfPsShoot mShootInfo;
    extern void (*SfWord_80116B0C)(int16_t id, int32_t bones);
    extern void WeaponGetRounds(int32_t weapon, int32_t *rounds, int32_t *clips);
    extern void CASRequestAction(int16_t id, int32_t action);
    extern void PickupCheckWeaponUseArea(void);
    extern void UseKey(void);
    extern void PlayerShootCASAnimCB(int16_t id, int32_t a, int32_t b);
    extern void WeaponTaser(SfPsGobj *gobj, int32_t on);
    extern uint8_t sfPsIsTime(uint32_t tick, uint32_t delay) __asm__("GameSysIsTime");
    extern void WeaponSubRound(SfPsGobj *gobj);
    extern void SniperShoot(void);
    extern int32_t TargetResolveShot(void *gobj, int32_t canHit, int32_t c);
    extern int32_t WeaponGetDeathAction(int32_t weapon);
    extern void DamageGOBJ(int32_t from, int32_t by, int32_t to, int32_t damage, int32_t kind);
    extern void WeaponDoFiredCallback(int32_t id, int32_t weapon);
    extern void SysPlaySong(int32_t a, int32_t song, void *gobj, int32_t d);
    extern void iPlayerFlashlightChangeState(int32_t on);
    extern void sub_80015364(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
#define gobj ((SfPsGobj *)gobjPtr)
#define SF_PS_GRENADE(w) ((uint32_t)((w) - 0x13) < 2)
#define SF_PS_NPC_WEAPON(info) \
    ((info)->flags24.weapon != 0 ? (info)->flags24.weapon \
     : ((info)->flags24.word & 0x3000) != 0x1000 ? (((info)->flags24.word & 0x3000) == 0x2000 ? 0x14 : 0) \
                                                  : 0x13)
#define SF_PS_FIRE_MODE(w) ((sfPsWeapons[w].flags >> 8) & 7)
#define SF_PS_HOLD_TYPE(w) ((sfPsWeapons[w].flags >> 3) & 7)
    int32_t weapon = gobj->id != gPlayerOffset ? SF_PS_NPC_WEAPON(&sfPsInfos[gobj->id]) : gCurrentWeapon;
    int32_t rounds;
    int32_t clips;
    SfPsGobj *target;

    if (!(gobj->cas->flags2 & 0x10)
        && ((gobj->cas->flags & 0x1080000)
            || (gobj->cas->active == 8 && (!(gobj->cas->flags & 0x200000) || SF_PS_GRENADE(weapon))))) {
        if (action == 8) {
            WeaponTaser(gobj, 0);
        }
        return;
    }
    WeaponGetRounds(weapon, &rounds, &clips);
    if (action == 7) {
        if (SF_PS_GRENADE(weapon)) {
            if (rounds != 0 && mShootInfo.released != 0 && mGrenadeGobj[0]->flags0 != 0) {
                mShootInfo.released = 0;
                mShootInfo.lastTick = gExeTick;
            }
            if (SfWord_80116938 != 0) {
                SfWord_80116938 = 0;
            }
            return;
        }
        if (weapon == 0x15) {
            return;
        }
        if (weapon == 0x12 && gSniperMode != 4) {
            CASRequestAction(gobj->id, 61);
            return;
        }
        if ((uint32_t)(weapon - 0x18) < 2) {
            PickupCheckWeaponUseArea();
            return;
        }
        if (weapon == 0x17) {
            UseKey();
            return;
        }
        if (gSniperMode == 0) {
            if (!(gobj->cas->flags & 0x100)) {
                CASRequestAction(gobj->id, 43);
                mShootReqFlag = 1;
                if (gobj->cas->active == 8) {
                    PlayerShootCASAnimCB(gobj->id, 0x15, 1);
                }
                return;
            }
            if ((gobj->cas->flags & 0x120) == 0x100 && !(gobj->cas->flags2 & 0x10)) {
                if (gobj->cas->active == 8) {
                    PlayerShootCASAnimCB(gobj->id, 0x15, 1);
                }
                return;
            }
        }
        if (weapon == 14 && particleTaserState != 3) {
            WeaponTaser(gobj, 1);
            return;
        }
        if ((uint32_t)(SF_PS_FIRE_MODE(weapon) - 1) < 2) {
            if (SF_PS_HOLD_TYPE(weapon) == 1) {
                CASRequestAction(gobj->id, 59);
            } else if (SF_PS_HOLD_TYPE(weapon) == 2) {
                CASRequestAction(gobj->id, 60);
            }
        }
        if (sfPsIsTime(mShootInfo.lastTick, (sfPsWeapons[weapon].damage.word >> 26) & 0x1F)
            && ((SF_PS_FIRE_MODE(weapon) == 0 && mShootInfo.released != 0) || (uint32_t)(SF_PS_FIRE_MODE(weapon) - 1) < 2)) {
            mShootInfo.released = 0;
            mShootInfo.lastTick = gExeTick;
            if (rounds != 0) {
                mShootInfo.burst++;
                WeaponSubRound(gobj);
                EGSAnimGunFlash2((SfGunFlashOwner *)gobj->anim, 3, sfPsWeapons[gCurrentWeapon].flash);
                if (gSniperMode != 0) {
                    SniperShoot();
                } else if (TargetResolveShot(gobj, 1, 0)) {
                    SfPsVec pos;
                    int32_t dist;

                    target = sfPsInfos[gobj->target->targetId].runtime;
                    if (SfWord_80116B0C != 0) {
                        SfWord_80116B0C(target->id, 0);
                    }
                    if (target->npc != 0) {
                        dist = target->npc->playerDist;
                    } else {
                        pos.vx = target->anim->frame->pos[0];
                        pos.vy = target->anim->frame->pos[1];
                        pos.vz = target->anim->frame->pos[2];
                        pos.vy = -pos.vy;
                        EGSGeometry_GetFuzzyDistancePoint2Point((uint32_t)(uintptr_t)gobj->move, (uint32_t)(uintptr_t)&pos,
                                                                (uint32_t)(uintptr_t)&dist);
                    }
                    DamageGOBJ(gobj->id, gobj->id, target->id,
                               (dist <= 0x3C0 ? sfPsWeapons[weapon].damage.word >> 6 : sfPsWeapons[weapon].damage.half.hi) & 0x3FF,
                               (int16_t)WeaponGetDeathAction(weapon));
                    SfWord_80116938++;
                } else {
                    SfWord_80116938 = 0;
                }
                if (!SF_PS_GRENADE(weapon)) {
                    WeaponDoFiredCallback(gPlayerOffset, weapon);
                }
            } else if (mShootInfo.burst > 100) {
                mShootInfo.burst = 0;
            } else if (clips != 0 && gobj->cas->active != 8) {
                WeaponSubRound(gobj);
            } else {
                SysPlaySong(1, 0x12, 0, 0);
            }
        }
        if (mShootInfo.burst == 101 || mShootInfo.burst == 102) {
            sub_80015364(7, 4, gobj->id, gobj->id, 0, 0, 0, 0);
        } else if (mShootInfo.burst > 102) {
            mShootInfo.burst = 0;
        }
    } else if (action == 8) {
        mShootInfo.released = 1;
        if (weapon == 0x15) {
            if (gPlayerFlashlight) {
                CASRequestAction(gobj->id, 44);
                iPlayerFlashlightChangeState(0);
            } else {
                CASRequestAction(gobj->id, 43);
                iPlayerFlashlightChangeState(1);
            }
        }
        if (weapon == 14) {
            WeaponTaser(gobj, 0);
            return;
        }
        if (weapon == 0x12) {
            CASRequestAction(gobj->id, 13);
            return;
        }
        {
            uint32_t flags = gobj->cas->flags;

            if (!(flags & 0x1001400)) {
                if (SF_PS_GRENADE(weapon) && mGrenadeGobj[0]->flags0 != 0 && rounds != 0 && !(flags & 0x800)) {
                    mGrenadeGobj[0]->unk04 = weapon;
                    CASRequestAction(gobj->id, 59);
                    WeaponSubRound(gobj);
                    return;
                }
                if (SF_PS_FIRE_MODE(weapon) == 1 && rounds != 0 && mShootInfo.burst < 3) {
                    mShootInfo.burst += 100;
                    sub_80015364(7, 4, gobj->id, gobj->id, 0, 0, 0, 0);
                    return;
                }
            }
        }
        mShootInfo.burst = 0;
    }
#undef gobj
#undef SF_PS_GRENADE
#undef SF_PS_NPC_WEAPON
#undef SF_PS_FIRE_MODE
#undef SF_PS_HOLD_TYPE
}
#endif

/* SF1 unit: demo_map_matches part 262 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail 0x80026608: table callback that selects the target, lift and charge. */
void PlayerReleaseGrenade(int16_t id)
{
    typedef struct {
        int16_t target;
        uint8_t reserved_02[86];
        int16_t charge;
    } ThrowControl;
    typedef struct {
        uint8_t reserved_00[20];
        ThrowControl *control;
    } ThrowObject;
    typedef struct {
        uint8_t reserved_00[52];
        ThrowObject *object;
        uint8_t reserved_38[20];
    } ThrowRecord;
    extern ThrowRecord *throwRecords __asm__("gameObjectsInfo");
    extern uint8_t *SfNpcGrenadeGobjs[2];
    extern uint32_t gExeTick;
    extern uint32_t SfWord_80127DA0;
    extern uint32_t gSniperMode;
    extern int32_t grenadePos[];
    extern void *SniperGetTarget(int32_t *);
    extern void WeaponThrowGrenade(ThrowObject *, ThrowObject *, int32_t, int32_t, void *);
    ThrowObject *target = 0;
    int32_t strength = 1351;
    int32_t lift = 0;
    void *position = 0;
    ThrowObject *thrower = throwRecords[id].object;
    uint32_t tick = gExeTick;
    uint8_t shouldThrow = 0;

    if (id == gPlayerOffset) {
        if (*SfNpcGrenadeGobjs[0]) {
            ThrowControl *control = thrower->control;
            int16_t targetId = control->target;
            int32_t scaledElapsed;
            int32_t minimumCharge;
            int32_t sniper;
            if (targetId >= 0) {
                int32_t charge = control->charge > 100 ? 100 : control->charge;
                lift = ((100 - charge) / 10) * 32;
                target = throwRecords[targetId].object;
            } else {
                uint32_t sinceThrow = tick - SfWord_80127DA0;
                if (sinceThrow < 20)
                    sinceThrow = 20;
                if (sinceThrow > 80)
                    sinceThrow = 80;
                lift = (int32_t)(sinceThrow << 5);
            }
            if (gSniperMode)
                position = SniperGetTarget(&sniper);
            scaledElapsed = (int32_t)((tick - SfWord_80127DA0) << 12);
            minimumCharge = scaledElapsed / 120;
            if (minimumCharge < 655)
                minimumCharge = 655;
            if (minimumCharge < 3277) {
                strength = scaledElapsed / 120;
                if (strength < 655)
                    strength = 655;
                shouldThrow = 1;
            } else {
                strength = 3276;
                shouldThrow = 1;
            }
        }
    } else {
        position = grenadePos;
        shouldThrow = 1;
    }
    if (shouldThrow)
        WeaponThrowGrenade(thrower, target, strength, lift, position);
}
#endif


/* SF1 unit: claude_main_r7_forced part 9 of 10 */
/* 0x80026808: iWeaponGrenadeCB (counterpart of the prototype SIPHON.MAP iWeaponGrenadeCB, player.c; inventory name kept). Per-tick grenade update: after 60 ticks deletes the animation and sets off a gas cloud (kind 0x14, DamageGasCloudStart) or an explosion for the thrower, then removes the object; otherwise steps the flight, casts a line of sight 19 units ahead and, when it moved, damages a hit window or bounces off what it hit (friction on the tangential part scaled by the normal/velocity fuzzy-length ratio, restitution on the normal part, a bounce sound above 12.8 units, gas grenades go off at once); then emits the fuse particles and requeues itself through EGSDisplayQueueInterrupt. The prototype's static inline helpers (GrenadeSwap, GrenadeFuzzyLength, GrenadeDot, GrenadeFixDiv) are shared from sf/main_a_inline.h as SfGrenade*. FORCED (block_barrier): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void iWeaponGrenadeCB(uint8_t *grenadePtr)
{
    typedef SfGrenadeVec SfGrVec;
    typedef struct SfGrMove {
        SfGrVec pos;
        uint8_t pad10[64];
        SfGrVec step;
        SfGrVec launchVel;
        SfGrVec impulse;
        uint8_t pad80[176];
        int32_t restitution;
        int32_t friction;
    } SfGrMove;
    typedef struct SfGrHealth {
        uint8_t pad00[8];
        int16_t health;
    } SfGrHealth;
    typedef struct SfGrGobj {
        uint8_t flags0;
        uint8_t flags1;
        int16_t id;
        int32_t kind;
        uint8_t *anim;
        SfGrMove *move;
        uint8_t pad10[8];
        SfGrHealth *healthInfo;
        uint8_t pad1C[6];
        uint8_t npcState;
    } SfGrGobj;
    typedef struct SfGrInfo {
        int32_t type;
        uint8_t pad04[48];
        SfGrGobj *runtime;
        uint8_t pad38[20];
    } SfGrInfo;
    typedef struct SfGrRequest {
        SfGrVec *from;
        SfGrVec *to;
        SfGrGobj *fromObj;
        SfGrGobj *toObj;
        SfGrVec *dir;
        void *angles;
        int32_t distance;
        uint8_t *noHit;
        SfGrVec *hitPos;
        SfGrVec *hitNormal;
        void *hitInfo;
        uint8_t *windowHit;
        void *windowInfo;
    } SfGrRequest;
    typedef struct SfGrOwner {
        uint8_t pad00[20];
        uint16_t id;
    } SfGrOwner;
    typedef struct SfGrHit {
        uint8_t pad00[8];
        int32_t type;
        uint8_t pad0C[60];
        SfGrOwner *owner;
    } SfGrHit;
    extern SfGrInfo *sfGrInfos __asm__("gameObjectsInfo");
    extern SfGrGobj *mGrenadeGobj[2];
    extern int16_t npcGrenadeThrowerID;
    extern int32_t losWindowCount;
    extern SfGrGobj *losWindowArray[];
    extern SfGrHit *losHitsSorted[];
    extern void DamageGasCloudStart(int32_t id, SfGrVec *pos, int32_t active);
    extern void DamageExplosion(int32_t id, SfGrVec *pos, int32_t active);
    extern void MovementRemoveGobj(SfGrGobj *gobj);
    extern uint8_t _LOSPoint2PointCollide(SfGrRequest *req);
    extern void DamageGOBJ(int32_t from, int32_t by, int32_t to, int32_t damage, int32_t kind);
    extern void npcGrenadeLanded(uint8_t npc);
    extern void SysPlaySong(int32_t a, int32_t song, SfGrGobj *gobj, int32_t d);
    extern void ParticleFuse(SfGrVec *pos);
#define grenade ((SfGrGobj *)grenadePtr)
#define SF_GR_FIX(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))

    SfGrVec pos;
    SfGrVec hitPos;
    SfGrVec hitNormal;
    SfGrVec step;
    SfGrVec dir;
    SfGrVec next;
    SfGrVec ahead;
    SfGrVec push;
    SfGrVec vel;
    SfGrVec tang;
    SfGrVec norm;
    SfGrGobj *hit;
    SfGrHit *los;
    int32_t kind;
    int32_t thrower;
    int32_t id;
    int32_t dot;
    int32_t ratio;
    int32_t scale;
    uint8_t noHit;
    SfGrGobj *gobj = grenade;
    void *display = *(void **)gCamera;

    pos = grenade->move->pos;
    kind = grenade->kind;
    if (grenade->flags1++ > 60) {
        EGSDisplayDeleteAnim((uint8_t *)display, grenade->anim);
        pos = grenade->move->pos;
        thrower = grenade == mGrenadeGobj[0] ? gPlayerOffset : npcGrenadeThrowerID;
        if (kind == 0x14) {
            DamageGasCloudStart(thrower, &pos, 1);
        } else {
            DamageExplosion(thrower, &pos, 1);
        }
        MovementRemoveGobj(gobj);
        gobj->flags0 = 1;
        return;
    }
    step = gobj->move->step;
    next.vx = pos.vx + SF_GR_FIX(step.vx);
    next.vy = pos.vy + SF_GR_FIX(step.vy);
    next.vz = pos.vz + SF_GR_FIX(step.vz);
    GTEMath_VectorNormal((uint32_t)(uintptr_t)&step, (uint32_t)(uintptr_t)&dir);
    ahead.vx = next.vx + SF_GR_FIX(dir.vx * 19);
    ahead.vy = next.vy + SF_GR_FIX(dir.vy * 19);
    ahead.vz = next.vz + SF_GR_FIX(dir.vz * 19);
    /* FORCED: the request sits two blocks deep (the outer block holds nothing else) so that its stack slot is free
       again when the fuzzy-length helpers are inlined below; their locals then reuse it (sp+200..208) as in retail
       and the prototype iWeaponGrenadeCB. With one block they get fresh slots and the frame grows to 320 bytes
       (best natural result 511/547 words). */
    {
        {
            SfGrRequest req;

            req.from = &pos;
            req.to = &ahead;
            req.fromObj = gobj;
            req.toObj = 0;
            req.noHit = &noHit;
            req.hitPos = &hitPos;
            req.hitNormal = &hitNormal;
            req.hitInfo = 0;
            _LOSPoint2PointCollide(&req);
        }
    }
    if (pos.vx != ahead.vx || pos.vy != ahead.vy || pos.vz != ahead.vz) {
        if (losWindowCount != 0) {
            DamageGOBJ((int16_t)gPlayerOffset, (int16_t)gPlayerOffset, losWindowArray[0]->id, 100, 0);
        } else if (!noHit) {
            los = losHitsSorted[0];
            hit = 0;
            id = los != 0 && los->type == 1 ? los->owner->id & 0x3FF : -1;
            if (id >= 0) {
                hit = sfGrInfos[id].runtime;
            }
            if (hit == 0 || (uint32_t)(hit->npcState - 1) >= 2 || hit->healthInfo->health == -1) {
                npcGrenadeLanded(grenade != mGrenadeGobj[0]);
                push.vx = hitPos.vx - next.vx;
                push.vy = hitPos.vy - next.vy;
                push.vz = hitPos.vz - next.vz;
                push.vx <<= 12;
                push.vy <<= 12;
                push.vz <<= 12;
                gobj->move->step.vx += push.vx;
                gobj->move->step.vy += push.vy;
                gobj->move->step.vz += push.vz;
                push.vx = hitNormal.vx << 4;
                push.vy = hitNormal.vy << 4;
                push.vz = hitNormal.vz << 4;
                gobj->move->step.vx += push.vx;
                gobj->move->step.vy += push.vy;
                gobj->move->step.vz += push.vz;
                vel.vx = gobj->move->launchVel.vx + gobj->move->impulse.vx;
                vel.vy = gobj->move->launchVel.vy + gobj->move->impulse.vy;
                vel.vz = gobj->move->launchVel.vz + gobj->move->impulse.vz;
                SfGrenadeDot(&vel, &hitNormal, &dot);

                norm.vx = EGSMathFIXMul(hitNormal.vx, dot);
                norm.vy = EGSMathFIXMul(hitNormal.vy, dot);
                norm.vz = EGSMathFIXMul(hitNormal.vz, dot);
                tang.vx = vel.vx - norm.vx;
                tang.vy = vel.vy - norm.vy;
                tang.vz = vel.vz - norm.vz;
                {
                    int32_t fr = gobj->move->friction;

                    SfGrenadeFixDiv(SfGrenadeFuzzyLength(norm.vx, norm.vy, norm.vz),
                                    SfGrenadeFuzzyLength(vel.vx, vel.vy, vel.vz) + 1, &ratio);
                    scale = fr * ratio;
                }
                scale = SF_GR_FIX(scale);
                scale = -scale;
                tang.vx = EGSMathFIXMul(tang.vx, scale);
                tang.vy = EGSMathFIXMul(tang.vy, scale);
                tang.vz = EGSMathFIXMul(tang.vz, scale);
                gobj->move->impulse.vx += tang.vx;
                gobj->move->impulse.vy += tang.vy;
                gobj->move->impulse.vz += tang.vz;
                scale = gobj->move->restitution;
                scale = -scale;
                scale -= 0x1000;
                norm.vx = EGSMathFIXMul(norm.vx, scale);
                norm.vy = EGSMathFIXMul(norm.vy, scale);
                norm.vz = EGSMathFIXMul(norm.vz, scale);
                gobj->move->impulse.vx += norm.vx;
                gobj->move->impulse.vy += norm.vy;
                gobj->move->impulse.vz += norm.vz;
                if ((uint32_t)(norm.vx + 0xCCC0) > 0x19980 || (uint32_t)(norm.vy + 0xCCC0) > 0x19980
                    || (uint32_t)(norm.vz + 0xCCC0) > 0x19980) {
                    SysPlaySong(1, 0xB, gobj, 0);
                }
                if (kind == 0x14) {
                    gobj->flags1 = 61;
                }
            }
        }
    }
    ParticleFuse(&pos);
    EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)iWeaponGrenadeCB, 1, (uint32_t)(uintptr_t)grenadePtr);
#undef grenade
#undef SF_GR_FIX
}
#endif


/* SF1 unit: claude_main_r16_forced part 2 of 3 */
/* 0x80027094: WeaponCalcGrenadeArc (retail-only weapon arc helper called by WeaponThrowGrenade, the prototype WeaponThrowGrenade). Ballistic launch velocity from from to to: flat distance by EGSMath_VectorModulus, straight up (sqrt(2 g dy)) when the distance is 0, else the pitch from the XZ-plane angle plus the scaled pitch argument clamped to minAngle..1023; a flat shot solves the speed directly, otherwise tan = sin/cos and t = g d^2 / (2 (dy - d tan)) (split into two forms for large d), vy = sqrt(t tan^2) with the sign of tan and speed = vy / tan; the velocity is the flat direction times speed with vy. Each arm of the distance test writes the whole div/mul/mul/sqrt chain: retail cross-jumps their tails. FORCED (shaping_local x3: aim.t, the arc frame grouping, the unread arc.zero store; the last two flagged by the publisher): the temporary t lives in the address-taken angle struct (aim.t) so every intermediate is stored to the frame as in retail; a plain local t gives 224/316 (local/proto/cand/r16c05.c). Borderline (listed): the duplicated chain in both arms. PS1-only. */
#ifdef SF_PS1_MATCHING
void WeaponCalcGrenadeArc(void *fromPoint, void *toPoint, int32_t pitch, int32_t minAngle, void *velocity)
{
    typedef struct SfGaVec { int32_t vx, vy, vz, pad; } SfGaVec;
    typedef struct SfGaArc { int32_t dist; int32_t dy; int32_t zero; int32_t pad0C; int32_t speed; int32_t vy; int32_t pad18[2]; } SfGaArc;
    typedef struct SfGaAim { int32_t angle; int32_t t; } SfGaAim;
    extern void sfGaModulus_(SfGaVec *v, int32_t *out) __asm__("EGSMath_VectorModulus");
    extern int32_t sfGaSqrt_(int32_t v) __asm__("SquareRoot12");
    extern void sfGaAngle_(SfGaVec *v, int32_t *out) __asm__("EGSGeometryINT_VectorGetAngleFromXZPlane");
    extern int32_t sfGaSin_(int32_t a) __asm__("sf_rsin");
    extern int32_t sfGaCos_(int32_t a) __asm__("sub_800EA474");
    extern int32_t sfGaDiv_(int32_t a, int32_t b) __asm__("EGSMathFIXDiv");
    extern int32_t sfGaMul_(int32_t a, int32_t b) __asm__("EGSMathFIXMul");
    extern void sfGaNormal_(SfGaVec *in, SfGaVec *out) __asm__("GTEMath_VectorNormal");
#define from ((SfGaVec *)fromPoint)
#define to ((SfGaVec *)toPoint)
#define vel ((SfGaVec *)velocity)
#define GRAVITY -0x2916
#define FIX(x) ((x) >= 0 ? (x) >> 12 : -(-(x) >> 12))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) > (b) ? (b) : (a))
    SfGaVec delta;
    /* FORCED: shaping_local (publisher r11) - arc groups dist/dy/zero/speed/vy (with pad words) into one frame object
       whose address escapes through &arc.dist, which fixes retail's frame offsets. */
    SfGaArc arc;
    SfGaVec dir;
    SfGaVec flat;
    /* FORCED: shaping_local - the arc temporary t is grouped with the address-taken angle (aim) so it lives in the
       frame (sp+100) and every intermediate is stored there as in retail; a plain local t gives 224/316 (r16c05). */
    SfGaAim aim;
    int32_t tanv;
    int32_t den;

    delta.vx = to->vx - from->vx;
    delta.vy = to->vy - from->vy;
    delta.vz = to->vz - from->vz;
    flat = delta;
    flat.vy = 0;
    sfGaModulus_(&flat, &arc.dist);
    arc.dy = delta.vy;
    /* FORCED: shaping_local (publisher r11) - arc.zero is never read; the store only exists because arc escapes, and it
       reproduces retail's store of 0 to the frame (without it 1260/1264). */
    arc.zero = 0;
    if (arc.dist == 0) {
        arc.speed = 0;
        if (arc.dy > 0) {
            arc.vy = sfGaSqrt_(arc.dy * -GRAVITY * 2);
        } else {
            arc.vy = 0;
        }
    } else {
        sfGaAngle_(&delta, &aim.angle);
        aim.angle = -aim.angle;
        if (aim.angle > 0) {
            pitch = MAX(FIX(pitch * (1024 - aim.angle)), 0);
        } else {
            pitch = MAX(FIX(pitch << 10), 0);
        }
        aim.angle += MAX(pitch, 0);
        aim.angle = minAngle < aim.angle ? aim.angle : minAngle;
        aim.angle = MAX(MIN(aim.angle, 1023), -1023);
        if (aim.angle == 0) {
            arc.vy = 0;
            if (arc.dist * arc.dist <= 0x31D8C) {
                arc.speed = sfGaSqrt_((arc.dist * GRAVITY) * arc.dist / (arc.dy * 2));
            } else {
                arc.speed = sfGaSqrt_(arc.dist * GRAVITY / (arc.dy * 2) * arc.dist);
            }
        } else {
            tanv = sfGaDiv_(sfGaSin_(aim.angle), sfGaCos_(aim.angle));
            den = ((arc.dy << 12) - arc.dist * tanv) * 2;
            if (den >= 0) {
                den = -1;
            }
            if (arc.dist * arc.dist <= 0x31D8C) {
                aim.t = (arc.dist * GRAVITY) * arc.dist;
                aim.t = sfGaDiv_(aim.t, den);
                aim.t = sfGaMul_(aim.t, tanv);
                aim.t = sfGaMul_(aim.t, tanv);
                arc.vy = sfGaSqrt_(aim.t);
            } else {
                aim.t = arc.dist * GRAVITY;
                aim.t = sfGaDiv_(aim.t, den);
                aim.t *= arc.dist;
                aim.t = sfGaMul_(aim.t, tanv);
                aim.t = sfGaMul_(aim.t, tanv);
                arc.vy = sfGaSqrt_(aim.t);
            }
            if (tanv < 0) {
                arc.vy = -arc.vy;
            }
            arc.speed = sfGaDiv_(arc.vy, tanv);
        }
    }
    dir = delta;
    dir.vy = 0;
    sfGaNormal_(&dir, &dir);
    vel->vx = sfGaMul_(dir.vx, arc.speed);
    vel->vy = sfGaMul_(dir.vy, arc.speed);
    vel->vz = sfGaMul_(dir.vz, arc.speed);
    vel->vy = arc.vy;
#undef from
#undef to
#undef vel
#undef GRAVITY
#undef FIX
#undef MAX
#undef MIN
}
#endif


/* SF1 unit: claude_main_r13 part 3 of 3 */
/* 0x80027584: WeaponThrowGrenade (prototype player.c WeaponThrowGrenade (SIPHON.MAP); placeholder name kept because demo_map_matches.c calls it by this name). Throws a grenade from the thrower's hand (anim frame 8): with no target and no aim point the direction is the thrower's facing (frame 0, reversed under CAS flag 0x2000000), and retail re-derives it from the facing yaw (ratan2) and the pitch argument (pitch << 10 rounded >> 12, YXZ rotation, column 2), at fixed speed 0x40000 plus the thrower's velocity; otherwise the destination is the aim point or the target's position (move +0x10C, randomised by the spread argument) and retail hands the arc to the new helper WeaponCalcGrenadeArc(from, to, pitch, -1024, &vel). Then resets and launches the grenade (MovementGobjReset, launch position/velocity, MovementAddGobj), shows it and queues iWeaponGrenadeCB. The parameter casts are written as #define views of the void * parameters (round-4 technique). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/player.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void WeaponThrowGrenade(void *thrower, void *victim, int32_t pitch, int32_t power, void *aimAt)
{
    typedef struct SfWgVec { int32_t vx, vy, vz, pad; } SfWgVec;
    typedef struct SfWgFrame { int16_t m[3][3]; int16_t pad; int32_t x, y, z; } SfWgFrame;
    typedef struct SfWgAnim { uint8_t pad00[12]; SfWgFrame *frame; uint8_t pad10[8]; SfWgFrame **frames; } SfWgAnim;
    typedef struct SfWgMove { SfWgVec pos; uint8_t pad10[16]; SfWgVec vel; uint8_t pad30[16]; SfWgVec launchPos; uint8_t pad50[16]; SfWgVec launchVel; uint8_t pad70[156]; SfWgVec aimPos; } SfWgMove;
    typedef struct SfWgCas { uint32_t flags; } SfWgCas;
    typedef struct SfWgGobj { uint8_t active; uint8_t flags1; int16_t id; uint8_t pad04[4]; SfWgAnim *anim; SfWgMove *move; SfWgCas *cas; } SfWgGobj;
    typedef struct SfWgMatrix { int16_t m[3][3]; int16_t pad; int32_t t[3]; } SfWgMatrix;
    typedef struct SfWgAngles { int16_t vx, vy, vz, pad; } SfWgAngles;
    extern int32_t gPlayerOffset;
    extern SfWgGobj *mGrenadeGobj[2];
    extern void **sfWgCamera_ __asm__("gCamera");
    extern SfWgMatrix *sfWgRotMatrixYXZ_(SfWgAngles *r, SfWgMatrix *m) __asm__("RotMatrixYXZ");
    extern void sfWgArc_(SfWgVec *from, SfWgVec *to, int32_t pitch, int32_t gravity, SfWgVec *vel) __asm__("WeaponCalcGrenadeArc");
    extern void sfWgReset_(SfWgGobj *gobj, SfWgVec *vel) __asm__("MovementGobjReset");
    extern void sfWgAdd_(SfWgGobj *gobj) __asm__("MovementAddGobj");
    extern void sfWgAddAnim_(void *display, SfWgAnim *anim) __asm__("EGSDisplayAddAnim");
    extern void sfWgQueue_(void (*callback)(), int32_t delay, SfWgGobj *arg) __asm__("EGSDisplayQueueInterrupt");
    extern void iWeaponGrenadeCB();
#define gobj ((SfWgGobj *)thrower)
#define target ((SfWgGobj *)victim)
#define aim ((SfWgVec *)aimAt)
    SfWgVec vel;
    SfWgVec dir;
    SfWgVec ang;
    SfWgVec pos;
    SfWgVec dest;
    SfWgVec base;
    SfWgGobj **slot;
    SfWgGobj *grenade;
    void *display;
    int32_t spread;

    if (gobj->id != gPlayerOffset) {
        slot = &mGrenadeGobj[1];
    } else {
        slot = &mGrenadeGobj[0];
    }
    grenade = *slot;
    pos.vx = gobj->anim->frames[8]->x;
    pos.vy = gobj->anim->frames[8]->y;
    pos.vz = gobj->anim->frames[8]->z;
    pos.vy = -pos.vy;
    if (target == NULL && aim == NULL) {
        if (gobj->cas->flags & 0x2000000) {
            dir.vx = gobj->anim->frames[0]->m[0][2];
            dir.vy = gobj->anim->frames[0]->m[1][2];
            dir.vz = gobj->anim->frames[0]->m[2][2];
            dir.vy = -dir.vy;
            dir.vx = -dir.vx;
            dir.vy = -dir.vy;
            dir.vz = -dir.vz;
        } else {
            dir.vx = gobj->anim->frame->m[0][2];
            dir.vy = gobj->anim->frame->m[1][2];
            dir.vz = gobj->anim->frame->m[2][2];
            dir.vy = -dir.vy;
        }
        ang.vy = ratan2(dir.vx, dir.vz);
        pitch = (pitch << 10) >= 0 ? (pitch << 10) >> 12 : -(-(pitch << 10) >> 12);
        ang.vx = -pitch;
        ang.vz = 0;
        {
            SfWgMatrix m;
            SfWgAngles r;

            r.vx = -ang.vx;
            r.vy = ang.vy;
            r.vz = -ang.vz;
            sfWgRotMatrixYXZ_(&r, &m);
            m.m[0][1] = -m.m[0][1];
            m.m[1][0] = -m.m[1][0];
            m.m[1][2] = -m.m[1][2];
            m.m[2][1] = -m.m[2][1];
            dir.vx = m.m[0][2];
            dir.vy = m.m[1][2];
            dir.vz = m.m[2][2];
        }
        vel.vx = EGSMathFIXMul(dir.vx, 0x40000);
        vel.vy = EGSMathFIXMul(dir.vy, 0x40000);
        vel.vz = EGSMathFIXMul(dir.vz, 0x40000);
        base = gobj->move->vel;
        vel.vx += base.vx;
        vel.vy += base.vy;
        vel.vz += base.vz;
    } else {
        if (aim != NULL) {
            dest.vx = aim->vx;
            dest.vy = aim->vy;
            dest.vz = aim->vz;
        } else {
            if (target->move != NULL) {
                dest = target->move->aimPos;
            } else {
                dest = target->move->pos;
            }
            if (power != 0) {
                spread = power >> 1;
                dest.vx += rand() % power - spread;
                dest.vz += rand() % power - spread;
            }
        }
        sfWgArc_(&pos, &dest, pitch, -1024, &vel);
    }
    base.vx = 0;
    base.vy = 0;
    sfWgReset_(grenade, &base);
    grenade->move->launchPos = pos;
    grenade->move->launchVel = vel;
    sfWgAdd_(grenade);
    display = *sfWgCamera_;
    grenade->flags1 = 0;
    sfWgAddAnim_(display, grenade->anim);
    sfWgQueue_(iWeaponGrenadeCB, 1, grenade);
    grenade->active = 0;
#undef gobj
#undef target
#undef aim
}
#endif

/* SF1 unit: main_a_retail part 67 of 278 */
/* PlayerChangeSniperWpnCAS: retail 0x80027A4C, 108 bytes; prototype 0x80028F80 (SIPHON.MAP). */
void PlayerChangeSniperWpnCAS(int16_t index)
{
    extern SfLevelObjectRecord76 * gameObjectsInfo;
    extern void SniperSetMode(int32_t mode);
    if (**(uint32_t **)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[index] + 52) + 16) & 0x200)
        SniperSetMode(1);
}


/* SF1 unit: demo_map_matches part 124 of 270 */
/* 0x80027AB8: PlayerReloadCAS (address-order counterpart of PlayerReloadCAS in the prototype and demo SIPHON.MAP files (demo 0x8002923C, between PlayerChangeSniperWpnCAS and PlayerReinit); kept under its existing data-table name, and retail adds a mode argument and the mode-100 sound path). Starts a reload for a game object's weapon: for mode 100 plays the reload sound CAS callback; otherwise, outside sniper modes 2 and 3, reloads (WeaponReload) and requests CAS action 5 when ready, then action 0x3E, or 0x55 for the manual-reload weapons 6, 7 and 16. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void PlayerReloadCAS(int16_t id, int32_t mode)
{
    typedef struct SfRlCasState {
        uint8_t opaque00[60];
        int32_t state;
    } SfRlCasState;
    typedef struct SfRlCas {
        uint8_t opaque000[408];
        SfRlCasState *state;
    } SfRlCas;
    typedef struct SfRlGobj {
        uint8_t opaque00[2];
        int16_t id;
        uint8_t opaque04[8];
        SfRlCas *cas;
    } SfRlGobj;
    extern int32_t gCurrentWeapon[];
    SfRlGobj *gobj = *(SfRlGobj **)((uint8_t *)&gameObjectsInfo[id] + 0x34);
    int32_t weapon;
    int32_t kind;
    uint8_t manual;

    if (gobj->id != gPlayerOffset) {
        weapon = *((uint8_t *)&gameObjectsInfo[gobj->id] + 36);
        if (weapon == 0) {
            kind = *(int32_t *)((uint8_t *)&gameObjectsInfo[gobj->id] + 36) & 0x3000;
            if (kind != 0x1000) {
                weapon = kind == 0x2000 ? 0x14 : 0;
            } else {
                weapon = 0x13;
            }
        }
    } else {
        weapon = gCurrentWeapon[0];
    }
    if (mode == 100) {
        WeaponPlayReloadSndCASAnimCB(id, 100, 1);
    } else if ((uint32_t)(gSniperMode - 2) >= 2) {
        manual = 0;
        if (weapon == 0x10 || (uint32_t)(weapon - 6) < 2) {
            manual = 1;
        }
        if ((uint8_t)WeaponReload(weapon) || manual) {
            if (gobj->cas->state->state == 5) {
                CASRequestAction(gobj->id, 5);
            }
            if (!manual) {
                CASRequestAction(gobj->id, 0x3E);
            } else {
                CASRequestAction(gobj->id, 0x55);
            }
        }
    }
}
#endif


/* SF1 unit: claude_main_r4 part 16 of 19 */
/* 0x80027C4C: PlayerReinit (prototype MAP name; UnfilteredSyphon player.c). Restores the player's health 150 and armour 600, re-adds the start weapons (pistol ammo x3, weapon 13, taser 99, weapon 21; weapon 18 from level 15 on), re-inits the CAS, selects and re-attaches the pistol, updates the weapon icon (InterfaceRefreshWeaponIcon) and, unless SfByte_80116AF0 is set, preserves the player state (sub_80092590). Retail loads gObjPlayer before the stack prologue. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching; host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void PlayerReinit(void)
{
    typedef struct SfPrHealth {
        uint8_t pad00[6];
        int16_t armor;
        int16_t health;
    } SfPrHealth;
    typedef struct SfPrObj {
        uint8_t pad00[24];
        SfPrHealth *healthInfo;
    } SfPrObj;
    typedef struct SfPrWeapon {
        uint8_t pad00[10];
        uint8_t startAmmo;
        uint8_t pad0B[21];
    } SfPrWeapon;
    extern SfPrWeapon sfPrWeapons[] __asm__("gWeaponInfo");
    extern int16_t sfPrLevel[] __asm__("gSysInfo");
    extern uint8_t SfByte_80116AF0;
    extern void PlayerCASInit(uint8_t *gobj, int32_t mode);
    extern void WeaponAdd(int32_t weapon, int32_t ammo);
    extern void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t quiet);
    extern void WeaponReplace(uint8_t *gobj);
    extern void InterfaceRefreshWeaponIcon(void);
    extern void sub_80092590(void);

    ((SfPrObj *)gObjPlayer)->healthInfo->health = 150;
    ((SfPrObj *)gObjPlayer)->healthInfo->armor = 600;
    WeaponAdd(1, sfPrWeapons[1].startAmmo * 3);
    WeaponAdd(13, sfPrWeapons[13].startAmmo);
    WeaponAdd(14, 99);
    WeaponAdd(21, 0);
    if (sfPrLevel[0] >= 15) {
        WeaponAdd(18, 0);
    }
    PlayerCASInit(gObjPlayer, 1);
    WeaponSelect(gObjPlayer, 1, 1);
    WeaponReplace(gObjPlayer);
    InterfaceRefreshWeaponIcon();
    if (!SfByte_80116AF0) {
        sub_80092590();
    }
}
#endif


/* SF1 unit: main_a_retail part 95 of 278 */
/* PlayerConfirmOrders: retail 0x80027D3C, 104 bytes; prototype 0x800291E4 (SIPHON.MAP). */
void PlayerConfirmOrders(void)
{
    extern int32_t gPlayerOffset;
    extern uint8_t gPlayerRadioFlag;
    extern uint8_t SfConfirmOrdersXAList[];
    extern void SysStopXA(void);
    extern void SysSoundPlayRandXA(void *list);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    SysStopXA();
    SysSoundPlayRandXA(SfConfirmOrdersXAList);
    if (gPlayerRadioFlag)
        SysPostMessage(44, 4, gPlayerOffset, gPlayerOffset, 0, 0, 0, 0);
}

/* PlayerFailMission: retail 0x80027DA4, 40 bytes; prototype 0x8002924C (SIPHON.MAP). */
void PlayerFailMission(void)
{
    extern uint8_t SfFailMissionXAList[];
    extern void SysSoundPlayRandXA(void *list);
    SysSoundPlayRandXA(SfFailMissionXAList);
}


/* SF1 unit: claude_main_r5 part 17 of 17 */
/* 0x80027DCC: sub_80027DCC (retail inventory name; referenced only from the callback table at 0x80104208). Plays song channel 2 (SysPlaySong(0, 2, 0, 0)). Reconstructed from the US retail executable. PS1-only: host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void sub_80027DCC(void)
{
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);

    SysPlaySong(0, 2, 0, 0);
}
#endif

/* SF1 unit: counterpart_matches part 60 of 127 */
/* 0x80027DF8: PlayerRollSndCASAnimCB (demo MAP name only: the slot between PlayerFailMission and SYSCasInit). Requests CAS action 13 for the player while sniper mode is active. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void PlayerRollSndCASAnimCB(void)
{
    extern uint32_t gSniperMode;
    extern int32_t gPlayerOffset;
    extern void CASRequestAction(int32_t id, int32_t action);

    if (gSniperMode != 0) {
        CASRequestAction(gPlayerOffset, 13);
    }
}


/* SF1 unit: main_a_retail part 206 of 278 */
/* SYSCasInit: retail 0x80027E2C, 36 bytes; prototype 0x80029274 (SIPHON.MAP). */
void SYSCasInit(void)
{
    extern uint8_t SfCASNotifyData[16];
    extern int16_t mCASDelayGobjID;
    extern uint32_t mCASDelayTime;
    extern uint32_t mCASDelayStartTime;
#ifdef SF_PS1_MATCHING
    extern uint32_t sfCASGobjListWord __asm__("mCASGobjList");
#define SF_CAS_GOBJ_LIST sfCASGobjListWord
#else
#define SF_CAS_GOBJ_LIST mCASGobjList[0]
#endif
    *(uint32_t *)(SfCASNotifyData + 4) = 0;
    SF_CAS_GOBJ_LIST = 0;
    mCASDelayGobjID = -1;
    mCASDelayTime = 0;
    mCASDelayStartTime = 0;
#undef SF_CAS_GOBJ_LIST
}


/* SF1 unit: demo_map_matches part 172 of 270 */
/* 0x80027E50: CASAnimEventCB (prototype counterpart func_80029298 (cas.c, static), unnamed in both MAPs). CAS animation event callback: clears the event bit in the action's animation header, runs the start hook on animation start, walks the action's event list for a matching frame event (0x04xxxxxx) or end event, re-arms the next frame event (or the first, when the sequence's terminal entry for the current blend mode is -1) and calls the event handler; then, if the action occupies a pending queue slot whose done-event matches, marks that slot done, records its set/request/sub, and on animation start requests the sequence's next action and queues a deferred start record, requesting CAS action 0x5B (0x5A in the prototype). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void CASAnimEventCB(int32_t unused, uint32_t event, void *infoArg)
{
    typedef struct { uint8_t pad00[4]; uint8_t setId; } SfCeSet;
    typedef struct { int32_t id; int32_t action; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; SfCeSet *set; } SfCeInfo;
    typedef struct { uint8_t pad00[9]; int8_t ends[3]; uint8_t pad0C[3]; uint8_t nextAction; void *onStart; uint8_t startMsg; } SfCeSeq;
    typedef struct { uint8_t pad00[32]; uint32_t eventMask; uint8_t pad24[4]; int32_t unk28; } SfCeHA;
    typedef struct { int32_t code; void (*fn)(int32_t id, int32_t set, int32_t i); } SfCeEvent;
    typedef struct { uint8_t pad00[4]; uint32_t event; } SfCeDone;
    typedef struct { uint8_t hasEvents; uint8_t pad01[19]; SfCeDone done; SfCeEvent *events; } SfCeAction;
    typedef struct { int32_t id; uint8_t pad04[4]; uint8_t req0; uint8_t mode; uint8_t pad0A[2]; int32_t sub; SfCeSet *set; } SfCeDeferred;
    typedef struct { uint8_t pad00[4]; int32_t action[3]; int32_t state[3]; int32_t set[3]; uint8_t req[3][2]; uint8_t pad2E[2]; int32_t sub[3]; uint8_t pad3C[40]; int16_t numDeferred; uint8_t pad66[2]; SfCeDeferred deferred[1]; } SfCeSlots;
    typedef struct { uint8_t pad00[8]; SfCeSlots slots; } SfCeQueue;
    typedef struct { uint8_t pad00[12]; SfCeQueue *queue; uint8_t pad10[4]; SfCeAction *actionTable; } SfCeCas;
    typedef struct { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; void *anim; uint8_t pad0C[4]; SfCeCas *cas; } SfCeRt;
    typedef struct { uint8_t pad00[52]; SfCeRt *runtime; uint8_t pad38[20]; } SfCeObjInfo;
    extern SfCeObjInfo *sfCeInfos __asm__("gameObjectsInfo");
    extern SfCeHA *SfCeGetHA(void *anim, int32_t action) __asm__("EGSDisplayGetHA");
    extern void SfCeStart(SfCeRt *rt, int32_t action, int32_t flag) __asm__("CASSwapActionFlags");
    extern SfCeSeq *SfCeGetSeq(SfCeSet *set, int32_t mode, int32_t sub) __asm__("CASGetAnimSequence");
    extern void SfCeRequest(int32_t id, int32_t action) __asm__("CASRequestAction");
#define info ((SfCeInfo *)infoArg)
    int32_t slot;
    SfCeRt *rt;
    SfCeHA *ha;
    SfCeSlots *t;
    SfCeAction *action;
    SfCeDone *done;
    SfCeEvent *events;
    SfCeSeq *seq;
    int32_t i;
    int32_t j;
    int32_t hit;
    uint8_t found;

    rt = sfCeInfos[info->id].runtime;
    ha = SfCeGetHA(rt->anim, info->action);
    ha->eventMask &= ~event;
    slot = -1;
    t = &rt->cas->queue->slots;
    action = rt->cas->actionTable;
    if (action == NULL) {
        return;
    }
    action = &action[info->action];
    done = &action->done;
    events = action->events;
    if (action->hasEvents) {
        if (event == 0x80000000) {
            SfCeStart(rt, info->action, -1);
        }
        if (events != NULL) {
            i = 0;
            hit = -1;
            found = 0;
            if (events->code != -1) {
                do {
                    uint32_t kind = event & 0xFFFF0000;
                    int32_t code = event & 0xFF;

                    if ((event & 0xFFFF0000) == 0x04000000 && (event & 0xFF) == events[i].code) {
                        found = 1;
                        if (events[i + 1].code != -1) {
                            hit = i + 1;
                        } else {
                            SfCeSeq *s = SfCeGetSeq(info->set, info->mode, info->sub);
                            if ((ha->unk28 == 0x8000 && s->ends[0] == -1)
                                || (ha->unk28 == 0x4000 && s->ends[1] == -1) || s->ends[2] == -1) {
                                hit = 0;
                            }
                        }
                        if (hit != -1) {
                            uint32_t m = ha->eventMask & ~0xFF;
                            int32_t c = events[hit].code | 0x04000000;
                            ha->eventMask = m | c;
                        }
                    } else if ((event & 0xFFFF0000) == 0x80000000 && events[i].code == -1) {
                        found = 1;
                    }
                    if (found) {
                        events[i].fn(rt->id, info->set->setId, i);
                        break;
                    }
                    i++;
                } while (events[i].code != -1);
            }
        }
    }
    for (j = 0; j < 3; j++) {
        if (t->action[j] != 0xFF && t->action[j] == info->action) {
            slot = j;
            break;
        }
    }
    if (slot != -1 && t->state[slot] == 1 && (event & 0xFFFF0000) == done->event) {
        t->state[slot] = 2;
        t->set[slot] = info->set->setId;
        t->req[slot][0] = info->req0;
        t->req[slot][1] = info->mode;
        t->sub[slot] = info->sub;
        SfCeRequest(rt->id, 0x5B);
    }
    if (event == 0x80000000) {
        seq = SfCeGetSeq(info->set, info->mode, info->sub);
        if (seq->nextAction != 0) {
            SfCeRequest(rt->id, seq->nextAction);
        }
        if (seq->onStart != NULL || seq->startMsg != 0) {
            int32_t n = t->numDeferred;

            t->deferred[n].id = info->id;
            t->deferred[n].req0 = info->req0;
            t->deferred[n].mode = info->mode;
            t->deferred[n].sub = info->sub;
            t->deferred[n].set = info->set;
            t->numDeferred++;
            SfCeRequest(rt->id, 0x5B);
        }
    }
#undef info
}
#endif


