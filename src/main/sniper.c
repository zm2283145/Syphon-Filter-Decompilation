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


/* SF1 unit: counterpart_matches part 92 of 127 */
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

/* SF1 unit: counterpart_matches part 119 of 127 */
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


/* SF1 unit: demo_map_matches part 110 of 270 */
/* 0x80030DA8: TargetUpdateLinkRange (authored name; counterpart unnamed in both MAPs). Updates a linked object's range level: takes the cached range when either side is the player's type-2 object, otherwise the fuzzy XZ distance from the object to the linked object's frame position (Y negated) through EGSGeometry_GetFuzzyXZDistancePoint2Point, and stores (reference - distance) >> 5. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void TargetUpdateLinkRange(uint8_t *objPtr)
{
    typedef struct { uint8_t pad[20]; int32_t vx, vy, vz; } SfRangeFrame;
    typedef struct { uint8_t pad[12]; SfRangeFrame *frame; } SfRangeAnim;
    typedef struct { uint8_t pad[44]; int16_t range; } SfRangeInfo;
    typedef struct { int16_t index; uint8_t pad[46]; int16_t *base; int16_t level; } SfRangeLink;
    typedef struct { uint8_t pad0[2]; int16_t id; uint8_t pad4[4]; SfRangeAnim *anim; void *move; uint8_t pad16[4]; SfRangeLink *link; uint8_t pad24[4]; SfRangeInfo *info; uint8_t pad32[2]; uint8_t type; } SfRangeObj;
    SfRangeObj *obj = (SfRangeObj *)objPtr;
    extern void EGSGeometry_GetFuzzyXZDistancePoint2Point(void *a, void *b, int32_t *distance);
    SfRangeLink *link = obj->link;
    SfRangeObj *other = (SfRangeObj *)SF_CAS_OBJECT_STATE(link->index);
    int32_t pos[3];
    int32_t dist;

    if (obj->type == 2 && other->id == gPlayerOffset) {
        dist = obj->info->range;
    } else if (other->type == 2 && obj->id == gPlayerOffset) {
        dist = other->info->range;
    } else {
        pos[0] = other->anim->frame->vx;
        pos[1] = other->anim->frame->vy;
        pos[2] = other->anim->frame->vz;
        pos[1] = -pos[1];
        EGSGeometry_GetFuzzyXZDistancePoint2Point(obj->move, pos, &dist);
    }
    link->level = (*link->base - dist) >> 5;
}
#endif


/* SF1 unit: claude_main_r3 part 28 of 35 */
/* 0x80030EEC: sub_80030EEC (retail inventory name). Copies the animation frame into an actor state (or clears it for non-player actors) depending on the player mode flags and the target mode. Match-main round 3, reconstructed from the US retail executable. */
void sub_80030EEC(uint8_t *obj)
{
    typedef struct SfAwAnim {
        uint8_t pad00[44];
        uint16_t frame;
    } SfAwAnim;
    typedef struct SfAwState {
        int16_t target;
        uint8_t pad02[46];
        SfAwAnim *anim;
        uint8_t pad34[20];
        uint16_t frame;
    } SfAwState;
    typedef struct SfAwMode {
        uint8_t pad00[8];
        uint8_t kind;
    } SfAwMode;
    typedef struct SfAwObj {
        uint8_t pad00[2];
        int16_t id;
        uint8_t pad04[12];
        void *mode;
        SfAwState *state;
    } SfAwObj;
    typedef struct SfAwInfo {
        int32_t type;
        uint8_t pad04[48];
        SfAwObj *runtime;
        uint8_t pad38[20];
    } SfAwInfo;
#ifdef SF_PS1_MATCHING
    extern SfAwInfo *sfAwInfos __asm__("gameObjectsInfo");
#define SF_AW_INFOS sfAwInfos
#else
#define SF_AW_INFOS ((SfAwInfo *)(void *)gameObjectsInfo)
#endif
    SfAwObj *o = (SfAwObj *)obj;
    SfAwState *st = o->state;
    SfAwObj *target = SF_AW_INFOS[st->target].runtime;

    if (o->id == gPlayerOffset) {
        if ((*(uint32_t *)o->mode & 0x100002) == 0x100002)
            st->frame = st->anim->frame;
    } else {
        st->frame = 0;
    }
    if (target->mode != 0 && ((SfAwMode *)target->mode)->kind == 2)
        st->frame = st->anim->frame;
#undef SF_AW_INFOS
}


