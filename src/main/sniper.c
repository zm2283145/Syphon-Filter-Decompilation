/* SF1 unit: counterpart_matches part 70 of 128 */
/* 0x8002FA48: SniperSetMode (prototype and demo MAP name). Enters scope mode 2 for the sniper weapons (12, 13, 18) when the player is not in state 8, otherwise mode 1 (mode 0 for weapons 19 and 20); clears the mode when switched off. Returns whether sniper mode is active. The retail body adds a call to StreamWaitVramSwap on the scope path. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint8_t SniperSetMode(uint8_t on)
{
    extern int32_t gCurrentWeapon[];
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfSniperPlayer[] __asm__("gObjPlayer");
#else
#define sfSniperPlayer (&gObjPlayer)
#endif
    extern void StreamWaitVramSwap(void);
    extern void ObjectAimModeEnter(int32_t mode);
    extern void ObjectAimModeExit(void);
    int32_t mode;

    if (on == 1) {
        if ((gCurrentWeapon[0] == 12 || gCurrentWeapon[0] == 13 || gCurrentWeapon[0] == 18)
            && *(*(uint8_t **)(sfSniperPlayer[0] + 16) + 8) != 8) {
            StreamWaitVramSwap();
            mode = 2;
        } else {
            mode = 1;
            if (gCurrentWeapon[0] == 19 || gCurrentWeapon[0] == 20)
                mode = 0;
        }
        ObjectAimModeEnter(mode);
    } else {
        ObjectAimModeExit();
    }
    return gSniperMode != 0;
}


/* SF1 unit: game_control_callers part 2 of 4 */
uint32_t SniperToggleMode(void)
{
    return (uint8_t)sf_lower_sniper_mode_request(gSniperMode == 0u);
}


/* SF1 unit: main_a_retail part 246 of 278 */
/* SniperSetupCamera: retail 0x8002FB1C, 252 bytes; prototype 0x800308B0 (SIPHON.MAP). */
int32_t SniperSetupCamera(void)
{
    typedef struct { uint8_t pad[3356]; int32_t fov; uint8_t pad2[32]; uint8_t flag; } SfSniperCamView;
#ifdef SF_PS1_MATCHING
    extern SfSniperCamView sniperCam __asm__("gSniperCam");
#else
    /* host builds: launder the pointer; the host gSniperCam view is smaller than the camera */
    SfSniperCamView *volatile sniperCamHost = (SfSniperCamView *)(void *)&gSniperCam;
#define sniperCam (*sniperCamHost)
#endif
    extern uint8_t gSniperView[];
    extern uint8_t SfSniperCamMode[];
    extern uint8_t SfSniperCamParams[];
    extern int32_t SfSniperViewFov;
    extern int32_t SfSniperViewFovTarget;
    extern SfCamera *gCamera;
    extern uint8_t CameraInit(uint8_t *cam, uint8_t *camera, SfOffset4 *position, SfOffset4 *angle, int32_t fov,
                              void *view, uint8_t priority, int32_t a7, uint8_t *mode, uint8_t *params, uint8_t activate, uint8_t display);
    CameraInit((uint8_t *)&sniperCam, 0, 0, 0, 827, gSniperView, 2, 1000, SfSniperCamMode, SfSniperCamParams, 0, 0);
    CameraSetParent((SfCamera *)&sniperCam, (const SfParentLink *)gCamera);
    sniperCam.fov = 137;
    sniperCam.flag = 1;
    CameraAccessMoveInfo((SfCamera *)&sniperCam, 1, 8, 2);
    sniperCam.fov = 827;
    sniperCam.flag = 1;
    CameraAccessMoveInfo((SfCamera *)&sniperCam, 1, 8, 3);
    SfSniperViewFov = 827;
    SfSniperViewFovTarget = 827;
    return 1;
#ifndef SF_PS1_MATCHING
#undef sniperCam
#endif
}


/* SF1 unit: main_a_retail part 262 of 278 */
/* SniperGetCam: retail 0x8002FC18, 68 bytes; prototype 0x800309AC (SIPHON.MAP). */
SfCamera *SniperGetCam(void)
{
    switch (gSniperMode) {
    case 2:
        return (SfCamera *)&gSniperCam;
    case 3:
    case 4:
        return gCamera;
    default:
        return 0;
    }
}