/* SF1 unit: demo_map_matches part 220 of 270 */
/* Retail 0x80030FA4, 760 bytes. Targeting movement-penalty update. The
 * prototype-oriented counterpart is func_80031C70 in target.c; it has no
 * original name in SIPHON.MAP, so the authored retail address name is kept.
 * Retail compares the saved bone/target identity, ramps the NPC penalty up to
 * 128 steps, and preserves a decaying transition through the high-bit progress
 * state. That transition divides its unsigned weighted interval by 40.
 * The movement value truncates to signed 16 bits before the profile clamp.
 * Player overrides and the original NPC activity/rate choices are retained.
 * Record layouts, new retail timing fields and unknown flag names are authored
 * access views; complete allocation extents remain unknown, with no new Data
 * credit. Native host draft and shared headers remain unchanged.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80030FA4(void *actor)
{
    typedef struct SfMoveProfile { uint8_t opaque00[26]; int16_t maximum; uint8_t opaque1C[12]; uint16_t idle; } SfMoveProfile;
    typedef struct SfMoveTarget { int16_t id; uint8_t opaque02[2]; uint32_t flags; uint8_t opaque08[40]; SfMoveProfile *profile; uint8_t opaque34[14]; int16_t movement; uint8_t opaque44[22]; int16_t bone; uint8_t opaque5C[72]; uint32_t moveTick; int32_t progress; } SfMoveTarget;
    typedef struct SfMoveNpc { uint8_t opaque00[32]; uint32_t flags; uint8_t opaque24[46]; uint8_t active; } SfMoveNpc;
    typedef struct SfMoveActor { uint8_t opaque00[2]; int16_t id; uint8_t opaque04[16]; SfMoveTarget *target; uint8_t opaque18[4]; SfMoveNpc *npc; } SfMoveActor;
    extern int32_t gPlayerOffset;
    extern int32_t gExeTick;
    extern int16_t gSysInfo;
    extern uint8_t *sfMoveLev __asm__("gLevData");
    extern uint8_t SfByte_801168D0, SfByte_801168D1;
    SfMoveActor *rt = actor;
    SfMoveTarget *target = rt->target;
    int32_t moving = 0;
    uint32_t time;
    int32_t elapsed, rate;
    SfMoveActor *other;
    if (rt->id==gPlayerOffset) {
        other=*(SfMoveActor **)((uint8_t *)&gameObjectsInfo[target->id]+52);
        if (target->flags&2) moving=other->id==target->bone;
    } else if ((target->flags&2) && target->id==target->bone && (rt->npc->flags&256)) moving=1;
    if (moving) {
        if (rt->id!=gPlayerOffset) {
            if (target->progress<0) {
                time=target->progress&0x7fffffff;
                elapsed=gExeTick-target->moveTick;
                if (elapsed<40) target->moveTick=gExeTick-((time<<2)*(40-elapsed))/40u;
                else target->moveTick=gExeTick;
            }
            time=(uint32_t)(gExeTick-target->moveTick)>>2;
            if (time>128) time=128;
            target->progress=time;
            if ((rt->id==666 ? 666 : gameObjectsModelInfo[gameObjectsInfo[rt->id].definition_00].class_00)!=2 && !(rt->npc->flags&0x20000000)) {
                if (gSysInfo!=0 || target->id==gPlayerOffset) rate=*(int16_t *)(sfMoveLev+76);
                else rate=3;
            } else {
                rate=4;
                if (rt->npc->active!=3) rate=10;
            }
            if (SfByte_801168D0 && target->id==gPlayerOffset) rate+=6;
            target->movement=rate*time;
            if (target->movement>target->profile->maximum) target->movement=target->profile->maximum;
        } else {
            if (SfByte_801168D1) target->movement=200;
        }
    } else {
        target->movement=target->profile->idle;
        if (target->progress>=0) {
            target->progress|=0x80000000;
            target->moveTick=gExeTick;
        }
    }
}
#endif


/* SF1 unit: demo_map_matches part 198 of 270 */
/* 0x8003129C: TargetUpdateAimSway (authored name; retail-only routine with no counterpart in either MAP). Retail-only aim/sway timer update: for the player, re-arms the start tick when the aim mode bit changes and ramps the aim by rate times elapsed ticks (capped); for other objects, sets the sway from the runtime flags or decays it with the level sway rate. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void TargetUpdateAimSway(void *arg)
{
    typedef struct SfAmLimits { uint8_t pad00[20]; int16_t rate; int16_t max; uint8_t pad18[8]; int16_t low; int16_t high; } SfAmLimits;
    typedef struct SfAmMove {
        int16_t id;
        uint8_t pad02[46];
        SfAmLimits *limits;
        uint8_t pad34[12];
        int16_t aim;
        uint8_t pad42[2];
        int16_t sway;
        uint8_t pad46[134];
        int32_t start;
    } SfAmMove;
    typedef struct SfAmRt { uint8_t pad00[16]; uint32_t *flags; } SfAmRt;
    typedef struct SfAmInfo { uint8_t pad00[52]; SfAmRt *runtime; uint8_t pad38[20]; } SfAmInfo;
    typedef struct SfAmObj { uint8_t pad00[2]; int16_t id; uint8_t pad04[12]; uint32_t *flags; SfAmMove *move; } SfAmObj;
    typedef struct SfAmLev { uint8_t pad00[76]; int16_t sway; } SfAmLev;
    extern SfAmInfo *sfAmInfos __asm__("gameObjectsInfo");
    extern int32_t sfAmPlayer __asm__("gPlayerOffset");
    extern uint32_t sfAmTick __asm__("gExeTick");
    extern SfAmLev *sfAmLev __asm__("gLevData");
    extern uint32_t sfAmMode __asm__("SfWord_80116668");
    SfAmObj *obj = (SfAmObj *)arg;
    SfAmMove *move = obj->move;
    SfAmRt *rt = sfAmInfos[move->id].runtime;

    if (obj->id == sfAmPlayer) {
        uint32_t flags = *obj->flags;
        uint32_t mode = (flags & 0x100000) != 0;
        uint32_t elapsed;

        if (!(flags & 2) || mode != sfAmMode || (flags & 0x1001400)) {
            sfAmMode = mode;
            move->start = sfAmTick;
        }
        elapsed = (sfAmTick - move->start) >> 2;
        if (elapsed > 100) {
            elapsed = 100;
        }
        move->aim = move->limits->rate * elapsed;
        if (move->limits->max < move->aim) {
            move->aim = move->limits->max;
        }
    } else if (rt->flags != 0) {
        uint32_t flags = *rt->flags;

        if (flags & 0x400) {
            move->start = -sfAmTick;
            move->sway = move->limits->high;
        } else if (flags & 8) {
            move->start = sfAmTick;
            move->sway = move->limits->low;
        } else {
            int32_t start = move->start;
            int32_t limit = move->limits->low;
            int32_t elapsed;

            if (start < 0) {
                start = -start;
                limit = move->limits->high;
            }
            elapsed = (sfAmTick - start) >> 2;
            if (elapsed > 100) {
                elapsed = 100;
            }
            elapsed = -elapsed * sfAmLev->sway;
            if (limit < elapsed) {
                move->sway = limit - elapsed;
            }
        }
    } else {
        move->sway = 0;
    }
}
#endif


/* SF1 unit: claude_main_r12 part 7 of 7 */
/* 0x80031488: TargetCalcAimScore (prototype target.c func_80031F6C, a static with no MAP entry). Aim/facing score of a target pair: the angle between the shooter's heading and the bearing to the target (folded to 0..0x800; NPC shooters report it to NPCPickAimer); for the player the angle score (bonus inside 0x71, penalty past 0x400, -3000 past 0x4B0 with a kind-2 weapon); otherwise the facing score (-5000 for the radio-silenced player target, from the head-to-head bearing when the target's CAS flag 8 is set, else 0). Retail differs from the prototype in taking the target position from its frame and in testing the CAS pointer before its flags. The weapon lookup is the prototype ACT_WEAPON macro written out. Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/target.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void TargetCalcAimScore(SfAvGobj *rt)
{
    extern SfAvInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern int32_t sfPlayer_ __asm__("gPlayerOffset");
    extern int32_t sfCurWeapon_ __asm__("gCurrentWeapon");
    extern uint8_t sfRadio_ __asm__("gPlayerRadioFlag");
    extern SfAvWeapon sfWeapons_[] __asm__("gWeaponInfo");
    extern int32_t sfAtan2_(int32_t, int32_t) __asm__("ratan2");
    extern void sfPickAimer_(int16_t, int32_t) __asm__("NPCPickAimer");
    SfAvTarget *target = rt->target;
    SfAvGobj *other = sfInfo_[target->targetId].runtime;
    SfAvVec otherPos;
    SfAvVec myPos;
    SfAvVec diff;
    SfAvVec fwd;
    SfAvFrame *frame;
    int32_t heading;
    int32_t bearing;
    int32_t angle;
    int32_t score = 0;

    frame = rt->anim->frame;
    myPos = rt->move->pos;
    otherPos.vx = other->anim->frame->t[0];
    otherPos.vy = other->anim->frame->t[1];
    otherPos.vz = other->anim->frame->t[2];
    otherPos.vy = -otherPos.vy;
    fwd.vx = frame->m[0][2];
    fwd.vy = frame->m[1][2];
    fwd.vz = frame->m[2][2];
    fwd.vy = -fwd.vy;
    heading = sfAtan2_(fwd.vz, fwd.vx);
    diff.vz = otherPos.vz - myPos.vz;
    diff.vx = otherPos.vx - myPos.vx;
    diff.vy = otherPos.vy - myPos.vy;
    bearing = sfAtan2_(diff.vz, diff.vx);
    angle = heading - bearing;
    if (angle < 0) {
        angle += 0x1000;
    }
    if (angle > 0x800) {
        angle = 0x1000 - angle;
    }
    if (rt->npcState == 2) {
        sfPickAimer_(rt->id, angle);
    }
    if (rt->id == sfPlayer_) {
        if (angle < 0x71) {
            score = (0x71 - angle) >> 1;
        } else if (angle > 0x400) {
            score = (0x400 - angle) >> 5;
        }
        if (sfWeapons_[rt->id != sfPlayer_
                ? (sfInfo_[rt->id].w.weapon ? sfInfo_[rt->id].w.weapon
                    : (sfInfo_[rt->id].w.flags & 0x3000) == 0x1000 ? 19
                    : (sfInfo_[rt->id].w.flags & 0x3000) == 0x2000 ? 20
                    : 0)
                : sfCurWeapon_].kind == 2 && angle > 0x4B0) {
            score = -3000;
        }
        target->angleScore = score;
    } else if (sfRadio_ && other->id == sfPlayer_) {
        target->facing = -5000;
    } else if (other->cas != NULL && (other->cas->flags & 8)) {
        SfAvVec b;
        SfAvVec a;
        SfAvVec d;

        a = other->move->head;
        b = rt->move->head;
        d.vz = a.vz - b.vz;
        d.vx = a.vx - b.vx;
        d.vy = a.vy - b.vy;
        angle = bearing - sfAtan2_(d.vz, d.vx);
        if (angle < 0) {
            angle += 0x1000;
        }
        if (angle > 0x800) {
            angle = 0x1000 - angle;
        }
        if (angle > 0x400) {
            angle = 0x800 - angle;
        }
        score = -((angle * 120) >> 11);
        target->facing = score;
    } else {
        target->facing = 0;
    }
}
#endif

/* SF1 unit: claude_main_r18_forced part 7 of 14 */
#ifdef SF_PS1_MATCHING
/* 0x80031858: timed aim modifier (MrSapps/UnfilteredSyphon 8950f27,
 * target.c func_80032304). FORCED: the shaping_local current and tied
 * asm_barrier keep the profile reload available across the modifier store
 * but defer the maximum read until after that store. */