/* SF1 unit: main_a_retail part 32 of 278 */
/* SniperGetTarget: retail 0x8002FC5C, 188 bytes; prototype 0x800309F0 (SIPHON.MAP). */
void * SniperGetTarget(int32_t * out)
{
    extern uint32_t gameObjectsInfoWords[];
    extern uint8_t SfSniperData[];
    extern int32_t gLevelGameObjCountWords[];
    extern int32_t gSniperBonesHit;
    uint8_t *gobj;
    int32_t result = -1;
    if (out != 0) {
        int32_t *type = (int32_t *)(SfSniperData + 0x28);
        if (*type == 1) {
            int32_t id;
            gobj = (uint8_t *)type - 8;
            if (gobj != 0)
                id = *(uint16_t *)(*(uint8_t **)(gobj + 72) + 20) & 0x3ff;
            else
                id = -1;
            if (id >= 0 && id < gLevelGameObjCountWords[0]
                    && *(*(uint8_t **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + id * 76 + 52) + 34) == 2
                    && gSniperBonesHit != 0)
                result = id;
        }
        *out = result;
    }
    return SfSniperData;
}


/* SF1 unit: counterpart_matches part 93 of 128 */
#ifndef SF_PS1_MATCHING
#undef sfRhCamera
#undef SfGabeCacheAddress
#endif

/* 0x8002FD18: SniperCheckHits (prototype and demo MAP name). Walks the sorted LOS hits for the sniper shot: records the first non-object blocker, stops at the first hit that is not a live character, and for a character hit runs the bone LOS test; on a bone hit it records the hit bones and object, shows or refreshes the head-shot marker for a head hit with a head-shot-capable weapon, and flags the object as shot. Characters whose boxes were hit without a bone hit are recorded as the box hit and have their shot flags cleared. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SniperCheckHits(int32_t weapon)
{
    extern uint32_t losSortedCount[];
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfSchSorted[] __asm__("losHitsSorted");
#else
    extern uint8_t **SfHostLosHitsSorted(void);
    extern SfLevelObjectRecord76 *gameObjectsInfo;
#define sfSchSorted (SfHostLosHitsSorted())
#endif
    extern int32_t gSniperBonesHit;
    extern void *losBlocker;
    extern uint32_t gSniperMode;
    extern uint32_t HMDLOSLoop(uint8_t *gobj);
    extern uint16_t TextAddMarker(uint16_t marker, char *str, int32_t ticks, void *sprites);
    extern int16_t gSniperGobjHit;
    extern int16_t gSniperGobjBoxHit;
    extern uint16_t SfHalf_80115E98;
    extern char *gHeadShotMsg[];
    typedef struct SfSchWeapon { uint8_t pad_0[9]; uint8_t headshot; uint8_t pad_a[22]; } SfSchWeapon;
#ifdef SF_PS1_MATCHING
    extern SfSchWeapon sfSchWeapon[] __asm__("gWeaponInfo");
#else
    extern uint8_t gWeaponInfo[];
#define sfSchWeapon ((SfSchWeapon *)(void *)gWeaponInfo)
#endif
    extern void TextExtendStringExpiry(uint16_t marker, int32_t ticks);
    int32_t count = losSortedCount[0];
    int32_t i;
    uint8_t *hit;
    uint8_t *obj;
    int32_t id;
    uint32_t bones;

    gSniperBonesHit = 0;
    gSniperGobjHit = -1;
    gSniperGobjBoxHit = -1;
    for (i = 0; i < count; i++) {
        hit = sfSchSorted[i];
        id = -1;
        if (hit != 0 && *(int32_t *)(hit + 8) == 1) {
            id = *(uint16_t *)(*(uint8_t **)(hit + 72) + 20) & 0x3FF;
        }
        if (*(int32_t *)(hit + 8) != 2) {
            losBlocker = hit;
        }
        if (id == -1) {
            if (*(int32_t *)(hit + 8) == 2) {
                continue;
            }
            break;
        }
        obj = *(uint8_t **)((uint8_t *)&gameObjectsInfo[id] + 52);
        if (obj[34] != 2) {
            break;
        }
        *(uint32_t *)(*(uint8_t **)(obj + 20) + 212) &= 0xFFFF3FFF;
        bones = HMDLOSLoop(*(uint8_t **)(obj + 8));
        if (bones != 0) {
            gSniperBonesHit = bones;
            gSniperGobjHit = id;
            if ((bones & 1) && *(int16_t *)(*(uint8_t **)(obj + 24) + 8) > 0 && gSniperMode == 1
                && sfSchWeapon[weapon].headshot != 0 && *(int16_t *)(*(uint8_t **)(obj + 24) + 8) != 32767) {
                if (SfHalf_80115E98 == 0xFFFF) {
                    SfHalf_80115E98 = TextAddMarker((uint16_t)id, gHeadShotMsg[0], 8, 0);
                } else {
                    TextExtendStringExpiry(SfHalf_80115E98, 8);
                }
                *(uint32_t *)(*(uint8_t **)(obj + 20) + 212) |= 0x8000;
            }
            *(uint32_t *)(*(uint8_t **)(obj + 20) + 212) |= 0x4000;
            break;
        }
        {
            uint32_t *flags = (uint32_t *)(*(uint8_t **)(obj + 20) + 212);
            uint32_t value = *flags;
            gSniperGobjBoxHit = id;
            *flags = value & 0xFFFF3FFF;
        }
    }
}

/* SF1 unit: counterpart_matches part 120 of 128 */
/* 0x8002FF6C: SniperCheckLOS (prototype and demo MAP name). Casts the sniper line of sight for the frame. Outside the non-scope modes 2-4 it builds the view from the camera parameters (weapons 19 and 20 use the camera frame info and the scope eye, others the difference of the two camera parameter vectors and the camera matrix origin), runs _LOSPointAlongAngleDirectionYXZ and requests the aim; in modes 2-4 it casts along the camera forward axis with _LOSPointAlongDirection. It then runs SniperCheckHits, drops the head-shot marker when its text is gone or the head is no longer hit, records the blocker hit (position, normal, the whole hit and its material bits) and, new in retail, also drops the marker when the blocker object differs from the previous blocker, sets the no-hit flag when nothing blocks, and copies the LOS window list. SfWord_80115EA4 is sWindowCount by SCUS-94362 demo MAP (sha256 a53e94afceadd6550cbad22605889bcebd757f0d6cddb5997599d3535799853c) neighbourhood (gSniperBonesHit + 0x14 in both builds); the data transcription currently labels 0x80115EAC with that name, so the address name is kept here. sWindowArray follows the same demo MAP name. The SfSniper* names are authored aliases inside SfSniperData and the no-hit byte so retail's separate address forms are kept. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void SniperCheckLOS(void *gobj)
{
    typedef struct SfSclRequest {
        SfTransformVector4 *from;
        SfTransformVector4 *to;
        uint8_t *ignore;
        int32_t ignore_target;
        SfTransformVector4 *dir;
        SfTransformVector4 *angles;
        int32_t length;
        uint8_t *no_hit;
        SfTransformVector4 *hit_pos;
        SfTransformVector4 *hit_normal;
        int32_t hit_info;
        int32_t *window_hit;
        void *window_info;
    } SfSclRequest;
    typedef struct SfSclHit {
        int32_t pad_00[2];
        int32_t kind;
        int32_t pad_0c;
        SfTransformVector4 normal;
        SfTransformVector4 pos;
        uint8_t pad_30[24];
        uint8_t *owner;
        int16_t *poly;
    } SfSclHit;
    extern int32_t gCurrentWeapon[];
    extern uint32_t gSniperMode;
    extern void *losBlocker;
    extern int32_t losWindowCount;
    extern int32_t losWindowArray[];
    extern int32_t sWindowArray[];
    extern int32_t SfWord_80115EA4;
    extern int32_t gSniperBonesHit;
    extern int16_t gSniperGobjHit;
    extern uint16_t SfHalf_80115E98;
    extern uint8_t SfSniperData[];
    extern int32_t SfWord_80116658;
    extern uint8_t SfByte_8011665C;
    extern int32_t SfData_80116660[];
#ifdef SF_PS1_MATCHING
    extern uint8_t SfSniperNoHit[];
    extern SfTransformVector4 SfSniperHitNormal;
    extern SfSclHit SfSniperLastHit;
    extern uint8_t SfSniperWindowInfo[];
#define SF_SCL_NO_HIT SfSniperNoHit
#define SF_SCL_HIT_NORMAL (&SfSniperHitNormal)
#define SF_SCL_LAST_HIT (&SfSniperLastHit)
#define SF_SCL_WINDOW_INFO SfSniperWindowInfo
#else
#define SF_SCL_NO_HIT (&SfByte_8011665C)
#define SF_SCL_HIT_NORMAL ((SfTransformVector4 *)(SfSniperData + 16))
#define SF_SCL_LAST_HIT ((SfSclHit *)(SfSniperData + 32))
#define SF_SCL_WINDOW_INFO (SfSniperData + 112)
#endif
    extern uint8_t CameraAccessFrameInfo(uint8_t *camera, int32_t frame, int32_t which, int32_t access);
    extern int32_t _LOSPointAlongDirection(void *los_view);
    extern int32_t _LOSPointAlongAngleDirectionYXZ(void *los_view);
    extern void AnimateGobjRequestAim(uint8_t *gobj, void *point, uint8_t mode, uint8_t heavy);
    extern void SniperCheckHits(int32_t weapon);
    extern int32_t TextIsStringShowing(uint16_t id);
    extern void TextRemoveString(int32_t id);
#define SF_SCL_CAM ((uint8_t *)gCamera)
#define SF_SCL_MATRIX (**(SfGteMatrix ***)SF_SCL_CAM)
#define SF_SCL_PARAM(flag, src, dst)                      \
    if (*(int32_t *)(SF_SCL_CAM + (flag)) == 0) {         \
        (dst).x = ((SfTransformVector4 *)(SF_SCL_CAM + (src)))->x;  \
    } else {                                              \
        (dst) = *(SfTransformVector4 *)(SF_SCL_CAM + (src));        \
    }
#define SF_SCL_HIT_POS ((SfTransformVector4 *)SfSniperData)
#define SF_SCL_HIT_ID(h) ((h) != 0 ? ((h)->kind == 1 ? *(uint16_t *)((h)->owner + 20) & 0x3FF : -1) : -1)
#define SF_SCL_REQUEST(req, fromv, field, dirv)        \
    (req).from = &(fromv);                             \
    (req).ignore = gobj;                              \
    (req).ignore_target = 0;                           \
    (req).field = &(dirv);                             \
    (req).length = 6400;                               \
    (req).no_hit = SF_SCL_NO_HIT;                      \
    (req).hit_pos = SF_SCL_HIT_POS;                    \
    (req).hit_normal = SF_SCL_HIT_NORMAL;              \
    (req).hit_info = 0;                                \
    (req).window_hit = SfData_80116660;                \
    (req).window_info = SF_SCL_WINDOW_INFO;
    int32_t weapon = gCurrentWeapon[0];
    uint32_t i;
    SfSclHit *blocker;
    SfTransformVector4 dir;
    SfTransformVector4 pos;
    SfTransformVector4 spare; /* reserves the original stack frame layout */

    (void)spare;
    if (gSniperMode != 2 && gSniperMode != 3 && gSniperMode != 4) {
        if (weapon == 19 || weapon == 20) {
            SF_SCL_PARAM(2380, 2436, dir)
            CameraAccessFrameInfo(SF_SCL_CAM, 0, 1, 1);
            pos = *(SfTransformVector4 *)(SF_SCL_CAM + 3356);
        } else {
            SfTransformVector4 a;
            SfTransformVector4 b;
            int32_t spare_words[2]; /* reserves the original stack frame layout */

            (void)spare_words;
            SF_SCL_PARAM(2380, 2436, a)
            SF_SCL_PARAM(2704, 2760, b)
            dir.x = a.x - b.x;
            dir.y = a.y - b.y;
            dir.z = a.z - b.z;
            pos.x = SF_SCL_MATRIX->t[0];
            pos.y = SF_SCL_MATRIX->t[1];
            pos.z = SF_SCL_MATRIX->t[2];
            pos.y = -pos.y;
        }
        {
            SfSclRequest req;

            SF_SCL_REQUEST(req, pos, angles, dir)
            _LOSPointAlongAngleDirectionYXZ(&req);
        }
        AnimateGobjRequestAim(gobj, SF_SCL_HIT_POS, 0, 0);
    } else {
        SfTransformVector4 eye;
        SfTransformVector4 fwd;
        SfSclRequest req;

        eye.x = SF_SCL_MATRIX->t[0];
        eye.y = SF_SCL_MATRIX->t[1];
        eye.z = SF_SCL_MATRIX->t[2];
        eye.y = -eye.y;
        fwd.x = SF_SCL_MATRIX->m[0][2];
        fwd.y = SF_SCL_MATRIX->m[1][2];
        fwd.z = SF_SCL_MATRIX->m[2][2];
        fwd.y = -fwd.y;
        SF_SCL_REQUEST(req, eye, dir, fwd)
        _LOSPointAlongDirection(&req);
    }
    SniperCheckHits(weapon);
    if (SfHalf_80115E98 != 0xFFFF) {
        if (TextIsStringShowing(SfHalf_80115E98) == 0) {
            SfHalf_80115E98 = 0xFFFF;
        } else if (gSniperGobjHit == -1 || !(gSniperBonesHit & 1)) {
            TextRemoveString(SfHalf_80115E98);
            SfHalf_80115E98 = 0xFFFF;
        }
    }
    if (losBlocker != 0) {
        blocker = losBlocker;
        *SF_SCL_HIT_POS = blocker->pos;
        *SF_SCL_HIT_NORMAL = blocker->normal;
        if (SfHalf_80115E98 != 0xFFFF && SF_SCL_LAST_HIT->kind == 1
            && SF_SCL_HIT_ID(blocker) != SF_SCL_HIT_ID(SF_SCL_LAST_HIT)) {
            TextRemoveString(SfHalf_80115E98);
            SfHalf_80115E98 = 0xFFFF;
        }
        *SF_SCL_LAST_HIT = *blocker;
        SfWord_80116658 = ((SfSclHit *)losBlocker)->poly[1];
        SfWord_80116658 &= 0x3F;
    } else {
        SfByte_8011665C = 1;
    }
    for (i = 0; i < (uint32_t)losWindowCount; i++) {
        sWindowArray[i] = losWindowArray[i];
    }
    SfWord_80115EA4 = losWindowCount;