void TargetUpdateAimModifier(void *actor)
{
    typedef struct {
        uint8_t reserved_00[8];
        uint16_t increment;
        int16_t maximum;
        int16_t window;
    } AimTuning;
    typedef struct {
        int16_t target;
        uint8_t reserved_02[46];
        const AimTuning *tuning;
        uint8_t reserved_34[8];
        int16_t modifier;
        uint8_t reserved_3e[126];
        int16_t previousTarget;
        uint16_t reserved_be;
        uint32_t lastTick;
        uint32_t previousTick;
        uint8_t multiplier;
    } AimState;
    typedef struct {
        uint8_t reserved_00[20];
        AimState *aim;
    } AimActor;
    extern uint32_t gExeTick;
    AimState *aim = ((AimActor *)actor)->aim;
    const AimTuning *tuning = aim->tuning;
    const AimTuning *current;
    int32_t window = tuning->window;

    if (aim->previousTarget == aim->target &&
        gExeTick - aim->lastTick <= (uint32_t)window &&
        aim->lastTick - aim->previousTick <= (uint32_t)window) {
        aim->modifier = (int16_t)tuning->increment * (int8_t)aim->multiplier;
        __asm__("" : "=r"(current) : "0"(aim->tuning), "m"(aim->modifier));
        if (current->maximum < aim->modifier) {
            aim->modifier = current->maximum;
        }
        return;
    }
    aim->previousTarget = -1;
    aim->multiplier = 0;
    aim->previousTick = 0;
    aim->lastTick = 0;
    aim->modifier = 0;
}
#endif