#undef SF_SCL_CAM
#undef SF_SCL_MATRIX
#undef SF_SCL_PARAM
#undef SF_SCL_HIT_POS
#undef SF_SCL_HIT_NORMAL
#undef SF_SCL_LAST_HIT
#undef SF_SCL_HIT_ID
#undef SF_SCL_REQUEST
#undef SF_SCL_NO_HIT
#undef SF_SCL_WINDOW_INFO
}


/* SF1 unit: main_a_retail part 217 of 278 */
/* SniperUpdate: retail 0x80030574, 272 bytes; prototype 0x800311F4 (SIPHON.MAP). */
void SniperUpdate(void)
{
    extern uint8_t mSniperCameraIsActive;
    extern int16_t SfSniperViewFlagA;
    extern int16_t SfSniperViewFlagB;
    extern int32_t gPlayerOffset;
    extern void SniperCheckLOS(void *gobj);
#ifdef SF_PS1_MATCHING
    extern uint8_t sfSniperCamFar[] __asm__("gSniperCam");
#define gSniperCam (*(SfGsCameraDisplayHead *)sfSniperCamFar)
#endif
    if (gSniperMode != 0)
        SniperCheckLOS(*(void **)((uint8_t *)&gameObjectsInfo[gPlayerOffset] + 52));
    if (mSniperCameraIsActive == 0 && SfSniperViewFlagB != 0 && SfSniperViewFlagA != 0) {
        mSniperCameraIsActive = 1;
        CameraActivateAndDisplay((SfCamera *)&gSniperCam, 1);
    } else if (mSniperCameraIsActive != 0 && (SfSniperViewFlagB == 0 || SfSniperViewFlagA == 0)) {
        *(int32_t *)(SF_MAIN_A_LAUNDER(&gSniperCam) + 3356) = 827;
        CameraAccessMoveInfo((SfCamera *)&gSniperCam, 1, 8, 0);
        mSniperCameraIsActive = 0;
        CameraActivateAndDisplay((SfCamera *)&gSniperCam, 0);
    }
#ifdef SF_PS1_MATCHING
#undef gSniperCam
#endif
}