/* SF1 unit: claude_main_r1 part 4 of 29 */
/* 0x80031918: TargetResetRecord (retail inventory name; no MAP name applied). Resets a targeting record (called twice by TargetCalcProb): index -1, cleared flags/counters, 0x80000000 sentinel and the current gExeTick. Reconstructed from the US retail executable. */
void TargetResetRecord(uint8_t *obj)
{
    extern int32_t gExeTick;
    int32_t tick;

    tick = gExeTick;
    *(int16_t *)(obj + 188) = -1;
    obj[200] = 0;
    *(int32_t *)(obj + 196) = 0;
    *(int32_t *)(obj + 192) = 0;
    *(int16_t *)(obj + 88) = 0;
    *(int32_t *)(obj + 164) = 0;
    *(uint32_t *)(obj + 168) = 0x80000000u;
    *(int32_t *)(obj + 204) = tick;
}


/* SF1 unit: counterpart_matches part 98 of 127 */
/* 0x8003194C: TargetCalcProb (prototype and demo MAP name). Recomputes the hit probability of a character target: dropping the target (TargetResetRecord) when the character is dead or tased, clearing the 15 modifier slots and running the target modifier callbacks up to the first empty one, applying a darkness penalty against small dim targets (-20 for the player without the flashlight, -40 otherwise), adding the weapon accuracy and all modifiers, clamping at 0 and giving the player a floor of 15 in target mode with a kind-1 weapon. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetCalcProb(int32_t id)
{
    typedef struct SfProbTarget {
        int16_t id; uint8_t pad_2[2]; uint32_t flags;
        void (*mods[10])(void *obj);
        uint8_t pad_30[4]; int16_t bonus[15]; uint8_t pad_4e[6]; int16_t prob;
    } SfProbTarget;
    typedef struct SfProbBounds { uint8_t pad_0[4]; int16_t x; int16_t y; int16_t z; } SfProbBounds;
    typedef struct SfProbModel { uint8_t pad_0[28]; SfProbBounds *bounds; } SfProbModel;
    typedef struct SfProbHealth { uint8_t pad_0[8]; int16_t health; } SfProbHealth;
    typedef struct SfProbGobj {
        uint8_t pad_0[2]; int16_t owner; uint8_t pad_4[4]; SfProbModel *model; uint8_t pad_c[8];
        SfProbTarget *target; SfProbHealth *health;
    } SfProbGobj;
    typedef struct SfProbWeapon { uint8_t pad_0[12]; uint32_t flags; uint8_t pad_10[4]; uint8_t accuracy; uint8_t pad_15[11]; } SfProbWeapon;
#ifdef SF_PS1_MATCHING
    extern uint8_t *sfProbObjects[] __asm__("gameObjectsInfo");
    extern int32_t sfProbCurrent[] __asm__("gCurrentWeapon");
#define SF_PROB_OBJECTS sfProbObjects[0]
#define SF_PROB_CURRENT sfProbCurrent[0]
#else
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gCurrentWeapon[];
#define SF_PROB_OBJECTS ((uint8_t *)gameObjectsInfo)
#define SF_PROB_CURRENT gCurrentWeapon[0]
#endif
#define SF_PROB_RECORD(i) (SF_PROB_OBJECTS + (i) * 76)
#define SF_PROB_INDEX(r) ((r)[36] != 0 ? (r)[36] \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x1000 ? 19 \
    : ((*(uint32_t *)((r) + 36) & 0x3000) == 0x2000 ? 20 : 0)))
#ifdef SF_PS1_MATCHING
    extern SfProbWeapon sfProbWeapon[] __asm__("gWeaponInfo");
    extern int16_t sfProbTaser __asm__("gTaserGobjID");
#else
    extern uint8_t gWeaponInfo[];
    extern int32_t gTaserGobjID;
#define sfProbWeapon ((SfProbWeapon *)(void *)gWeaponInfo)
#define sfProbTaser ((int16_t)gTaserGobjID)
#endif
    extern int32_t gPlayerOffset;
    extern int32_t gPlayerFlashlight;
    extern uint8_t SfByte_80116B7C;
    extern void TargetResetRecord(SfProbTarget *target);
    SfProbGobj *obj = *(SfProbGobj **)(SF_PROB_RECORD(id) + 52);
    SfProbTarget *target = obj->target;
    SfProbGobj *other;
    int32_t penalty = 0;
    int16_t i;

    if (obj->health->health <= 0 || sfProbTaser == id) {
        TargetResetRecord(target);
        target->id = -1;
        return;
    }
    if (target->id < 0) {
        TargetResetRecord(target);
        return;
    }
    other = *(SfProbGobj **)(SF_PROB_RECORD(target->id) + 52);
    for (i = 0; i < 15; i++) {
        target->bonus[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        if (target->mods[i] == NULL) {
            break;
        }
        target->mods[i](obj);
    }
    if ((uint8_t)(((uint8_t *)other)[34] - 1) < 2
        && other->model->bounds->x + other->model->bounds->y + other->model->bounds->z < 1024) {
        if (obj->owner == gPlayerOffset) {
            if (gPlayerFlashlight == 0) {
                penalty = -20;
            }
        } else {
            penalty = -40;
        }
    }
    target->prob = (sfProbWeapon[obj->owner != gPlayerOffset ? SF_PROB_INDEX(SF_PROB_RECORD(obj->owner)) : SF_PROB_CURRENT].accuracy & 0x3F) + penalty;
    for (i = 0; i < 15; i++) {
        target->prob += target->bonus[i];
    }
    if (target->prob < 0) {
        target->prob = 0;
    }
    if (id == gPlayerOffset && target->prob < 15 && (target->flags & 2) && SfByte_80116B7C
        && ((sfProbWeapon[obj->owner != gPlayerOffset ? SF_PROB_INDEX(SF_PROB_RECORD(obj->owner)) : SF_PROB_CURRENT].flags >> 3) & 7) == 1) {
        target->prob = 15;
    }
#undef SF_PROB_RECORD
#undef SF_PROB_INDEX
#undef SF_PROB_OBJECTS
#undef SF_PROB_CURRENT
#undef sfProbWeapon
#undef sfProbTaser
}


/* SF1 unit: counterpart_matches part 79 of 127 */
/* 0x80031D00: TargetSetThreatLevel (prototype and demo MAP name). Clears the threat when the target id is unset or the owner cannot threaten (an unflagged object of neither 0x1000 nor 0x2000 kind, or the unarmed player); otherwise scales the visibility percentage to 0..4096 (1 for alerted NPCs). The 0xC000 flag bits are preserved only in sniper mode. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TargetSetThreatLevel(int32_t id)
{
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
#ifdef SF_PS1_MATCHING
    extern uint32_t sfThreatSniper[] __asm__("gSniperMode");
#define SF_THREAT_SNIPER sfThreatSniper[0]
#else
    extern uint32_t gSniperMode;
#define SF_THREAT_SNIPER gSniperMode
#endif
    uint8_t *rt;
    uint8_t *target;
    int32_t threat;
    int32_t kind;
    int32_t owner;

    rt = *(uint8_t **)((uint8_t *)gameObjectsInfo + id * 76 + 52);
    target = *(uint8_t **)(rt + 20);
    threat = *(int32_t *)(target + 212) & 0xFFFF3FFF;
    if (*(int16_t *)target < 0 ||
        ((owner = *(int16_t *)(rt + 2)) != gPlayerOffset
             ? (*((uint8_t *)gameObjectsInfo + owner * 76 + 36) == 0 &&
                (kind = *(int32_t *)((uint8_t *)gameObjectsInfo + owner * 76 + 36) & 0x3000) != 0x1000 && kind != 0x2000)
             : gCurrentWeapon[0] == 0)) {
        threat = 0;
        *(int32_t *)(target + 184) = 0;
        *(uint32_t *)(target + 4) &= ~2;
        *(int32_t *)(target + 176) = *(int32_t *)(target + 172);
    } else if (rt[34] != 2 || (*(uint8_t **)(rt + 28))[72] == 2) {
        if (threat < 2744) {
            *(int32_t *)(target + 184) = 0;
        }
        threat = (*(int16_t *)(target + 88) << 12) / 100;
        if (threat <= 0) {
            threat = 1;
        }
    } else {
        threat = 1;
    }
    if (threat > 4096) {
        threat = 4096;
    }
    if (SF_THREAT_SNIPER != 0) {
        threat |= *(int32_t *)(target + 212) & 0xC000;
    }
    *(int32_t *)(target + 212) = threat;
#undef SF_THREAT_SNIPER
}


/* SF1 unit: claude_main_r3 part 25 of 35 */
/* 0x80031E7C: TargetCameraWatchTarget (retail inventory name). Points the game camera at the player target object (follow and watch) when SfByte_80116B7C is set and the player has a target, else resets it; restores joystick mode 6 when it was active. Match-main round 3, reconstructed from the US retail executable. */
void TargetCameraWatchTarget(void)
{
    typedef struct SfCwTarget {
        int16_t id;
    } SfCwTarget;
    typedef struct SfCwObj {
        uint8_t pad00[20];
        SfCwTarget *target;
    } SfCwObj;
    typedef struct SfCwInfo {
        int32_t type;
        uint8_t pad04[48];
        uint8_t *runtime;
        uint8_t pad38[20];
    } SfCwInfo;
#ifdef SF_PS1_MATCHING
    extern SfCwObj *sfCwPlayer __asm__("gObjPlayer");
    extern SfCwInfo *sfCwInfos __asm__("gameObjectsInfo");
#define SF_CW_PLAYER sfCwPlayer
#define SF_CW_INFOS sfCwInfos
#else
#define SF_CW_PLAYER ((SfCwObj *)(void *)gObjPlayer)
#define SF_CW_INFOS ((SfCwInfo *)(void *)gameObjectsInfo)
#endif
    extern uint8_t SfByte_80116B7C;
    int32_t mode = GameSysJoystickGetMode();
    int32_t id;

    if (SfByte_80116B7C != 0 && (id = SF_CW_PLAYER->target->id) >= 0)
        GameCameraSetModeFollowAndWatch(1, 0, (SfAddress)(uintptr_t)SF_CW_INFOS[id].runtime, 0);
    else
        GameCameraSetModeFollowAndWatch(0, 0, 0, 0);
    if (mode == 6)
        GameSysJoystickSetMode(6);
#undef SF_CW_PLAYER
#undef SF_CW_INFOS
}