/* SF1 unit: demo_map_matches part 184 of 270 */
/* 0x80030684: SniperShoot (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Resolve one sniper-weapon shot at the stored hit point. Damages every queued window object, hands weapon 16 to ParticleGrenadeLauncher, and with a recorded hit fires the explosive (19) or gas (20) effect or resolves the hit: object hits pick near, far, doubled-head or negated damage from the weapon table bitfields by bone mask (0x7FFF-health targets take the negated near damage), call the hit callback and apply DamageGOBJ (action 0x59 above near damage); terrain hits register a bullet mark and terrain effect. Misses draw the tracer. Updates the signed hit/miss streak. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void SniperShoot(void)
{
    typedef struct SfSsTarget { uint8_t unknown_00[96]; int16_t fx; uint8_t unknown_62[2]; SfTransformVector4 hitPos; uint8_t unknown_74[16]; SfTransformVector4 hitNormal; } SfSsTarget;
    typedef struct SfSsMove { SfTransformVector4 pos; } SfSsMove;
    typedef struct SfSsPlayer { uint8_t unknown_00[2]; int16_t id; uint8_t unknown_04[8]; SfSsMove *move; uint8_t unknown_10[4]; SfSsTarget *target; } SfSsPlayer;
    typedef struct SfSsFrame { uint8_t unknown_00[20]; int32_t t[3]; } SfSsFrame;
    typedef struct SfSsAnim { uint8_t unknown_00[12]; SfSsFrame *frame; } SfSsAnim;
    typedef struct SfSsHealth { uint8_t unknown_00[8]; int16_t health; } SfSsHealth;
    typedef struct SfSsObj { uint8_t unknown_00[2]; int16_t id; uint8_t unknown_04[4]; SfSsAnim *anim; void *move; uint8_t unknown_10[8]; SfSsHealth *healthInfo; uint8_t unknown_1C[6]; uint8_t npcState; } SfSsObj;
    typedef struct SfSsInfo { uint8_t unknown_00[36]; uint32_t flags; uint8_t unknown_28[12]; SfSsObj *runtime; uint8_t unknown_38[20]; } SfSsInfo;
    typedef struct SfSsHitObj { uint8_t unknown_00[20]; uint16_t id; } SfSsHitObj;
    typedef struct SfSsHit { uint8_t unknown_00[8]; int32_t kind; uint8_t unknown_0C[60]; SfSsHitObj *obj; uint8_t unknown_4C[4]; } SfSsHit;
    typedef struct SfSsDamage { uint32_t accuracy : 6; uint32_t nearDamage : 10; uint32_t farDamage : 10; uint32_t unknown_26 : 6; uint8_t unknown_04[28]; } SfSsDamage;
    extern SfSsPlayer *sfSsPlayer __asm__("gObjPlayer");
    extern int32_t sfSsWeapon __asm__("gCurrentWeapon");
    extern int32_t sfSsPlayerId __asm__("gPlayerOffset");
    extern SfSsInfo *sfSsInfos __asm__("gameObjectsInfo");
    extern SfTransformVector4 sfSsHitPos __asm__("SfSniperData");
    extern SfTransformVector4 sfSsHitNormal __asm__("SfSniperHitNormal");
    extern SfSsHit sfSsLastHit __asm__("SfSniperLastHit");
    extern uint32_t sfSsWindowCount __asm__("SfWord_80115EA4");
    extern SfSsObj *sfSsWindows[] __asm__("sWindowArray");
    extern SfSsDamage sfSsDamage[] __asm__("SfWord_8010C398");
    extern int32_t sfSsFx __asm__("SfWord_80116658");
    extern uint8_t sfSsNoHit __asm__("SfSniperNoHit");
    extern int32_t sfSsBones __asm__("gSniperBonesHit");
    extern int16_t sfSsBoxHit __asm__("gSniperGobjBoxHit");
    extern void (*sfSsHitCallback)(int16_t id, int32_t bones) __asm__("SfWord_80116B0C");
    extern int32_t sfSsStreak __asm__("SfWord_80116938");
    extern int16_t sfSsDefaultFx __asm__("SfHalf_80116A20");
    extern void sfSsDamageGobj(int16_t from, int16_t owner, int16_t id, int16_t damage, int16_t action) __asm__("DamageGOBJ");
    extern void sfSsGrenade(int32_t id, SfTransformVector4 *at) __asm__("ParticleGrenadeLauncher");
    extern void sfSsTracer(void *gobj, SfTransformVector4 *at, int32_t mode) __asm__("ParticleTracer");
    extern void sfSsExplode(int32_t id, void *at, uint8_t mode) __asm__("DamageExplosion");
    extern void sfSsGas(int32_t id, void *at, uint8_t mode) __asm__("DamageGasCloudStart");
    extern void sfSsHitWall(int32_t id, SfTransformVector4 *at, SfTransformVector4 *normal, int32_t color) __asm__("ParticleHitWall");
    extern void sfSsSound(int32_t kind, int32_t id, void *move, int32_t range) __asm__("NPCSoundGobj");
    extern void sfSsDistance(SfTransformVector4 *a, SfTransformVector4 *b, int32_t *out) __asm__("EGSGeometry_GetFuzzyDistancePoint2Point");
    extern int16_t sfSsDeathAction(int32_t weapon) __asm__("WeaponGetDeathAction");
    extern int32_t sfSsBulletTexture(int32_t fx) __asm__("BulletTextureGet");
    extern void sfSsRegister(SfTransformVector4 *at, SfTransformVector4 *normal, SfTransformVector4 *dir, int32_t texture, int32_t extra) __asm__("EGSDisplayRegisterDamage");
    extern void sfSsTerrain(int32_t id, SfTransformVector4 *at, SfTransformVector4 *normal, SfTransformVector4 *dir, int32_t fx) __asm__("DamageTerrain");
    SfTransformVector4 from;
    SfTransformVector4 at;
    int32_t dist;
    int32_t weapon;
    int32_t damage = 0;
    uint32_t i;
    SfSsObj *rt;
    int32_t bones;

    from = sfSsPlayer->move->pos;
    weapon = sfSsWeapon;
    sfSsPlayer->target->hitPos = sfSsHitPos;
    sfSsPlayer->target->hitNormal = sfSsHitNormal;
    if (sfSsWindowCount != 0) {
        for (i = 0; i < sfSsWindowCount; i++) {
            sfSsDamageGobj(sfSsPlayerId, sfSsPlayerId, sfSsWindows[i]->id, sfSsDamage[weapon].nearDamage, 0x892);
        }
    }
    if (weapon == 16) {
        sfSsGrenade(sfSsPlayerId, &sfSsHitPos);
        return;
    }
    if (sfSsNoHit == 0) {
        if (weapon == 19) {
            sfSsExplode(sfSsPlayerId, &sfSsHitPos, 1);
            return;
        }
        if (weapon == 20) {
            sfSsGas(sfSsPlayerId, &sfSsHitPos, 1);
            return;
        }
        if (sfSsLastHit.kind == 1) {
            rt = sfSsInfos[(&sfSsLastHit != 0 && sfSsLastHit.kind == 1) ? (sfSsLastHit.obj->id & 0x3FF) : -1].runtime;
            if (rt->npcState == 2) {
                if (sfSsBones) {
                    if (rt->healthInfo->health != 0x7FFF) {
                        if (sfSsHitCallback != 0) {
                            sfSsHitCallback(rt->id, sfSsBones);
                        }
                        bones = sfSsBones;
                        if (bones & 1) {
                            damage = sfSsDamage[weapon].nearDamage * 32;
                        } else if (bones & 0x6000) {
                            damage = sfSsDamage[weapon].nearDamage;
                            if (rt->id == sfSsPlayerId || (sfSsInfos[rt->id].flags & 0x4000)) {
                                damage = -damage;
                            }
                        } else if (bones & 0x8000) {
                            damage = 0;
                            sfSsHitWall(sfSsPlayerId, &sfSsHitPos, &sfSsHitNormal, 0xC0FFFF);
                        } else {
                            damage = sfSsDamage[weapon].farDamage;
                        }
                    } else {
                        damage = -sfSsDamage[weapon].nearDamage;
                    }
                } else if (sfSsBoxHit >= 0) {
                    sfSsSound(1, sfSsPlayerId, sfSsInfos[sfSsBoxHit].runtime->move, 480);
                }
            } else {
                at.x = rt->anim->frame->t[0];
                at.y = rt->anim->frame->t[1];
                at.z = rt->anim->frame->t[2];
                at.y = -at.y;
                sfSsDistance(&from, &at, &dist);
                if (dist < 961) {
                    damage = sfSsDamage[weapon].nearDamage;
                } else {
                    damage = sfSsDamage[weapon].farDamage;
                }
            }
            if (damage == 0) {
                return;
            }
            if (sfSsDamage[weapon].nearDamage < damage) {
                sfSsDamageGobj(sfSsPlayerId, sfSsPlayerId, rt->id, 0x7FFF, 0x59);
            } else {
                sfSsDamageGobj(sfSsPlayerId, sfSsPlayerId, rt->id, damage, sfSsDeathAction(weapon));
            }
            if (rt->npcState != 2) {
                return;
            }
            sfSsStreak = sfSsStreak < 0 ? 1 : sfSsStreak + 1;
            return;
        } else {
            SfTransformVector4 dir;
            int32_t fx;
            int32_t who;
            int32_t texture;

            dir.x = from.x - sfSsHitPos.x;
            dir.y = from.y - sfSsHitPos.y;
            dir.z = from.z - sfSsHitPos.z;
            if (sfSsFx == 0) {
                sfSsFx = sfSsDefaultFx;
            }
            fx = sfSsFx;
            who = sfSsPlayerId;
            sfSsPlayer->target->fx = fx;
            texture = sfSsBulletTexture(fx);
            if (texture != 0) {
                sfSsRegister(&sfSsHitPos, &sfSsHitNormal, &dir, texture, 0);
            }
            sfSsTerrain(who, &sfSsHitPos, &sfSsHitNormal, &dir, fx);
            sfSsStreak = sfSsStreak > 0 ? -1 : sfSsStreak - 1;
            return;
        }
    } else {
        sfSsPlayer->target->fx = 25;
        sfSsTracer(sfSsPlayer, &sfSsHitPos, 0);
    }
    sfSsStreak = sfSsStreak > 0 ? -1 : sfSsStreak - 1;
}
#endif


/* SF1 unit: main_a_retail part 162 of 278 */
/* SfTargetCameraReturnTrueA: retail 0x80030CB8, 8 bytes; AUTHORED name. */
int32_t SfTargetCameraReturnTrueA(void)
{
    return 1;
}

/* SfTargetCameraReturnTrueB: retail 0x80030CC0, 8 bytes; AUTHORED name. */
int32_t SfTargetCameraReturnTrueB(void)
{
    return 1;
}


/* SF1 unit: demo_map_matches part 134 of 270 */
/* 0x80030CC8: SniperCameraSetup (authored name; the prototype counterpart func_80031A0C (sniper.c) is unnamed in the prototype SIPHON.MAP). Sniper-camera setup: sets the projection angle, refreshes the frame info through CameraAccessFrameInfo and copies the optional 36-byte view matrix into the display frame. Like the original, the non-scalar projection path stores a 16-byte block into the 8-byte local, overrunning the saved-register slots. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t SniperCameraSetup(void *camera)
{
    typedef struct SfSnQuad { int32_t w[4]; } SfSnQuad;
    typedef struct SfSnMatrix { int32_t w[9]; } SfSnMatrix;
    typedef struct SfSnCam {
        SfSnMatrix **display;
        uint8_t unknown_004[3024];
        int32_t projMode; int32_t unknown_BD8; SfSnQuad proj;
        uint8_t unknown_BEC[296];
        SfSnMatrix *view;
    } SfSnCam;
    extern int32_t sfSnSetAngle(SfSnMatrix **display, int32_t angle) __asm__("EGSCameraSetProjectionAngle");
    extern void sfSnAccess(void *camera, int32_t a, int32_t b, int32_t c) __asm__("CameraAccessFrameInfo");
    SfSnCam *cam = camera;
    int32_t proj[2];

    if (cam->projMode == 0) {
        proj[0] = cam->proj.w[0];
    } else {
        *(SfSnQuad *)proj = cam->proj;
    }
    sfSnSetAngle(cam->display, proj[0]);
    sfSnAccess(cam, 0, 0, 9);
    proj[1] = (int32_t)cam->view;
    if (proj[1]) {
        **cam->display = *(SfSnMatrix *)proj[1];
    }
    return 1;
}
#endif