/* SF1 unit: target_retention */
#include "sf/recovered.h"

#ifdef SF_PS1_MATCHING
/* US retail 0x80031F2C: validates a target and checks the player's view cone. */
uint8_t TargetCheckCandidateVisible(void *object, int32_t id, int32_t narrow)
{
    typedef struct TargetCameraMatrix {
        int16_t m[3][3];
    } TargetCameraMatrix;
    typedef struct TargetRuntimeFrame {
        int32_t present;
        uint8_t pad04[8];
        TargetCameraMatrix *matrix;
        uint8_t pad10[8];
        uint8_t *detail;
    } TargetRuntimeFrame;
    typedef struct TargetCas {
        uint32_t flags;
    } TargetCas;
    typedef struct TargetState {
        int16_t id;
        int16_t pad02;
        uint32_t flags;
    } TargetState;
    typedef struct TargetHealth {
        uint8_t pad00[8];
        int16_t value;
    } TargetHealth;
    typedef struct TargetRuntime {
        int16_t unknown;
        int16_t id;
        uint32_t pad04;
        TargetRuntimeFrame *frame;
        SfOffset4 *position;
        TargetCas *cas;
        TargetState *state;
        TargetHealth *health;
        uint8_t pad1c[7];
        uint8_t flags;
    } TargetRuntime;
    typedef struct TargetInfo {
        uint8_t pad00[52];
        TargetRuntime *runtime;
        uint8_t pad38[20];
    } TargetInfo;
    extern TargetInfo *objects __asm__("gameObjectsInfo");
    extern TargetCameraMatrix ***camera __asm__("gCamera");
    extern int32_t gPlayerOffset;
    extern uint8_t SfByte_80116B7C;
    extern int32_t checkTargetCone(int32_t, SfOffset4 *, SfOffset4 *,
                                   int32_t, int32_t, SfOffset4 *) __asm__("TargetViewConeCheck");
    TargetRuntime *target = objects[id].runtime;
    int32_t result = 0;
    uint8_t mode = narrow;
    SfOffset4 aimPoint, selfPoint;
    union {
        SfOffset4 point;
        SfVector3 orientation;
    } forward;
    SfOffset4 basis;
    SfTransformMatrix rotation;
    uint32_t heading;
#define self ((TargetRuntime *)object)

    if (target->state->flags & 1) {
        if (target->flags & 2) {
            return 0;
        }
        selfPoint = *self->position;
        aimPoint = *target->position;
        if (!target->frame->present) {
            return 0;
        }
    } else {
        return 0;
    }
    if (self->id == gPlayerOffset) {
        rotation.m[0][0] = (**camera)->m[0][0];
        rotation.m[0][1] = -(**camera)->m[0][1];
        rotation.m[0][2] = (**camera)->m[0][2];
        rotation.m[1][0] = -(**camera)->m[1][0];
        rotation.m[1][1] = (**camera)->m[1][1];
        rotation.m[1][2] = -(**camera)->m[1][2];
        rotation.m[2][0] = (**camera)->m[2][0];
        rotation.m[2][1] = -(**camera)->m[2][1];
        rotation.m[2][2] = (**camera)->m[2][2];
        basis.word[0] = rotation.m[0][0];
        basis.word[1] = rotation.m[1][0];
        basis.word[2] = rotation.m[2][0];
        forward.point.word[0] = -basis.word[2];
        forward.point.word[1] = 0;
        forward.point.word[2] = basis.word[0];
    } else if (self->cas->flags & 0x100000) {
        uint32_t z;

        forward.point.word[0] = self->frame->matrix->m[0][2];
        forward.point.word[1] = self->frame->matrix->m[1][2];
        z = self->frame->matrix->m[2][2];
        forward.point.word[1] = -forward.point.word[1];
        forward.point.word[2] = z;
    } else {
        EGSFrameGetOrientation(*(SfAddress *)(self->frame->detail + 56), 0,
                               &forward.orientation);
        forward.point.word[0] = -forward.point.word[0];
        forward.point.word[1] = -forward.point.word[1];
        forward.point.word[2] = -forward.point.word[2];
    }
    forward.point.word[1] = 0;
    EGSGeometry_VectorGetXZAngleFromZAxis(&forward.point, &heading);
    if (self->id == gPlayerOffset) {
        int32_t fov;

        if (target->health->value <= 0) {
            if (!SfByte_80116B7C) {
                result = 0;
                target->state->flags &= ~1;
                goto done;
            }
        } else if (!SfByte_80116B7C && !(target->state->flags & 0x10)) {
            result = 0;
            goto done;
        }
        fov = SfByte_80116B7C ? 2048 : 625;
        if (mode == 0) {
            fov = 4096;
        }
        result = checkTargetCone(gPlayerOffset, &selfPoint, &forward.point,
                                 32000, fov, &aimPoint);
        if (SfByte_80116B7C && (uint8_t)result == 0) {
            result = 3;
        }
    }
done:
#undef self
    return result;
}
#endif

/* SF1 unit: claude_main_r15 part 1 of 2 */
/* Claude match-main round 15 (2026-12-13): clean MAIN matches. Reconstructed from US retail SCUS_942.40, each started
   from its MrSapps/UnfilteredSyphon prototype counterpart (see each comment). */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80032340: TargetPickForGobj (counterpart of the prototype target.c func_80032E24, static, no MAP name; inventory name kept). Picks a target for a game object: NPC-controlled objects (state 2) take the player, or NPCPickNPCTarget (NPCPickNPCTarget) when their NPC flags hold 1 or (retail) 0x100000 while gSysInfo is 13 (the retail test reads the NPC record without the NULL check, as compiled); otherwise the taser target, else the nearest targetable NPC from the NPC list (fully visible within gActivationDistance first, else partly visible in target mode within 32000 (retail)). Retail additions: the player also skips objects rejected by the SfWord_801169BC filter callback, and in target mode the current target is skipped. Borderline (ordinary C): the GOBJ_TYPE macro written out, the prototype's (int16_t) distance compares on the u16 best/alternate distances, FIRST_NPC/NEXT_NPC as block-local macros. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/target.c, used with the author's permission) as orientation. PS1-only: the host keeps its stand-in. */
#ifdef SF_PS1_MATCHING
int32_t TargetPickForGobj(void *rtArg)
{
    typedef struct SfTpTarget { int16_t targetId; int16_t pad02; uint32_t flags; } SfTpTarget;
    typedef struct SfTpHealth { uint8_t pad00[8]; int16_t health; } SfTpHealth;
    typedef struct SfTpNpc { uint8_t pad00[32]; uint32_t flags; uint8_t pad24[8]; int16_t dist; } SfTpNpc;
    typedef struct SfTpRt { uint8_t pad00[2]; int16_t id; uint8_t pad04[16]; SfTpTarget *target; SfTpHealth *healthInfo; SfTpNpc *npc; uint8_t pad20[2]; uint8_t npcState; } SfTpRt;
    typedef struct SfTpInfo { int32_t modelIndex; uint8_t pad04[48]; SfTpRt *runtime; uint8_t pad38[20]; } SfTpInfo;
    typedef struct SfTpModelInfo { int16_t type; uint8_t pad02[18]; } SfTpModelInfo;
    extern SfTpInfo *sfInfo_ __asm__("gameObjectsInfo");
    extern SfTpModelInfo *sfModelInfo_ __asm__("gameObjectsModelInfo");
    extern int32_t sfPlayerOffset_ __asm__("gPlayerOffset");
    extern uint16_t sfActivationDistance_ __asm__("gActivationDistance");
    extern int16_t sfTaserGobjID_ __asm__("gTaserGobjID");
    extern int16_t sfGetNPCIndex_ __asm__("getNPCIndex");
    extern int32_t sfNpcList_[] __asm__("npcList");
    extern int16_t sfSysInfo_ __asm__("gSysInfo");
    extern uint8_t sfTargetModeFlag_ __asm__("SfByte_80116B7C");
    extern uint8_t (*sfTargetFilter_)(int32_t id) __asm__("SfWord_801169BC");
    extern int32_t sfPickNPCTarget_(int32_t id) __asm__("NPCPickNPCTarget");
    extern uint8_t sfVisible_(SfTpRt *rt, int32_t id, int32_t wide) __asm__("TargetCheckCandidateVisible");
#define rt ((SfTpRt *)rtArg)
#define FIRST_NPC(id)                       \
    {                                       \
        int32_t i_;                         \
        sfGetNPCIndex_ = 0;                 \
        for (i_ = 0; i_ < 6; i_++) {        \
            (id) = sfNpcList_[i_];          \
            if ((id) >= 0) {                \
                sfGetNPCIndex_ = i_ + 1;    \
                break;                      \
            }                               \
        }                                   \
    }
#define NEXT_NPC(id)                                \
    {                                               \
        int32_t i_;                                 \
        (id) = -1;                                  \
        for (i_ = sfGetNPCIndex_; i_ < 6; i_++) {   \
            (id) = sfNpcList_[i_];                  \
            if ((id) >= 0) {                        \
                sfGetNPCIndex_ = i_ + 1;            \
                break;                              \
            }                                       \
        }                                           \
    }
    SfTpRt *other;
    int32_t best;
    int32_t alt;
    uint16_t bestDist;
    uint16_t altDist;
    int32_t id;
    int32_t type;
    uint8_t ok;
    int32_t vis;

    best = -1;
    alt = -1;
    bestDist = sfActivationDistance_;
    altDist = 32000;
    if (rt->npcState == 2) {
        best = sfPlayerOffset_;
        if ((rt->npc != 0 && (rt->npc->flags & 1)) || ((rt->npc->flags & 0x100000) && sfSysInfo_ == 13)) {
            best = sfPickNPCTarget_(rt->id);
        }
    } else {
        if (sfTaserGobjID_ >= 0) {
            return sfTaserGobjID_;
        }
        FIRST_NPC(id);
        while (id >= 0) {
            other = sfInfo_[id].runtime;
            if (other != 0 && other->healthInfo != 0) {
                type = id != 666 ? sfModelInfo_[sfInfo_[id].modelIndex].type : 666;
                if (rt->id == sfPlayerOffset_) {
                    ok = type != 53 && type != 76 && type != 92 && (sfTargetFilter_ == 0 || sfTargetFilter_(other->id));
                } else {
                    ok = 1;
                }
                if (other->healthInfo->health <= 0 || !ok) {
                    other->target->flags &= ~1;
                }
                if ((other->target->flags & 8) && other->id != rt->id && (!sfTargetModeFlag_ || other->id != rt->target->targetId)) {
                    vis = sfVisible_(rt, other->id, 1);
                    if (vis == 1 && sfTargetModeFlag_ && !(other->target->flags & 0x10)) {
                        vis = 2;
                    }
                    if (vis == 1) {
                        if (other->npc->dist < (int16_t)bestDist) {
                            best = other->id;
                            bestDist = other->npc->dist;
                        }
                    } else if (sfTargetModeFlag_ && vis != 0) {
                        if (other->npc->dist < (int16_t)altDist) {
                            alt = other->id;
                            altDist = other->npc->dist;
                        }
                    }
                }
            }
            NEXT_NPC(id);
        }
    }
    if (alt != -1 && best == -1) {
        best = alt;
    }
    return best;
#undef FIRST_NPC
#undef NEXT_NPC
#undef rt
}
#endif


/* SF1 unit: demo_map_matches part 255 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail target-state reset at 0x80032730. */
void TargetResetLevelState(void)
{
    typedef struct { int16_t id; uint16_t pad; uint32_t tick; } ResetTargetSlot;
    typedef struct { uint8_t gap[76]; uint16_t targetSetting; } ResetTargetLevel;
    extern ResetTargetSlot resetTargetSlots[8] __asm__("SfTargetCasSlots");
    extern const ResetTargetLevel *resetTargetLevel __asm__("gLevData");
    extern uint16_t SfHalf_80115EAA;
    extern uint8_t SfTargetAcquireNonePending;
    extern uint32_t SfWord_801169BC;
    extern uint8_t SfTargetProfiles[];
    int32_t i;
    uint16_t setting;

    SfHalf_80115EAA = (uint16_t)-1;
    SfTargetAcquireNonePending = 0;
    for (i = 7; i >= 0; --i)
        resetTargetSlots[i].id = -1;
    setting = resetTargetLevel->targetSetting;
    SfWord_801169BC = 0;
    *(uint16_t *)&SfTargetProfiles[2 * 54 + 24] = setting;
}
#endif


/* SF1 unit: demo_map_matches part 138 of 270 */
/* 0x80032784: TargetInitGobj (placeholder name kept because src/xport host callers reference TargetInitGobj; the prototype counterpart is TargetInitGobj (target.c) in the prototype SIPHON.MAP). Initialises a game object's target record (allocating 216 bytes when none is supplied): clears the 15-entry history, selects the 54-byte profile for the target kind, installs the kind's five action handlers and resets the target ids, timers and flags. Retail stores 0x80000000 at +168 and also resets the id at +92, unlike the prototype. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TargetInitGobj(void *object, void *info, int32_t kind, uint8_t reaction)
{
    typedef void (*SfTgAction)(void);
    typedef struct SfTgInfo {
        int16_t targetId;
        int16_t unknown_02;
        uint32_t flags;
        SfTgAction actions[5];
        SfTgAction extra;
        uint8_t unknown_20[16];
        uint8_t *profile;
        int16_t history[15];
        int16_t unknown_52;
        int16_t unknown_54;
        int16_t unknown_56;
        uint8_t unknown_58[2];
        int16_t unknown_5A;
        int16_t unknown_5C;
        int16_t unknown_5E;
        int16_t unknown_60;
        uint8_t unknown_62[66];
        int32_t unknown_A4;
        int32_t unknown_A8;
        int32_t reactionA;
        int32_t reactionB;
        uint8_t unknown_B4[8];
        int16_t unknown_BC;
        uint8_t unknown_BE[2];
        int32_t unknown_C0;
        uint8_t unknown_C4[8];
        int32_t startTick;
        int32_t lastTick;
        int32_t threat;
    } SfTgInfo;
    typedef struct SfTgObj { uint8_t unknown_00[20]; SfTgInfo *target; } SfTgObj;
    extern char SfTargetSourceFile[];
    extern uint8_t SfTargetProfiles[];
    extern int32_t sfTgTick __asm__("gExeTick");
    extern void *sfTgAlloc(int32_t size) __asm__("EGSMemMalloc");
    extern void sfTgAssert(int32_t enabled, int32_t code, char *file, int32_t line) __asm__("EGSDebugAssert");
    extern void sfTgA(void) __asm__("TargetUpdateLinkRange");
    extern void sfTgB(void) __asm__("sub_80030EEC");
    extern void sfTgC(void) __asm__("sub_80030FA4");
    extern void sfTgD(void) __asm__("TargetUpdateAimSway");
    extern void sfTgE(void) __asm__("TargetCalcAimScore");
    extern void sfTgF(void) __asm__("TargetUpdateAimModifier");
    SfTgInfo *target = info;
    int32_t i;

    if (target == 0) {
        target = sfTgAlloc(sizeof(SfTgInfo));
        if (target == 0) {
            sfTgAssert(1, 0, SfTargetSourceFile, 1345);
        }
    }
    ((SfTgObj *)object)->target = target;
    for (i = 0; i < 15; i++) {
        target->history[i] = 0;
    }
    target->profile = &SfTargetProfiles[kind * 54];
    if (kind == 1) {
        target->actions[0] = sfTgA;
        target->actions[1] = sfTgB;
        target->actions[2] = sfTgC;
        target->actions[3] = sfTgD;
        target->actions[4] = sfTgE;
        target->extra = 0;
    } else if (kind == 2) {
        target->actions[0] = sfTgA;
        target->actions[1] = sfTgB;
        target->actions[2] = sfTgC;
        target->actions[3] = sfTgD;
        target->actions[4] = sfTgE;
        target->extra = 0;
    } else if (kind == 3) {
        target->actions[0] = sfTgA;
        target->actions[1] = sfTgC;
        target->actions[2] = sfTgD;
        target->actions[3] = sfTgE;
        target->actions[4] = sfTgF;
        target->extra = 0;
    } else if (kind == 0) {
        target->actions[0] = 0;
    }
    target->reactionA = reaction;
    target->reactionB = reaction;
    target->unknown_A8 = 0x80000000;
    target->unknown_52 = 0;
    target->unknown_54 = 0;
    target->unknown_56 = 0;
    target->unknown_A4 = 0;
    target->unknown_60 = 0;
    target->unknown_02 = 0;
    target->threat = 0;
    target->unknown_C0 = 0;
    target->flags &= ~8;
    target->flags &= ~2;
    target->targetId = -1;
    target->unknown_BC = -1;
    target->unknown_5A = -1;
    target->unknown_5E = -1;
    target->unknown_5C = -1;
    target->startTick = sfTgTick;
    target->lastTick = sfTgTick;
    target->flags |= 1;
}
#endif


/* SF1 unit: game_shape_ports part 7 of 14 */
/* 0x800329A4: same instruction shape as Syphon Filter 2 (SCUS-94451) TargetAcquireNext at 0x8004CEE4. Retail name unknown. */
int TargetPickOrKeepCurrent(char *target)
{
    extern int TargetPickForGobj(char *);
    int found = TargetPickForGobj(target);
    if (found == -1)
        return **(short **)(target + 0x14);
    return found;
}


/* SF1 unit: main_a_retail part 170 of 278 */
/* SfTargetAcquireNoneInterrupt: retail 0x800329E8, 52 bytes; AUTHORED name. */
void SfTargetAcquireNoneInterrupt(void)
{
    extern uint8_t SfTargetAcquireNonePending;
    extern void TargetAcquire(void *gobj, int32_t mode);
#ifdef SF_PS1_MATCHING
    extern void *sfObjPlayerWord[] __asm__("gObjPlayer");
#define SF_OBJ_PLAYER sfObjPlayerWord[0]
#else
#define SF_OBJ_PLAYER ((void *)gObjPlayer)
#endif
    if (SfTargetAcquireNonePending)
        TargetAcquire(SF_OBJ_PLAYER, 2);
    SfTargetAcquireNonePending = 0;
#undef SF_OBJ_PLAYER
}


