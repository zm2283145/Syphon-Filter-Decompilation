/* SF1 unit: overlay_init */
/* Authored INIT overlay grouping; original translation unit/names unknown.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. */
#include "sf/overlay_init.h"

#ifdef SF_PS1_MATCHING
void InitClearObjectives(void)
{
    gBriefings = 0;
    gObjectives = 0;
}

void InitResetObject(SfInitObjectView *object)
{
    object->state_22 = 0;
    sub_8014C94C(object->model_02, 0);
    object->flags_00 &= ~0x40;
}

void InitClearRecords(SfInitRecord32 *records, sint32 count)
{
    sint32 i;
    for (i = 0; i < count; i++) {
        records[i].flag_00 = 0;
        records[i].word_0c = 0;
        records[i].word_10 = 0;
        records[i].word_04 = 0;
        records[i].word_08 = 0;
        records[i].word_18 = 0;
        records[i].word_1c = 0;
    }
}

void InitSetReadyFlag(void)
{
    InitReadyFlag = 1;
}
#else
typedef int sf_overlay_init_ps1_only;
#endif

/* SF1 unit: overlay_init_counterparts */
/* INIT.OVL routines reconstructed from the US retail overlay (load 0x8014C0A8), paired by opcode
 * shape with their Nov 11 1998 prototype counterparts in MrSapps/UnfilteredSyphon (upstream 8950f27;
 * used with the author's permission via Discord, per the user; see docs/UPSTREAM.md) as orientation.
 * Retail decides: bodies follow the retail disassembly where it differs from the prototype.
 * Bodies bind PS1 addresses directly, so they build only for PS1 matching. Original translation
 * unit, types and most names are unknown: prototype MAP names are used where the prototype has one,
 * other names are authored. */
#include "sf/overlay_init.h"

#ifdef SF_PS1_MATCHING
/* INIT 0x8015389C; path velocity and address are separate LevelGetPathInfo outputs. */
int32_t InitAttachObjectPath(void *object, uint8_t requireMultipleNodes)
{
    struct PathHeader {
        int32_t count;
        int16_t (*nodes)[4];
    };
    struct ObjectView {
        uint8_t flags[2];
        int16_t index;
        uint8_t reserved[8];
        uint8_t *moveInfo;
    } *state = object;
    struct MoveView {
        uint8_t reserved[356];
        int32_t currentNode;
        int32_t nodeProgress;
        uint8_t reserved364[20];
        int32_t pathVelocity;
    } *move;
    extern int32_t LevelGetPathInfo(int32_t index, int32_t *first, int32_t *second);
    extern int32_t GameSysInitMoveInfo(uint8_t **info);
    extern char sf_init_text_8014C284[];
    struct { int32_t velocity, pathAddress; } info;
    struct PathHeader *path;
    int32_t velocity;

    info.pathAddress = 0;
    if (state->moveInfo)
        return 1;
    if ((uint8_t)LevelGetPathInfo(state->index, &info.velocity, &info.pathAddress) != 1)
        EGSDebugAssert(1, 0, sf_init_text_8014C284, SF_INIT_LINE_PATH_A);
    if (info.pathAddress == 0)
        return 1;
    if (!info.velocity)
        return 1;
    if (requireMultipleNodes && ((struct PathHeader *)(uintptr_t)info.pathAddress)->count < 2)
        return 1;

    path = (struct PathHeader *)(uintptr_t)info.pathAddress;
    path->nodes = (int16_t (*)[4])(path + 1);
    if (!(uint8_t)GameSysInitMoveInfo(&state->moveInfo))
        EGSDebugAssert(1, 0, sf_init_text_8014C284, SF_INIT_LINE_PATH_B);
    move = (struct MoveView *)state->moveInfo;
    velocity = info.velocity;
    move->currentNode = 0;
    move->nodeProgress = 0;
    move->pathVelocity = velocity;
    return 1;
}

/* INIT 0x8014D4F4; update the three line endpoints in interface mode 6. */
void InitUpdateModeSixLines(int16_t offset)
{
    struct Polygon { uint32_t first; uint8_t pad[16]; uint32_t packed; };
    extern int32_t sf_init_mode_80116984;
    extern SfDisplayView *sf_init_scene_80116964;
    extern struct Polygon sf_init_poly_80155098[3];
    struct Polygon *poly;
    uint32_t packedOffset;
    int32_t i;

    if (sf_init_mode_80116984 == 6) {
        i = 0;
        packedOffset = (uint16_t)(offset - 50);
        poly = sf_init_poly_80155098;
        do {
            if (!poly->first)
                EGSDisplayAddPoly(sf_init_scene_80116964, &poly->first);
            sf_init_poly_80155098[i].packed =
                packedOffset | ((uint32_t)(uint16_t)(i + 79) << 16);
            ++poly;
            ++i;
        } while (i < 3);
    }
}

/* INIT 0x8014E0CC; reset order adapted from MrSapps/UnfilteredSyphon 76bbd940, LevelSpecificInit. */
void InitResetLevelDispatch(int32_t phase)
{
    extern int32_t sub_8001747C(int32_t value);
    extern void ObjectResetCallbacksAndSounds(void);
    extern int16_t sf_init_sys_info_80130C88[], sf_init_word_80116A20;
    extern uint8_t sf_init_byte_80116A91, sf_init_byte_80115CC8, sf_init_byte_80115CC9;
    extern uint8_t sf_init_byte_80115CCA, sf_init_byte_80116A3C, sf_init_byte_8011692C;
    extern void (*sf_init_word_80116B0C)(int16_t id, int32_t bones);
    extern void (*sf_init_word_80116B34)(void);
    extern uint32_t sf_init_word_8011698C;
    extern uint32_t sf_init_word_801168C0, sf_init_word_80116A40, sf_init_word_80116B08;
    extern uint32_t gExeTick;
    extern void (*sf_init_level_dispatch_8014C128[21])(int32_t);

    LevelSetEOLCallback(0);
    LevelSetObjectiveInstructionsCallback(0);
    sub_8001747C(0);
    ObjectResetCallbacksAndSounds();
    WeaponSetWeaponFiredCallback(0);
    WeaponSetTaserHitNpcCallback(0);
    sf_init_byte_80116A91 = 0;
    sf_init_word_80116B0C = 0;
    sf_init_word_80116B34 = 0;
    sf_init_word_8011698C = 0;
    sf_init_byte_80115CC8 = 0;
    sf_init_byte_80115CC9 = 0;
    sf_init_byte_80115CCA = 0;
    sf_init_word_80116A20 = 2;
    sf_init_byte_80116A3C = 1;
    sf_init_byte_8011692C = 0;
    sf_init_word_801168C0 = gExeTick;
    sf_init_word_80116A40 = gExeTick;
    sf_init_word_80116B08 = gExeTick;
    sf_init_level_dispatch_8014C128[sf_init_sys_info_80130C88[0]](phase);
}

/* INIT 0x80150E9C; message 2 for object classes 46 and 89, distinct from SWITCHObjInit. */
void InitConfigureSwitchObject(void *object, int32_t type)
{
    struct SwitchAnimation {
        uint8_t reserved[8];
        uint8_t flags, priority;
    };
    struct SwitchHealth {
        uint8_t reserved[6];
        int16_t maximum, current;
    };
    struct SwitchObject {
        uint8_t flags, stateFlags;
        int16_t id;
        uint8_t reserved04[4];
        struct SwitchAnimation *animation;
        uint8_t reserved0c[12];
        struct SwitchHealth *health;
        uint8_t reserved1c[4];
        uint8_t targetFlags, displayFlags, state;
    };
    extern void LevelCreateGOBJ(int16_t id, int32_t hmd);
    extern void TargetInitGobj(void *object, void *target, int32_t a, int32_t b);
    extern void UseObjectTeleportCameraSetup(void *object);
    extern void UseBeaconUpdate(uint8_t *object);
    extern void sf_init_switch_timer(void (*callback)(uint8_t *), int32_t ticks, void *data);
    extern uint8_t sf_init_target_8012C8B0;

    ((struct SwitchObject *)object)->state = 0;
    LevelCreateGOBJ(((struct SwitchObject *)object)->id, 0);
    ((struct SwitchObject *)object)->flags &= 0x9F;
    ((struct SwitchObject *)object)->stateFlags &= 0x7F;
    if (type == 46) {
        TargetInitGobj(object, &sf_init_target_8012C8B0, 0, 0);
        ((struct SwitchObject *)object)->animation->priority = 64;
        ((struct SwitchObject *)object)->targetFlags |= 0x80;
    } else {
        struct SwitchHealth *health;

        ((struct SwitchObject *)object)->animation->flags |= 8;
        health = ((struct SwitchObject *)object)->health;
        health->maximum = 32767;
        health->current = 32767;
    }

    sf_init_switch_timer(UseBeaconUpdate, 1, object);
    UseObjectTeleportCameraSetup(object);
}

/* INIT 0x8014C94C; prototype SIPHON.MAP name LevelCreateGOBJ (prototype 0x801463A4). */
void LevelCreateGOBJ(sint16 id, sint32 hmd)
{
    extern sint32 sf_init_strlen(const char *text);
    extern char *sf_init_strcat(char *text, const char *tail);
    extern sint32 EGSAnimHMDCreate(uint32 model, uint32 han, sint32 a, sint32 b, uint8 **out, sint32 c);
    extern void FixupEMDGameObject(uint32 model, uint8 *anim);
    extern char sf_init_text_8014C234[];
    SfMatrix32 mat;
    sint32 pos[4];
    uint32 han;
    uint8 *anim;
    uint8 *rt;
    uint8 *info;
    uint8 *mi;
    uint32 model;
    uint32 xmodel;
    sint32 idx;
    void *frame;
    char c;

    idx = gameObjectsInfo[id].definition_00;
    mi = (uint8 *)(idx * 20 + (uint32)gameObjectsModelInfo);
    rt = *(uint8 **)((uint8 *)&gameObjectsInfo[id] + 0x34);
    if ((*(char **)(mi + 4))[0] == 0) {
        *(uint8 **)(rt + 8) = 0;
        return;
    }
    model = *(uint32 *)(mi + 8);
    xmodel = *(uint32 *)(mi + 0x10);
    if (model != 0) {
        c = (*(char **)(mi + 4))[sf_init_strlen(*(char **)(mi + 4)) - 3];
        if (c == 'H') {
            if (hmd == 0) {
                uint8 *m = (uint8 *)(idx * 20 + (uint32)gameObjectsModelInfo);

                (*(char **)(m + 4))[sf_init_strlen(*(char **)(m + 4)) - 4] = 0;
                sf_init_strcat(*(char **)((uint8 *)&gameObjectsModelInfo[idx] + 4), sf_init_text_8014C234);
                EGSHogGetBlockByName(gPermHogFile, *(char **)((uint8 *)&gameObjectsModelInfo[idx] + 4), &han);
                EGSAnimHMDCreate(model, han, 0, 0, &anim, 0);
                anim[8] |= 0x20;
            } else {
                EGSAnimHMDCreate(model, hmd, 0, 1, &anim, 5);
            }
        } else if (c == 'E') {
            EGSAnimSimpleCreate(model, (SfAddress)&gameObjectsInfo[id].matrix_04, 0x01100000, &anim);
            FixupEMDGameObject(model, anim);
            if (xmodel != 0) {
                FixupEMDGameObject(xmodel, anim);
            }
        } else {
            info = (uint8 *)&gameObjectsInfo[id];
            *(sint32 *)(info + 0x24) = 0;
            EGSAnimSimpleCreate(model, (SfAddress)(info + 4), 0x04000000, &anim);
        }
        if (anim != 0) {
            frame = *(void **)(anim + 0xC);
            *(sint16 *)(anim + 0x14) = id + 0x2000;
            LevelGetGameObjectStartPosition(id, pos);
            EGSFrameSetPosition(frame, 0, (const SfVector3 *)pos);
            LevelGetGameObjectMatrix(id, &mat);
            EGSFrameSetRotationMatrix(frame, 0, &mat);
            EGSFrameUpdateHierarchy(frame);
        }
    } else {
        anim = 0;
    }
    *(uint8 **)(rt + 8) = anim;
    if (anim != 0 && xmodel != 0) {
        (*(uint32 **)(anim + 0x10))[9] = xmodel;
        (*(uint8 **)(rt + 8))[0xA] |= 8;
    }
    *(uint8 **)(rt + 0x18) = (uint8 *)&gameObjectsInfo[*(sint16 *)(rt + 2)] + 0x38;
}

/* INIT 0x8014C500; authored name; prototype counterpart func_80145F98 (no MAP name). Retail relocates the world file offsets. */
void InitRelocateWorld(uint8 preloaded)
{
    struct SfMoWorldBin { uint32 opaque00; sint32 numSectors_04; sint32 objCount_08; sint32 uniqueObjCount_0c; sint32 modelInfo_10; sint32 objInfo_14;
        sint32 objActivation_18; sint32 playerOffset_1c; sint32 generatorCount_20; sint32 generators_24; sint32 generatorActivation_28; };
    struct SfMoLoadHeader { uint8 opaque00[12]; sint32 worldOffset_0c; uint8 opaque10[32]; sint32 base_30; };
    struct SfMoModelRelocs { uint32 opaque00; sint32 name_04; uint32 opaque08; sint32 word_0c; uint32 opaque10; };
    struct SfMoGenerator { uint32 opaque00; uint8 count_04; uint8 opaque05[3]; sint32 *list_08; sint32 word_0c; };
    struct SfMoActivation { sint32 count_00; sint32 *ids_04; };
    extern struct SfMoLoadHeader *sf_init_levelLoadHeader;
    extern struct SfMoWorldBin *sf_init_gWorldBin;
    extern sint16 sf_init_level_80130C88;
    extern char *sf_init_gLevelNames[];
    extern char sf_init_text_8014C20C[];
    extern sint32 sf_init_gNumSectors;
    extern sint32 sf_init_gLevelUniqueGameObjCount;
    extern struct SfMoActivation *sf_init_objActivationList;
    extern struct SfMoGenerator *sf_init_generatorInfo;
    extern struct SfMoActivation *sf_init_generatorActivationList;
    extern sint32 sf_init_gNPCGeneratorCount;
    extern sint32 sf_init_sprintf(char *out, const char *format, ...);
    extern void sf_init_SysLoadData(char *path, void *out, sint32 mode);
    char path[32];
    sint32 base;
    sint32 i;
    sint32 j;
    sint32 k;
    struct SfMoModelRelocs *mi;
    struct SfMoObjectInfo { uint8 opaque00[44]; sint32 path_2c; uint8 opaque30[28]; } *info;
    struct SfMoGenerator *gen;
    struct SfMoActivation *obj;
    struct SfMoActivation *genAct;
    char *name;

    if (preloaded) {
        sf_init_gWorldBin = (struct SfMoWorldBin *)(sf_init_levelLoadHeader->base_30 + sf_init_levelLoadHeader->worldOffset_0c);
        base = (sint32)sf_init_gWorldBin;
    } else {
        name = sf_init_gLevelNames[sf_init_level_80130C88];
        sf_init_sprintf(path, sf_init_text_8014C20C, name, name);
        sf_init_SysLoadData(path, &sf_init_gWorldBin, 0);
        base = (sint32)sf_init_gWorldBin;
    }
    sf_init_gNumSectors = sf_init_gWorldBin->numSectors_04;
    gLevelGameObjCount = sf_init_gWorldBin->objCount_08;
    sf_init_gLevelUniqueGameObjCount = sf_init_gWorldBin->uniqueObjCount_0c;
    gPlayerOffset = sf_init_gWorldBin->playerOffset_1c;
    gameObjectsModelInfo = (SfLevelModelRecord20 *)(base + sf_init_gWorldBin->modelInfo_10);
    for (i = 0; i < sf_init_gLevelUniqueGameObjCount; i++) {
        mi = &((struct SfMoModelRelocs *)gameObjectsModelInfo)[i];
        mi->name_04 = base + mi->name_04;
        mi->word_0c = base + mi->word_0c;
    }
    gameObjectsInfo = (SfLevelObjectRecord76 *)(base + sf_init_gWorldBin->objInfo_14);
    for (i = 0; i < gLevelGameObjCount; i++) {
        info = (struct SfMoObjectInfo *)&gameObjectsInfo[i];
        if (info->path_2c != 0) {
            info->path_2c = base + info->path_2c;
        }
    }
    sf_init_objActivationList = (struct SfMoActivation *)(base + sf_init_gWorldBin->objActivation_18);
    sf_init_generatorInfo = 0;
    sf_init_generatorActivationList = (struct SfMoActivation *)(base + sf_init_gWorldBin->generatorActivation_28);
    sf_init_gNPCGeneratorCount = sf_init_gWorldBin->generatorCount_20;
    if (sf_init_gNPCGeneratorCount > 0) {
        sf_init_generatorInfo = (struct SfMoGenerator *)(base + sf_init_gWorldBin->generators_24);
    }
    for (i = 0; i < sf_init_gNPCGeneratorCount; i++) {
        gen = &sf_init_generatorInfo[i];
        NPCInitTerrainGenerator(i);
        gen->list_08 = (sint32 *)(base + (sint32)gen->list_08);
        gen->word_0c = base + gen->word_0c;
        for (j = 0; j < gen->count_04; j++) {
            gen->list_08[j] = base + gen->list_08[j];
        }
    }
    for (i = 0; i < sf_init_gNumSectors; i++) {
        obj = &sf_init_objActivationList[i];
        genAct = &sf_init_generatorActivationList[i];
        obj->ids_04 = (sint32 *)(base + (sint32)obj->ids_04);
        genAct->ids_04 = (sint32 *)(base + (sint32)genAct->ids_04);
        for (k = 0; k < obj->count_00; k++) {
            obj->ids_04[k] = (sint32)&gameObjectsInfo[obj->ids_04[k]];
        }
    }
}

/* INIT 0x8014D118; authored name; prototype counterpart func_80146B14. Retail assert line 753. */
void InitCreateRuntimes(void)
{
    struct SfMoInitRuntime36 {
        uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 word_04; void *anim_08; void *move_0c; void *cas_10;
        void *target_14; void *health_18; void *npc_1c; uint8 flags_20; uint8 byte_21; uint8 state_22; uint8 flags_23;
    } *rt;
    extern sint32 sf_init_word_80116A5C;
    extern char sf_init_text_8014C284[];
    extern uint8 sf_init_IsInvisibleClass(sint16 index);
    sint32 i;
    uint8 *info;

    rt = (struct SfMoInitRuntime36 *)EGSMemMalloc(sf_init_word_80116A5C * sizeof(struct SfMoInitRuntime36));
    if (rt == 0) {
        EGSDebugAssert(1, 0, sf_init_text_8014C284, SF_INIT_LINE_RUNTIMES);
    }
    for (i = 0; i < sf_init_word_80116A5C; i++) {
        rt->cas_10 = 0;
        rt->target_14 = 0;
        rt->anim_08 = 0;
        rt->move_0c = 0;
        rt->health_18 = (uint8 *)&gameObjectsInfo[i] + 0x38;
        if (!sf_init_IsInvisibleClass(i)) {
            rt->id_02 = i;
            rt->flags_00 = 0;
            rt->flags_01 = 0;
            rt->flags_23 = 0;
            rt->flags_20 = 6;
            rt->byte_21 = 0;
            rt->state_22 = 0;
            rt->word_04 = 0;
            rt->npc_1c = 0;
            *(void **)((uint8 *)&gameObjectsInfo[i] + 0x34) = rt;
            rt++;
        } else {
            info = (uint8 *)&gameObjectsInfo[(sint16)i];
            *(uint16 *)(info + 0x26) = 0;
            *(uint16 *)(info + 0x24) = 0;
            *(void **)(info + 0x34) = 0;
        }
    }
}

/* INIT 0x8014D270; authored name; prototype counterpart func_80146C6C. Retail assert line 840. */
void InitLoadHogTextures(char *name)
{
    extern uint8 sf_init_hog_80160000;
    extern uint8 sf_init_hog_80187B00;
    extern uint8 sf_init_word_8010C240;
    extern char sf_init_text_8014C284[];
    extern char sf_init_text_8014C290[];
    extern char sf_init_text_8014C2A4[];
    extern void SpriteSetupInterface(void *hog);
    extern void SetupMultiTextures(void *hog, sint32 count, void *textures);
    extern void ObjectTextureAnimationsHack(void);
    char unused[32];
    uint32 tex[12];
    struct SfMoHog { void *data; uint32 opaque04[3]; } hog;
    struct SfMoHog *h;
    sint32 count;
    sint32 i;

#if SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)
    /* PAL counts from the end: its paths have a language folder. */
    if (name[strlen(name) - 8] == 'I')
#else
    if (name[8] == 'I')
#endif
    {
        hog.data = &sf_init_hog_80160000;
    } else {
        hog.data = &sf_init_hog_80187B00;
    }
    h = &hog;
    count = EGSHogGetBlockCount((const SfHog *)h);
    i = 0;
    if (count > 0) {
        do {
            if (EGSHogGetBlock((SfHogHandleView4 *)h, i, tex) != 0) {
                EGSDebugAssert(1, 0, sf_init_text_8014C284, SF_INIT_LINE_HOG_TEXTURES);
            }
            EGSTextureCreate((SfSpriteRecord44 *)tex);
            EGSTextureLoad((uint8 *)tex);
        } while (++i < count);
    }
    if (strcmp(name, sf_init_text_8014C290) == 0) {
        SpriteSetupInterface(h);
    } else if (strcmp(name, sf_init_text_8014C2A4) == 0) {
        SetupMultiTextures(h, 5, &sf_init_word_8010C240);
        SpriteCreateFootFx((uint32)h);
        ObjectTextureAnimationsHack();
    }
}

/* INIT 0x8014E748; prototype SIPHON.MAP name ObjectMakeMinimumBox. */
void ObjectMakeMinimumBox(uint8 *rt, sint32 w, sint32 h, sint32 d)
{
    uint8 *anim = *(uint8 **)(rt + 8);

    if (anim != 0) {
        sint32 *box = *(sint32 **)(anim + 0x10);
        sint32 sx = box[4] - box[0];
        sint32 sy, sz;
        if (sx < w) {
            sx = (w - sx) >> 1;
            box[0] -= sx;
            box[4] += sx;
        }
        sy = box[5] - box[1];
        if (sy < h) {
            sy = (h - sy) >> 1;
            box[1] -= sy;
            box[5] += sy;
        }
        sz = box[6] - box[2];
        if (sz < d) {
            sz = (d - sz) >> 1;
            box[2] -= sz;
            box[6] += sz;
        }
    }
}

/* INIT 0x8014E804; prototype SIPHON.MAP name ObjectMakeMaximumBox. */
void ObjectMakeMaximumBox(uint8 *rt, sint32 w, sint32 h, sint32 d)
{
    uint8 *anim = *(uint8 **)(rt + 8);

    if (anim != 0) {
        sint32 *box = *(sint32 **)(anim + 0x10);
        sint32 sx = box[4] - box[0];
        sint32 sy, sz;
        if (w < sx) {
            sx = (sx - w) >> 1;
            box[0] += sx;
            box[4] -= sx;
        }
        sy = box[5] - box[1];
        if (h < sy) {
            sy = (sy - h) >> 1;
            box[1] += sy;
            box[5] -= sy;
        }
        sz = box[6] - box[2];
        if (d < sz) {
            sz = (sz - d) >> 1;
            box[2] += sz;
            box[6] -= sz;
        }
    }
}

/* INIT 0x8014E8C0; prototype SIPHON.MAP name ObjectRaiseTopOfBoxIfTooShort. */
void ObjectRaiseTopOfBoxIfTooShort(uint8 *rt, sint32 h)
{
    struct SfMoMatrix { sint16 m[3][3]; sint16 pad; sint32 t[3]; } m;
    struct SfMoVector { sint32 vx, vy, vz, pad; } axes[3];
    uint8 *anim;
    sint32 *box;
    sint32 ax;
    sint32 ay;
    sint32 az;
    sint32 up;
    sint32 grow;
    sint32 len;

    anim = *(uint8 **)(rt + 8);
    if (anim != 0) {
        box = *(sint32 **)(anim + 0x10);
        m.m[0][0] = (*(sint16 **)(*(uint8 **)(rt + 8) + 0xC))[0];
        m.m[0][1] = -(*(sint16 **)(*(uint8 **)(rt + 8) + 0xC))[1];
        m.m[0][2] = (*(sint16 **)(*(uint8 **)(rt + 8) + 0xC))[2];
        m.m[1][0] = -(*(sint16 **)(*(uint8 **)(rt + 8) + 0xC))[3];
        m.m[1][1] = (*(sint16 **)(*(uint8 **)(rt + 8) + 0xC))[4];
        m.m[1][2] = -(*(sint16 **)(*(uint8 **)(rt + 8) + 0xC))[5];
        m.m[2][0] = (*(sint16 **)(*(uint8 **)(rt + 8) + 0xC))[6];
        m.m[2][1] = -(*(sint16 **)(*(uint8 **)(rt + 8) + 0xC))[7];
        m.m[2][2] = (*(sint16 **)(*(uint8 **)(rt + 8) + 0xC))[8];
        axes[0].vx = m.m[0][0];
        axes[0].vy = m.m[1][0];
        axes[0].vz = m.m[2][0];
        axes[1].vx = m.m[0][1];
        axes[1].vy = m.m[1][1];
        axes[1].vz = m.m[2][1];
        axes[2].vx = m.m[0][2];
        axes[2].vy = m.m[1][2];
        axes[2].vz = m.m[2][2];
        ax = axes[0].vy >= 0 ? axes[0].vy : -axes[0].vy;
        ay = axes[1].vy >= 0 ? axes[1].vy : -axes[1].vy;
        az = axes[2].vy >= 0 ? axes[2].vy : -axes[2].vy;
        up = ax < (ay < az ? az : ay) ? (ay < az ? az : ay) : ax;
        if (up == ax) {
            len = box[4] - box[0];
            grow = h - len;
            if (grow < 0) {
                grow = 0;
            }
            if (axes[0].vy >= 0) {
                box[4] += grow;
            } else {
                box[0] -= grow;
            }
        } else if (up == ay) {
            len = box[5] - box[1];
            grow = h - len;
            if (grow < 0) {
                grow = 0;
            }
            if (axes[1].vy >= 0) {
                box[1] -= grow;
            } else {
                box[5] += grow;
            }
        } else if (up == az) {
            len = box[6] - box[2];
            grow = h - len;
            if (grow < 0) {
                grow = 0;
            }
            if (axes[2].vy >= 0) {
                box[6] += grow;
            } else {
                box[2] -= grow;
            }
        }
    }
}

/* INIT 0x8014EB54; prototype SIPHON.MAP name UseObjectTeleportCameraSetup. */
void UseObjectTeleportCameraSetup(void *object)
{
    struct SfMoInitObject { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 camera_04; uint8 opaque08[26]; uint8 state_22; };
    extern sint32 ObjectInvisibleMatchToRefID(sint16 ref, sint32 cls);
    struct SfMoInitObject *rt = object;
    sint16 teleport;
    sint16 camera;

    rt->camera_04 = -1;
    teleport = ObjectInvisibleMatchToRefID(rt->id_02, 0x77);
    if (rt->id_02 != teleport && rt->state_22 != 2) {
        camera = ObjectInvisibleMatchToRefID(teleport, 0x22);
        if (camera != teleport) {
            rt->camera_04 = camera;
        }
    }
}

/* INIT 0x8014EBD4; authored name; prototype counterpart func_80147F38 (keycard model). Retail assert lines 257/258. */
void InitCreateKeycardAnim(sint16 id)
{
    extern char sf_init_text_8014C310[];
    extern char sf_init_text_8014C31C[];
    extern char sf_init_text_8014C328[];
    SfMatrix32 mat;
    sint32 pos[4];
    uint32 model;
    uint32 xmodel;
    uint8 *anim;
    uint8 *rt;
    void *frame;
    uint8 *info;

    rt = *(uint8 **)((uint8 *)&gameObjectsInfo[id] + 0x34);
    frame = &model;
    LevelGetModel(sf_init_text_8014C310, frame);
    LevelGetModel(sf_init_text_8014C31C, &xmodel);
    if (model == 0) {
        EGSDebugAssert(1, 0, sf_init_text_8014C328, 0x101);
    }
    if (xmodel == 0) {
        EGSDebugAssert(1, 0, sf_init_text_8014C328, 0x102);
    }
    if (model != 0) {
        info = (uint8 *)&gameObjectsInfo[id];
        *(sint32 *)(info + 0x24) = 0;
        EGSAnimSimpleCreate(model, (SfAddress)(info + 4), 0x04010000, &anim);
        if (anim != 0) {
            *(sint32 *)(anim + 0x18) = 0;
            anim[9] = 0x11;
            *(sint16 *)(anim + 0x14) = id + 0x2000;
            frame = *(void **)(anim + 0xC);
            LevelGetGameObjectStartPosition(id, pos);
            EGSFrameSetPosition(frame, 0, (const SfVector3 *)pos);
            LevelGetGameObjectMatrix(id, &mat);
            EGSFrameSetRotationMatrix(frame, 0, &mat);
            EGSFrameUpdateHierarchy(frame);
        }
    } else {
        anim = 0;
    }
    *(uint8 **)(rt + 8) = anim;
    if (anim != 0 && xmodel != 0) {
        (*(uint32 **)(anim + 0x10))[9] = xmodel;
        (*(uint8 **)(rt + 8))[0xA] |= 8;
    }
    *(uint8 **)(rt + 0x18) = (uint8 *)&gameObjectsInfo[*(sint16 *)(rt + 2)] + 0x38;
}

/* INIT 0x8014EDBC; prototype SIPHON.MAP name AUTOPICKUPObjInit. */
void AUTOPICKUPObjInit(void *object)
{
    struct SfMoInitHealth { uint8 opaque00[6]; sint16 armor_06; sint16 health_08; };
    struct SfMoInitAnim { uint8 opaque00[8]; uint8 flags_08; uint8 byte_09; };
    struct SfMoInitObject { uint8 flags_00; uint8 flags_01; sint16 id_02; uint8 opaque04[4]; struct SfMoInitAnim *anim_08;
        uint8 opaque0c[12]; struct SfMoInitHealth *health_18; uint8 opaque1c[4]; uint8 flags_20; uint8 opaque21; uint8 state_22; };
    extern void sf_init_func_8014EBD4(sint32 id);
    extern sint32 sf_init_word_80116B2C;
    struct SfMoInitObject *rt = object;
    struct SfMoInitHealth *health;

    rt->state_22 = 0;
    sf_init_func_8014EBD4(rt->id_02);
    rt->flags_01 = 0x40;
    rt->anim_08->flags_08 |= 8;
    health = rt->health_18;
    rt->flags_00 &= 0x9D;
    health->armor_06 = 0x7FFF;
    health->health_08 = 0x7FFF;
    sf_init_word_80116B2C++;
}

/* INIT 0x8014EE38; prototype SIPHON.MAP name COMPUTERObjInit. */
void COMPUTERObjInit(uint8 *rt, sint32 type)
{
    extern void TargetInitGobj(void *object, void *target, sint32 a, sint32 b);
    extern void UseObjectTeleportCameraSetup(void *object);
    extern uint8 sf_init_target_8012C8B0;

    rt[0x22] = 0;
    sub_8014C94C(*(sint16 *)(rt + 2), 0);
    (*(uint8 **)(rt + 8))[9] = 0x40;
    rt[0] &= 0x16;
    if (type != 5) {
        rt[0] &= ~0x10;
    } else {
        rt[0] |= 0x10;
    }
    rt[0x20] |= 0x80;
    TargetInitGobj(rt, &sf_init_target_8012C8B0, 0, 0);
    *(void **)(rt + 0x10) = 0;
    UseObjectTeleportCameraSetup(rt);
}

/* INIT 0x8014EED8; authored name; prototype counterpart func_801482D4. Retail also accepts model class 0x7E. */
void InitFindLinkedCamera(void *object)
{
    struct SfMoInfo76 { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; void *runtime_34; uint8 opaque38[20]; };
    struct SfMoModel20 { sint16 type_00; uint8 opaque02[18]; };
    struct SfMoRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 camera_04; };
    extern struct SfMoInfo76 *sf_init_objects_80115CCC;
    extern struct SfMoModel20 *sf_init_models_80116B98;
    struct SfMoRuntime *rt = object;
    struct SfMoInfo76 *info = sf_init_objects_80115CCC;
    void *runtime;
    sint16 id;
    sint32 type;
    sint32 depth;

    rt->camera_04 = -1;
    id = info[rt->id_02].ref_30;
    depth = 1;
    while (id != -1) {
        runtime = info[id].runtime_34;
        type = id != 0x29A ? sf_init_models_80116B98[info[id].model_00].type_00 : 0x29A;
        if (type == 0x22) {
            rt->camera_04 = id;
            return;
        }
        if (runtime != 0 && type != 6 && type != 0x49 && type != 0x71 && type != 0x76 && type != 0x3E &&
            type != 0xA && type != 0x60 && type != 0x61 && type != 0x54 && type != 7 && type != 0x3B && type != 0x7E) {
            return;
        }
        if (++depth >= 3) {
            return;
        }
        info = sf_init_objects_80115CCC;
        id = info[id].ref_30;
    }
}

/* INIT 0x801502F0; prototype SIPHON.MAP name ROTATINGObjInit. */
void ROTATINGObjInit(uint8 *rt)
{
    rt[0x22] = 0;
    sub_8014C94C(*(sint16 *)(rt + 2), 0);
    (*(uint8 **)(rt + 8))[9] = 0x40;
    MovementGobjInit(rt, 0, 0, 0, 0);
    PhysicsGobjBasicInit((const SfPhysicsGobj *)rt, 0x2000, 1);
    CollisionGobjBasicInit(rt, (*(sint32 **)(rt + 0xC))[1], 0x666, 0x1000, 0x800, 0);
}

/* INIT 0x8015050C; prototype SIPHON.MAP name ObjectSetupCar. */
void ObjectSetupCar(sint16 id)
{
    struct SfMoMatrix { sint16 m[3][3]; sint16 pad; sint32 t[3]; };
    struct SfMoVector { sint32 vx, vy, vz, pad; };
    struct SfMoAnim { uint8 opaque00[12]; struct SfMoMatrix *frame_0c; sint32 *box_10; };
    struct SfMoRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 word_04; struct SfMoAnim *anim_08; };
    struct SfMoInfo76 { sint32 model_00; uint8 opaque04[44]; sint32 ref_30; struct SfMoRuntime *runtime_34; uint8 opaque38[20]; };
    struct SfMoModel20 { uint16 type_00; uint8 opaque02[18]; };
    extern struct SfMoInfo76 *sf_init_objects_80115CCC;
    extern struct SfMoModel20 *sf_init_models_80116B98;
    extern void sf_init_EGSFrameCreateWithNode(struct SfMoMatrix **frame, struct SfMoMatrix *parent);
    extern void sf_init_EGSFrameSetMatrix(struct SfMoMatrix *frame, sint32 relative, struct SfMoMatrix *matrix);
    struct SfMoVector carPos;
    struct SfMoVector pos;
    struct SfMoMatrix m;
    struct SfMoRuntime *rt;
    struct SfMoRuntime *car;
    sint16 type;
    sint16 next;

#define SF_MO_ATTACH(rt, parent)                                              \
    if (&(rt)->anim_08->frame_0c != 0 && (rt)->anim_08->frame_0c != 0) {     \
        m.m[0][0] = (rt)->anim_08->frame_0c->m[0][0];                         \
        m.m[0][1] = -(rt)->anim_08->frame_0c->m[0][1];                        \
        m.m[0][2] = (rt)->anim_08->frame_0c->m[0][2];                         \
        m.m[1][0] = -(rt)->anim_08->frame_0c->m[1][0];                        \
        m.m[1][1] = (rt)->anim_08->frame_0c->m[1][1];                         \
        m.m[1][2] = -(rt)->anim_08->frame_0c->m[1][2];                        \
        m.m[2][0] = (rt)->anim_08->frame_0c->m[2][0];                         \
        m.m[2][1] = -(rt)->anim_08->frame_0c->m[2][1];                        \
        m.m[2][2] = (rt)->anim_08->frame_0c->m[2][2];                         \
        m.t[0] = (rt)->anim_08->frame_0c->t[0];                               \
        m.t[1] = -(rt)->anim_08->frame_0c->t[1];                              \
        m.t[2] = (rt)->anim_08->frame_0c->t[2];                               \
        sf_init_EGSFrameCreateWithNode(&(rt)->anim_08->frame_0c, parent);     \
        sf_init_EGSFrameSetMatrix((rt)->anim_08->frame_0c, 0, &m);            \
        EGSFrameUpdateHierarchy((rt)->anim_08->frame_0c);                     \
    }
    rt = sf_init_objects_80115CCC[id].runtime_34;
    next = sf_init_objects_80115CCC[rt->id_02].ref_30;
    if (next == -1) {
        return;
    }
    type = next != 0x29A ? (sint16)sf_init_models_80116B98[sf_init_objects_80115CCC[next].model_00].type_00 : 0x29A;
    if (type == 0x2C) {
        car = sf_init_objects_80115CCC[next].runtime_34;
        carPos.vx = car->anim_08->frame_0c->t[0];
        carPos.vy = car->anim_08->frame_0c->t[1];
        carPos.vz = car->anim_08->frame_0c->t[2];
        carPos.vy = -carPos.vy;
        pos.vx = rt->anim_08->frame_0c->t[0];
        pos.vy = rt->anim_08->frame_0c->t[1];
        pos.vz = rt->anim_08->frame_0c->t[2];
        pos.vy = -pos.vy;
        car->anim_08->box_10[1] = carPos.vy - pos.vy + rt->anim_08->box_10[5];
        SF_MO_ATTACH(car, 0);
        SF_MO_ATTACH(rt, car->anim_08->frame_0c);
        next = sf_init_objects_80115CCC[car->id_02].ref_30;
        if (next != -1) {
            rt = sf_init_objects_80115CCC[next].runtime_34;
            SF_MO_ATTACH(rt, car->anim_08->frame_0c);
        }
    }
#undef SF_MO_ATTACH
}

/* INIT 0x8014F344; prototype SIPHON.MAP name EFFECTSObjInit. Retail adds the 0x36 path setup. */
void EFFECTSObjInit(void *object, sint32 type)
{
    struct SfMoAnim { uint8 opaque00[8]; uint8 flags_08; uint8 byte_09; };
    struct SfMoRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 word_04; struct SfMoAnim *anim_08; uint8 opaque0c[22]; uint8 state_22; };
    struct SfMoInfo76 { sint32 model_00; uint8 opaque04[36]; sint32 path_28; uint8 opaque2c[32]; };
    extern struct SfMoInfo76 *sf_init_objects_80115CCC;
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    extern void sf_init_func_8015389C(void *object, sint32 mode);
    struct SfMoRuntime *rt = object;
    sint32 n;

    rt->state_22 = 0;
    LevelCreateGOBJ(rt->id_02, 0);
    rt->anim_08->flags_08 |= 8;
    if (type == 0x75) {
        if (sf_init_objects_80115CCC[rt->id_02].path_28 != 0) {
            n = sf_init_objects_80115CCC[rt->id_02].path_28;
        } else {
            n = 1;
        }
        rt->flags_01 = n;
    } else if (type == 0x36) {
        sf_init_func_8015389C(rt, 1);
    }
}

/* INIT 0x8014F444; prototype SIPHON.MAP name ELEVATORObjInit. Retail path setup lives in INIT at 0x8015389C. */
void ELEVATORObjInit(void *object_rt, sint32 type)
{
    struct SfMoAnim { uint8 opaque00[9]; uint8 byte_09; uint8 byte_0a; uint8 flags_0b; uint8 opaque0c[4]; sint32 *box_10; };
    struct SfMoRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 word_04; struct SfMoAnim *anim_08; sint32 *move_0c;
        uint8 opaque10[18]; uint8 state_22; uint8 flags_23; };
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    extern void sf_init_PathSetupEX(void *object, sint32 mode);
    extern void sf_init_PathSetPositionToPoint(void *object, sint32 point);
    extern sint32 sf_init_PathGetNumPoints(void *object);
#define rt ((struct SfMoRuntime *)object_rt)
    sint16 hi;
    sint32 t;

    rt->state_22 = 0xD;
    LevelCreateGOBJ(rt->id_02, 0);
    rt->anim_08->byte_09 = 0x40;
    rt->anim_08->flags_0b |= 1;
    rt->anim_08->box_10[5] = 0xA6;
    sf_init_PathSetupEX(rt, 1);
    if (rt->move_0c != 0) {
        rt->flags_01 |= 0x80;
        if (type != 0x40) {
            sf_init_PathSetPositionToPoint(rt, 0);
        } else {
            sf_init_PathSetPositionToPoint(rt, sf_init_PathGetNumPoints(rt) - 1);
            rt->move_0c[0x164 / 4] = 0;
            rt->move_0c[0x16C / 4] = 1;
        }
        t = rt->flags_01 & 0x80;
        hi = t;
        rt->flags_01 = t;
        if (t) {
            rt->flags_01 = hi | (sf_init_PathGetNumPoints(rt) & 0x7F);
        } else {
            rt->flags_01 = hi | 1;
        }
    } else {
        rt->flags_01 &= ~0x80;
    }
    rt->flags_00 &= ~0x0A;
    rt->flags_00 |= 1;
    rt->flags_00 &= ~0x80;
    if (type != 0xC) {
        rt->flags_00 &= ~0x10;
        if (type == 0xD) {
            rt->flags_00 &= ~4;
        }
    } else {
        rt->flags_00 |= 0x10;
    }
    rt->word_04 = 0;
    rt->flags_23 |= 4;
#undef rt
}

/* INIT 0x8014F5CC; prototype SIPHON.MAP name FIREObjInit. Retail body differs (path setup, flag bits). */
void FIREObjInit(void *object_rt, sint32 type)
{
    struct SfMoAnim { uint8 opaque00[8]; uint8 flags_08; uint8 byte_09; uint8 flags_0a; uint8 flags_0b; };
    struct SfMoRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 word_04; struct SfMoAnim *anim_08; uint8 opaque0c[22]; uint8 state_22; };
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    extern void sf_init_PathSetupEX(void *object, sint32 mode);
#define rt ((struct SfMoRuntime *)object_rt)

    rt->state_22 = 0;
    LevelCreateGOBJ(rt->id_02, 0);
    rt->flags_00 &= ~0x80;
    rt->anim_08->flags_0b |= 0x80;
    switch (type) {
    case 0x25:
    case 0x27:
    case 0x30:
    case 0x5A:
        rt->anim_08->flags_0b |= 0x10;
        rt->anim_08->flags_08 |= 8;
        rt->anim_08->flags_0b |= 8;
        break;
    }
    {
        uint8 keep = rt->flags_01 & 0x80;
        rt->flags_00 &= ~0x40;
        rt->flags_01 = keep;
    }
    sf_init_PathSetupEX(rt, 1);
#undef rt
}

/* INIT 0x8014F6D0; prototype SIPHON.MAP name GENObjInit (MAIN host stub already owns that C name). Retail checks level 8 for class 0x11. */
void InitGENObjInit(void *object)
{
    struct SfMoAnim { uint8 opaque00[9]; uint8 byte_09; uint8 byte_0a; uint8 flags_0b; uint8 opaque0c[12]; sint32 word_18; };
    struct SfMoRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 word_04; struct SfMoAnim *anim_08; uint8 opaque0c[20]; uint8 flags_20; uint8 byte_21; uint8 state_22; };
    struct SfMoInfo76 { sint32 model_00; uint8 opaque04[72]; };
    struct SfMoModel20 { sint16 type_00; uint8 opaque02[18]; };
    extern struct SfMoInfo76 *sf_init_objects_80115CCC;
    extern struct SfMoModel20 *sf_init_models_80116B98;
    extern sint16 sf_init_level_80130C88;
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    struct SfMoRuntime *rt = object;
    sint32 type;

    type = rt->id_02 != 0x29A ? sf_init_models_80116B98[sf_init_objects_80115CCC[rt->id_02].model_00].type_00 : 0x29A;
    rt->state_22 = 0;
    LevelCreateGOBJ(rt->id_02, 0);
    switch (type) {
    case 0x11:
        if (sf_init_level_80130C88 != 8) {
            rt->anim_08->flags_0b |= 1;
        }
        rt->anim_08->byte_09 = 0x40;
        rt->flags_20 |= 0x80;
        break;
    case 0x4E:
        rt->anim_08->byte_09 = 0x40;
        rt->flags_20 |= 0x20;
        break;
    case 0x19:
        rt->anim_08->word_18 = 0;
        rt->anim_08->byte_09 = 0x18;
        rt->flags_20 |= 0x80;
        break;
    }
}

/* INIT 0x8014FCA0; prototype SIPHON.MAP name LASERObjInit. */
void LASERObjInit(void *object_rt)
{
    struct SfMoAnim { uint8 opaque00[9]; uint8 byte_09; uint8 flags_0a; uint8 flags_0b; uint8 opaque0c[4]; sint32 *box_10; uint8 opaque14[4]; sint32 word_18; };
    struct SfMoHealth { uint8 opaque00[6]; sint16 armor_06; sint16 health_08; };
    struct SfMoRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 word_04; struct SfMoAnim *anim_08; uint8 opaque0c[12];
        struct SfMoHealth *health_18; uint8 opaque1c[6]; uint8 state_22; };
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    extern void sf_init_PathSetupEX(void *object, sint32 mode);
    struct SfMoHealth *health;
#define rt ((struct SfMoRuntime *)object_rt)

    rt->state_22 = 5;
    LevelCreateGOBJ(rt->id_02, 0);
    sf_init_PathSetupEX(rt, 1);
    health = rt->health_18;
    rt->flags_00 &= 0x3F;
    health->armor_06 = 0x7FFF;
    health->health_08 = 0x7FFF;
    rt->anim_08->word_18 = 0;
    rt->anim_08->byte_09 = 0x17;
    rt->anim_08->flags_0a |= 0x20;
    rt->anim_08->box_10[10] |= 0x8000;
    rt->anim_08->flags_0b |= 8;
    rt->flags_01 &= 0x80;
#undef rt
}

/* INIT 0x80150148; prototype SIPHON.MAP name PICKUPObjInit. LevelGameObjectHasModel is inline in retail. */
void PICKUPObjInit(void *object_rt)
{
    struct SfMoAnim { uint8 opaque00[9]; uint8 byte_09; uint8 opaque0a[14]; sint32 word_18; };
    struct SfMoHealth { uint8 opaque00[6]; sint16 armor_06; sint16 health_08; };
    struct SfMoRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 word_04; struct SfMoAnim *anim_08; uint8 opaque0c[12];
        struct SfMoHealth *health_18; uint8 opaque1c[6]; uint8 state_22; };
    struct SfMoInfo76 { sint32 model_00; uint8 opaque04[32]; sint32 word_24; uint8 opaque28[36]; };
    struct SfMoModel20 { sint16 type_00; uint8 opaque02[2]; char *name_04; uint8 opaque08[12]; };
    extern struct SfMoInfo76 *sf_init_objects_80115CCC;
    extern struct SfMoModel20 *sf_init_models_80116B98;
    extern uint8 sf_init_PickupGetData(void);
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    extern void ObjectRaiseTopOfBoxIfTooShort(void *object, sint32 h);
    extern void UseObjectTeleportCameraSetup(void *object);
    struct SfMoHealth *health;
#define rt ((struct SfMoRuntime *)object_rt)

    rt->state_22 = 0xB;
    if (sf_init_objects_80115CCC[rt->id_02].word_24 != 0) {
        rt->flags_01 = sf_init_PickupGetData();
        sf_init_objects_80115CCC[rt->id_02].word_24 = 0;
    }
    if (*sf_init_models_80116B98[sf_init_objects_80115CCC[rt->id_02].model_00].name_04 != 0) {
        LevelCreateGOBJ(rt->id_02, 0);
        if ((rt->id_02 != 0x29A ? sf_init_models_80116B98[sf_init_objects_80115CCC[rt->id_02].model_00].type_00 : 0x29A) != 0x4F) {
            rt->anim_08->byte_09 = 0x40;
        } else {
            rt->anim_08->word_18 = 0;
            rt->anim_08->byte_09 = 0x10;
        }
        ObjectRaiseTopOfBoxIfTooShort(rt, 0x30);
    }
    health = rt->health_18;
    rt->flags_00 &= ~0x20;
    health->armor_06 = 0x7FFF;
    health->health_08 = 0x7FFF;
    UseObjectTeleportCameraSetup(rt);
#undef rt
}

/* INIT 0x8015037C; prototype SIPHON.MAP name SWITCHObjInit. */
void SWITCHObjInit(void *object_rt, sint32 type)
{
    struct SfMoAnim { uint8 opaque00[9]; uint8 byte_09; uint8 byte_0a; uint8 flags_0b; uint8 opaque0c[12]; sint32 word_18; };
    struct SfMoHealth { uint8 opaque00[6]; sint16 armor_06; sint16 health_08; };
    struct SfMoRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 word_04; struct SfMoAnim *anim_08; uint8 opaque0c[12];
        struct SfMoHealth *health_18; uint8 opaque1c[4]; uint8 flags_20; uint8 byte_21; uint8 state_22; uint8 flags_23; };
    extern uint8 sf_init_target_8012C8B0;
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    extern void TargetInitGobj(void *object, void *target, sint32 a, sint32 b);
    extern void ObjectMakeMinimumBox(void *object, sint32 w, sint32 h, sint32 d);
    extern void UseObjectTeleportCameraSetup(void *object);
#define rt ((struct SfMoRuntime *)object_rt)
    struct SfMoHealth *health;

    rt->state_22 = 0xE;
    LevelCreateGOBJ(rt->id_02, 0);
    if (type != 0x79 && type != 0x7A && type != 0x7B && type != 0x7C) {
        rt->anim_08->byte_09 = 0x40;
    } else {
        rt->anim_08->word_18 = 0;
        rt->anim_08->byte_09 = 0x10;
    }
    rt->anim_08->flags_0b |= 1;
    rt->flags_00 &= 0x9F;
    if (type != 0x1C && type != 0x7A) {
        rt->flags_00 &= ~0x10;
    } else {
        rt->flags_00 |= 0x10;
    }
    if (type != 0x3A) {
        health = rt->health_18;
        rt->flags_20 |= 0x80;
        health->armor_06 = 0x7FFF;
        health->health_08 = 0x7FFF;
    }
    if (type == 0x3A || (type != 0x1C && type != 0x7A && type != 0x24 && type != 0x7B && type != 0x79 &&
                         type != 0x7C && type != 0x6A)) {
        TargetInitGobj(rt, &sf_init_target_8012C8B0, 0, 0);
    }
    ObjectMakeMinimumBox(rt, 0x20, 0x20, 0x10);
    if (type != 0x41 && type != 0x6A && type != 0x3A) {
        UseObjectTeleportCameraSetup(rt);
    } else {
        rt->word_04 = -1;
    }
#undef rt
}

/* INIT 0x8014CC70; authored name; prototype func_801466C8 (find level models; retail adds per-level infrared model names). */
void LevelFindModels(void)
{
    struct SfMoModelInfo { sint16 type_00; uint8 opaque02[2]; char *name_04; sint32 model_08; char *xname_0c; sint32 xmodel_10; };
    extern sint16 sf_init_level_80130C88;
    extern sint16 gLevelSpecificNpcID;
    extern sint16 gLevelSpecificNpcID2;
    extern void *gLevelSpecificNpcName;
    extern void *gLevelSpecificNpc2Name;
    extern sint32 sf_init_gLevelUniqueGameObjCount;
    extern sint32 sf_init_word_80116A5C;
    extern char sf_init_text_8014C23C[];
    extern char sf_init_text_8014C248[];
    extern char sf_init_text_8014C254[];
    extern char sf_init_text_8014C260[];
    extern char sf_init_text_8014C26C[];
    extern char sf_init_text_8014C274[];
    extern char sf_init_text_8014C27C[];
    extern sint32 sf_init_strlen(const char *text);
    extern char *sf_init_strcat(char *text, const char *tail);
    sint32 ir;
    sint32 err;
    struct SfMoModelInfo *mi;
    sint16 i;

#define SF_MO_MODELS ((struct SfMoModelInfo *)gameObjectsModelInfo)
#define SF_MO_MODEL_AT(i) ((struct SfMoModelInfo *)((i) * sizeof(struct SfMoModelInfo) + (uint32)gameObjectsModelInfo))
    gLevelSpecificNpcID = -1;
    gLevelSpecificNpcID2 = -1;
    gLevelSpecificNpcName = 0;
    gLevelSpecificNpc2Name = 0;
    if (sf_init_level_80130C88 == 3) {
        err = EGSHogGetBlockByName(gPermHogFile, sf_init_text_8014C23C, (uint32_t *)&ir);
    } else if (sf_init_level_80130C88 == 7 || sf_init_level_80130C88 == 8 || sf_init_level_80130C88 == 10) {
        err = EGSHogGetBlockByName(gPermHogFile, sf_init_text_8014C248, (uint32_t *)&ir);
    } else if (sf_init_level_80130C88 == 18 || sf_init_level_80130C88 == 19) {
        err = EGSHogGetBlockByName(gPermHogFile, sf_init_text_8014C254, (uint32_t *)&ir);
    } else {
        err = EGSHogGetBlockByName(gPermHogFile, sf_init_text_8014C260, (uint32_t *)&ir);
    }
    if (err == 0) {
        EGSDisplayRegisterInfraredModel(ir);
    }
    for (i = 0; i < sf_init_gLevelUniqueGameObjCount; i++) {
        mi = SF_MO_MODEL_AT(i);
        if (*mi->name_04 != 0) {
            mi->name_04[sf_init_strlen(mi->name_04) - 4] = 0;
            sf_init_strcat(SF_MO_MODELS[i].name_04, sf_init_text_8014C26C);
            if (EGSHogGetBlockByName(gPermHogFile, SF_MO_MODELS[i].name_04, (uint32_t *)&SF_MO_MODELS[i].model_08) != 0) {
                struct SfMoModelInfo *m = SF_MO_MODEL_AT(i);

                m->name_04[sf_init_strlen(m->name_04) - 4] = 0;
                sf_init_strcat(SF_MO_MODELS[i].name_04, sf_init_text_8014C274);
                if (EGSHogGetBlockByName(gPermHogFile, SF_MO_MODELS[i].name_04, (uint32_t *)&SF_MO_MODELS[i].model_08) != 0) {
                    struct SfMoModelInfo *m2 = SF_MO_MODEL_AT(i);

                    m2->name_04[sf_init_strlen(m2->name_04) - 4] = 0;
                    sf_init_strcat(SF_MO_MODELS[i].name_04, sf_init_text_8014C27C);
                    EGSHogGetBlockByName(gPermHogFile, SF_MO_MODELS[i].name_04, (uint32_t *)&SF_MO_MODELS[i].model_08);
                }
            }
        }
        mi = SF_MO_MODEL_AT(i);
        if (*mi->xname_0c != 0) {
            mi->xname_0c[sf_init_strlen(mi->xname_0c) - 4] = 0;
            sf_init_strcat(SF_MO_MODELS[i].xname_0c, sf_init_text_8014C26C);
            if (EGSHogGetBlockByName(gPermHogFile, SF_MO_MODELS[i].xname_0c, (uint32_t *)&SF_MO_MODELS[i].xmodel_10) != 0) {
                struct SfMoModelInfo *m = SF_MO_MODEL_AT(i);

                m->xname_0c[sf_init_strlen(m->xname_0c) - 4] = 0;
                sf_init_strcat(SF_MO_MODELS[i].xname_0c, sf_init_text_8014C274);
                if (EGSHogGetBlockByName(gPermHogFile, SF_MO_MODELS[i].xname_0c, (uint32_t *)&SF_MO_MODELS[i].xmodel_10) != 0) {
                    struct SfMoModelInfo *m2 = SF_MO_MODEL_AT(i);

                    m2->xname_0c[sf_init_strlen(m2->xname_0c) - 4] = 0;
                    sf_init_strcat(SF_MO_MODELS[i].xname_0c, sf_init_text_8014C27C);
                    EGSHogGetBlockByName(gPermHogFile, SF_MO_MODELS[i].xname_0c, (uint32_t *)&SF_MO_MODELS[i].xmodel_10);
                }
            }
        }
    }
#undef SF_MO_MODELS
#undef SF_MO_MODEL_AT
    for (i = 0; i < sf_init_word_80116A5C; i++) {
        SysPostMessage(2, 5, 0xFFFE, i, 0, 0, 0, 0);
    }
}

/* INIT 0x8014D5A0; authored name; prototype func_80146EA4 (show the briefing; retail formats two lines with sprintf). */
void LevelShowBriefing(void)
{
    struct SfMoBriefing { char *lines_00[3]; sint32 count_0c; char **objectives_10; };
    struct SfMoSprite44 { uint8 opaque00[44]; };
    extern uint8 gSpareTextWindow;
    extern char sf_init_text_8014C2B4[];
    extern void InterfaceSetMode(sint32 mode);
    extern uint8 TextAddWindow(sint32 x, sint32 y, sint32 w, sint32 h);
    extern sint32 sf_init_sprintf(char *out, const char *format, ...);
    extern uint16 TextAddString(sint32 window, char *text, sint32 a, void *sprites);
    extern sint32 sf_init_strlen(const char *text);
    extern void TextSpriteInitialize(void *sprites, sint32 length);
    extern void sf_init_TextSetWindowColor(sint32 window, sint32 red, sint32 green, sint32 blue);
    char text[80];
    sint32 i;
    sint32 count;
    sint32 len;
    struct SfMoSprite44 *sprites;

    InterfaceSetMode(6);
    gSpareTextWindow = TextAddWindow(-155, -90, 310, 170);
    sf_init_TextSetWindowColor(gSpareTextWindow, 110, 130, 200);
    sf_init_sprintf(text, sf_init_text_8014C2B4, ((struct SfMoBriefing *)gBriefings)->lines_00[0], ((struct SfMoBriefing *)gBriefings)->lines_00[1]);
    TextAddString(gSpareTextWindow, text, -1, 0);
    if (gInitHeap != 0) {
        count = ((struct SfMoBriefing *)gBriefings)->count_0c;
        len = 0;
        if (count >= 3) {
            count = 2;
        }
        for (i = 0; i < count; i++) {
            len += sf_init_strlen(((struct SfMoBriefing *)gBriefings)->objectives_10[i]);
        }
        sprites = (struct SfMoSprite44 *)gInitHeap;
        TextSpriteInitialize(sprites, len);
        for (i = 0; i < count; i++) {
            sprites += TextStringLength(TextAddString(gSpareTextWindow, ((struct SfMoBriefing *)gBriefings)->objectives_10[i], -1, sprites), 0);
        }
        gInitHeap = (uint8_t *)sprites;
    }
}

/* INIT 0x8014C834; authored name; prototype func_801462CC (load level data and overlay; retail sets the collision Y). */
void LevelLoadData(void)
{
    struct SfMoSysInfo { sint16 level_00; uint8 opaque02[30]; };
    struct SfMoLevData { uint8 opaque00[78]; sint16 collideX_4e; sint16 collideZ_50; };
    extern struct SfMoSysInfo gSysInfo;
    extern char *sf_init_gLevelNames[23];
    extern char sf_init_text_8014C21C[];
    extern char sf_init_text_8014C22C[];
    extern struct SfMoLevData *gLevData;
    extern struct SfMoLevData sf_init_levdata_8012F148;
    extern char *sf_init_overlay_names_801545F4[23];
    extern uint8 sf_init_level_overlay_80146630[];
    extern sint32 sf_init_sprintf(char *out, const char *format, ...);
    extern void sf_init_SysLoadData(char *path, void *out, sint32 mode);
    extern void SysLoadOverlay(char *name, void *address, sint32 mode);
    extern void EGSDisplaySetCollideY(sint16 y);
    char path[32];
    char ovl[16];
    char *name;
    sint16 y;

    name = sf_init_gLevelNames[gSysInfo.level_00];
    sf_init_sprintf(path, sf_init_text_8014C21C, name, name);
    gLevData = &sf_init_levdata_8012F148;
    sf_init_SysLoadData(path, &gLevData, 0x800);
    sf_init_sprintf(ovl, sf_init_text_8014C22C, sf_init_overlay_names_801545F4[gSysInfo.level_00]);
    SysLoadOverlay(ovl, sf_init_level_overlay_80146630, 1);
    EGSDisplaySetCollideXZ(gLevData->collideX_4e, gLevData->collideZ_50);
    y = 392;
    if (gSysInfo.level_00 == 6 || gSysInfo.level_00 == 11 || gSysInfo.level_00 == 12 || gSysInfo.level_00 == 13) {
        y += 64;
    }
    EGSDisplaySetCollideY(y);
}

/* INIT 0x8014D744; prototype SIPHON.MAP name ClearHeapBelow. SfAbs_00009038 is the absolute link-time constant 0x9038 that retail loads with lui/addiu (prototype D_5EE8). */
void ClearHeapBelow(sint32 *top)
{
    extern sint32 sf_init_EGSMemAvail(void);
    extern uint8 SfAbs_00009038[];
    sint32 *p;
    sint32 count;
    sint32 i;

    p = top - 1;
    count = (sf_init_EGSMemAvail() >> 2) - 2;
    count -= (uint32)SfAbs_00009038 >> 2;
    count -= 0x1D4C0;
    for (i = 0; i < count; i++) {
        *p-- = 0;
    }
}

/* INIT 0x8014F818; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); glass object init. */
void GLASSObjInit(void *object, sint32 type)
{
    struct SfIgBox { uint8 opaque00[40]; uint32 flags_28; uint8 opaque2c[14]; sint16 unk_3a; };
    struct SfIgAnim { uint8 opaque00[9]; uint8 rate_09; uint8 flags_0a; uint8 flags_0b; uint8 opaque0c[4]; struct SfIgBox *box_10; uint8 opaque14[4]; sint32 unk_18; };
    struct SfIgHealth { uint8 opaque00[6]; sint16 armor_06; sint16 health_08; };
    struct SfIgRt { uint8 flags0_00; uint8 flags1_01; sint16 id_02; uint8 opaque04[4]; struct SfIgAnim *anim_08; uint8 opaque0c[4]; void *cas_10;
        uint8 opaque14[4]; struct SfIgHealth *health_18; uint8 opaque1c[4]; uint8 flags20_20; uint8 unk_21; uint8 unk_22; };
    extern uint8 sf_iglass_target_8012C8B0[];
    extern sint16 sf_iglass_level_80130C88;
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    extern void sf_iglass_InitBxv(struct SfIgBox *box);
    extern void sf_iglass_TargetInitGobj(struct SfIgRt *rt, void *target, sint32 a, sint32 b);
    extern void ObjectMakeMinimumBox(void *rt, sint32 w, sint32 h, sint32 d);
#define rt ((struct SfIgRt *)object)
    struct SfIgHealth *health;

    LevelCreateGOBJ(rt->id_02, 0);
    rt->unk_22 = 0xA;
    rt->cas_10 = 0;
    rt->flags0_00 &= 0x7D;
    rt->flags1_01 &= 0x7F;
    if (type == 0x20 || type == 0x37 || type == 0x2D) {
        sf_iglass_InitBxv(rt->anim_08->box_10);
        rt->anim_08->box_10->unk_3a = 0x180;
        rt->anim_08->flags_0a |= 0x20;
        rt->anim_08->box_10->flags_28 |= 0x8000;
        rt->anim_08->flags_0b |= 8;
    } else if (type == 0x56) {
        rt->unk_21 = 0xA0;
        rt->anim_08->flags_0a |= 0x20;
        rt->anim_08->box_10->flags_28 |= 0x8000;
    }
    if (type != 0x4D && type != 0x70) {
        if (type != 0x51 && type != 0x52) {
            rt->flags0_00 &= ~1;
        } else {
            rt->flags0_00 |= 1;
        }
        rt->anim_08->unk_18 = 0;
        rt->anim_08->rate_09 = 0x15;
    } else {
        rt->flags0_00 |= 1;
        rt->anim_08->unk_18 = 0;
        rt->anim_08->rate_09 = 0x17;
        rt->flags20_20 |= 0x20;
    }
    if (rt->anim_08->flags_0a & 8) {
        rt->flags20_20 |= 0x80;
    } else {
        rt->flags20_20 &= 0x7F;
    }
    if (type != 0x56) {
        sf_iglass_TargetInitGobj(rt, sf_iglass_target_8012C8B0, 0, 0);
    } else {
        if (sf_iglass_level_80130C88 != 6) {
            rt->flags20_20 |= 0x80;
        }
        health = rt->health_18;
        health->armor_06 = 0x7FFF;
        health->health_08 = 0x7FFF;
    }
    ObjectMakeMinimumBox(rt, 0x20, 0x10, 0x20);
#undef rt
}

/* INIT 0x8014FD78; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); light object init (retail adds the large-box and level 4-6 detail flags). */
void LIGHTObjInit(void *object, sint32 type)
{
    struct SfIlBox { sint32 x0_00; uint8 opaque04[4]; sint32 z0_08; uint8 opaque0c[4]; sint32 x1_10; uint8 opaque14[4]; sint32 z1_18; uint8 opaque1c[12]; uint32 flags_28; };
    struct SfIlAnim { uint8 opaque00[9]; uint8 rate_09; uint8 flags_0a; uint8 flags_0b; uint8 opaque0c[4]; struct SfIlBox *box_10; uint8 opaque14[4]; sint32 unk_18; };
    struct SfIlHealth { uint8 opaque00[6]; sint16 armor_06; sint16 health_08; };
    struct SfIlMove { uint8 opaque00[4]; sint32 y_04; };
    struct SfIlRt { uint8 flags0_00; uint8 flags1_01; sint16 id_02; sint32 unk_04; struct SfIlAnim *anim_08; struct SfIlMove *move_0c; void *cas_10;
        uint8 opaque14[4]; struct SfIlHealth *health_18; uint8 opaque1c[4]; uint8 flags20_20; uint8 unk_21; uint8 unk_22; };
    extern uint8 sf_ilight_target_8012C8B0[];
    extern sint16 sf_ilight_level_80130C88;
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    extern void InitAttachObjectPath(void *rt, sint32 mode);
    extern void ObjectMakeMinimumBox(void *rt, sint32 w, sint32 h, sint32 d);
    extern void ObjectMakeMaximumBox(void *rt, sint32 w, sint32 h, sint32 d);
    extern sint32 sf_ilight_PathGetVelocity(struct SfIlRt *rt);
    extern void sf_ilight_TargetInitGobj(struct SfIlRt *rt, void *target, sint32 a, sint32 b);
    extern void sf_ilight_MovementGobjInit(struct SfIlRt *rt, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_ilight_PhysicsGobjBasicInit(struct SfIlRt *rt, sint32 a, sint32 b);
    extern void sf_ilight_CollisionGobjBasicInit(struct SfIlRt *rt, sint32 y, sint32 a, sint32 b, sint32 c, sint32 d);
#define rt ((struct SfIlRt *)object)
    struct SfIlHealth *health;
    sint32 v;

    LevelCreateGOBJ(rt->id_02, 0);
    rt->unk_22 = 4;
    rt->cas_10 = 0;
    rt->unk_21 = 0xFF;
    rt->anim_08->box_10->flags_28 |= 0x100000;
    rt->anim_08->unk_18 = 0;
    rt->anim_08->rate_09 = 0x17;
    rt->anim_08->flags_0b |= 0x80;
    rt->flags0_00 = (rt->flags0_00 | 2) & 0x37;
    rt->flags1_01 &= 0x7F;
    InitAttachObjectPath(rt, type == 0x6D);
    if (type != 0x34) {
        rt->flags20_20 &= 0x7F;
    } else {
        if (rt->anim_08->box_10->x1_10 - rt->anim_08->box_10->x0_00 > 96 || rt->anim_08->box_10->z1_18 - rt->anim_08->box_10->z0_08 > 96) {
            rt->anim_08->flags_0a |= 0x20;
            rt->anim_08->box_10->flags_28 |= 0x8000;
        }
        rt->flags20_20 |= 0x80;
    }
    ObjectMakeMinimumBox(rt, 0x20, 0x20, 0x20);
    if (type == 0x15 || type == 0x23 || type == 0x6B || type == 0x6F || type == 0x28) {
        rt->flags20_20 |= 8;
        rt->anim_08->flags_0b |= 1;
        ObjectMakeMaximumBox(rt, 0x40, 0x40, 0x20);
        if (type == 0x6B || type == 0x6F) {
            v = sf_ilight_PathGetVelocity(rt);
            rt->unk_04 = v;
            rt->flags1_01 = v;
            rt->flags0_00 |= 8;
        }
    } else if (type == 0x13 || type == 0x46) {
        if (rt->anim_08->box_10->x1_10 - rt->anim_08->box_10->x0_00 > 96 || rt->anim_08->box_10->z1_18 - rt->anim_08->box_10->z0_08 > 96) {
            rt->anim_08->flags_0a |= 0x20;
            rt->anim_08->box_10->flags_28 |= 0x8000;
        }
        if (sf_ilight_level_80130C88 == 4 || sf_ilight_level_80130C88 == 5 || sf_ilight_level_80130C88 == 6) {
            rt->anim_08->flags_0b |= 1;
        }
    } else if (type == 0x31 || type == 0x48) {
        rt->anim_08->flags_0a |= 0x20;
        rt->anim_08->box_10->flags_28 |= 0x8000;
    } else if (type == 0x6D) {
        rt->flags1_01 &= 0x80;
        sf_ilight_MovementGobjInit(rt, 0, 0, 0, 0);
        sf_ilight_PhysicsGobjBasicInit(rt, 0x10000, 1);
        sf_ilight_CollisionGobjBasicInit(rt, rt->move_0c->y_04, 0, 0x1000, 0, 0x1000);
    } else if (type == 0x34) {
        rt->unk_04 = 0;
        rt->unk_21 = 0xA0;
    }
    if (type != 0x6F) {
        sf_ilight_TargetInitGobj(rt, sf_ilight_target_8012C8B0, 0, 0);
    } else {
        health = rt->health_18;
        health->armor_06 = 0x7FFF;
        health->health_08 = 0x7FFF;
    }
#undef rt
}

/* INIT 0x80153578; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides) (prototype main weapon.c; retail moved it into INIT); weapon master-anim and drop-slot setup. */
void WeaponInit(void)
{
    struct SfIwMaster { uint8 opaque00[36]; void *drop_24; };
    struct SfIwInfo { char *name_00; struct SfIwMaster *master_04; uint8 opaque08[24]; };
    struct SfIwState { sint16 loaded_00; sint16 reserve_02; };
    struct SfIwAnim { uint8 opaque00[9]; uint8 rate_09; uint8 opaque0a[14]; sint32 unk_18; };
    extern sint32 sf_iweap_available_80115FBC[];
    extern struct SfIwState sf_iweap_state_8012F0B0[];
    extern struct SfIwInfo sf_iweap_info_8010C384[];
    extern void *sf_iweap_permhog_801169C8;
    extern char sf_iweap_file_8014C284[];
    extern char sf_iweap_vest_8014C488[];
    extern char sf_iweap_xest_8014C494[];
    extern struct SfIwMaster *sf_iweap_vestanim_801168E0;
    extern sint32 sf_iweap_drops_8012B828[];
    extern struct SfIwAnim *sf_iweap_anims_80127CE8[];
    extern sint16 sf_iweap_taser_801169A0;
    extern uint8 sf_iweap_ready_80116A74;
    extern sint32 sf_iweap_EGSHogGetBlockByName(void *hog, char *name, void **out);
    extern struct SfIwMaster *sf_iweap_EGSAnimCreateMasterAnim(void *model, sint32 flags);
    extern char *sf_iweap_strcpy(char *dst, char *src);
    extern void sf_iweap_LevelGetModel(char *name, void **out);
    extern void sf_iweap_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    extern void sf_iweap_EGSAnimSimpleCreate(void *model, sint32 frame, sint32 flags, struct SfIwAnim **out);
    char name[16];
    void *model = 0;
    sint32 i;

    sf_iweap_available_80115FBC[0] = 0;
    for (i = 0; i < 0x1A; i++) {
        sf_iweap_state_8012F0B0[i].loaded_00 = 0;
        sf_iweap_state_8012F0B0[i].reserve_02 = 0;
        if (sf_iweap_info_8010C384[i].name_00 != 0 && sf_iweap_info_8010C384[i].name_00[0] != 0 &&
            sf_iweap_EGSHogGetBlockByName(sf_iweap_permhog_801169C8, sf_iweap_info_8010C384[i].name_00, &model) == 0) {
            sf_iweap_info_8010C384[i].master_04 = sf_iweap_EGSAnimCreateMasterAnim(model, 0x04010000);
            sf_iweap_strcpy(name, sf_iweap_info_8010C384[i].name_00);
            name[0] = 'X';
            if (sf_iweap_EGSHogGetBlockByName(sf_iweap_permhog_801169C8, name, &model) == 0) {
                sf_iweap_info_8010C384[i].master_04->drop_24 = model;
            }
        } else {
            sf_iweap_info_8010C384[i].master_04 = 0;
        }
    }
    sf_iweap_LevelGetModel(sf_iweap_vest_8014C488, &model);
    if (model == 0) {
        sf_iweap_EGSDebugAssert(1, 0, sf_iweap_file_8014C284, SF_INIT_LINE_WEAPON_A);
    }
    sf_iweap_vestanim_801168E0 = sf_iweap_EGSAnimCreateMasterAnim(model, 0x04010000);
    sf_iweap_LevelGetModel(sf_iweap_xest_8014C494, &model);
    if (model == 0) {
        sf_iweap_EGSDebugAssert(1, 0, sf_iweap_file_8014C284, SF_INIT_LINE_WEAPON_B);
    }
    sf_iweap_vestanim_801168E0->drop_24 = model;
    for (i = 0; i <= 30; i++) {
        if (model != 0) {
            sf_iweap_EGSAnimSimpleCreate(model, 0, 0x04010000, &sf_iweap_anims_80127CE8[i]);
            sf_iweap_anims_80127CE8[i]->unk_18 = 0;
            sf_iweap_anims_80127CE8[i]->rate_09 = 0x11;
        }
        sf_iweap_drops_8012B828[i] = -1;
    }
    sf_iweap_taser_801169A0 = -1;
    sf_iweap_ready_80116A74 = 1;
}

/* INIT 0x801537AC; authored name (prototype main game.c func_80016764, moved into INIT); level-start player setup: fresh, continue or carried-over loadout (15-entry jump table 0x8014C4A0 in D_INIT_8014C4A0). */
void InitLevelPlayerSetup(void)
{
    extern uint8 sf_iplay_reload_80116AF0;
    extern uint8 sf_iplay_continue_801163B1;
    extern sint16 sf_iplay_level_80130C88;
    extern void sf_iplay_GameSysJoystickInit(void);
    extern void sf_iplay_func_80153578(void);
    extern uint8 sf_iplay_SaveIsPlayerVirginal(void);
    extern void sf_iplay_SaveObjectivesNTimersClear(void);
    extern void sf_iplay_PlayerReinit(void);
    extern void sf_iplay_SaveRestoreContinue(void);
    extern void sf_iplay_SavePlayerRestore(void);
    extern void sf_iplay_SysPostMessage(sint32 kind, sint32 type, sint32 from, sint32 to, sint32 a, sint32 b, sint32 c, sint32 d);

    sf_iplay_GameSysJoystickInit();
    sf_iplay_func_80153578();
    if (sf_iplay_SaveIsPlayerVirginal() || sf_iplay_reload_80116AF0 == 1) {
        sf_iplay_SaveObjectivesNTimersClear();
        sf_iplay_PlayerReinit();
    } else if (sf_iplay_continue_801163B1) {
        sf_iplay_SaveRestoreContinue();
    } else {
        sf_iplay_SaveObjectivesNTimersClear();
        switch (sf_iplay_level_80130C88) {
        case 0:
        case 5:
        case 7:
        case 11:
        case 14:
            sf_iplay_PlayerReinit();
            break;
        default:
            sf_iplay_SavePlayerRestore();
            break;
        }
    }
    sf_iplay_SysPostMessage(0x11, 0, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}

/* INIT 0x801539A0; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides) (prototype main player.c; retail moved it into INIT and copies the level file pointers instead of strcpy). */
void LoadPlayerAnimations(uint8 gabe)
{
    struct SfIaSysInfo { sint16 level_00; uint8 opaque02[30]; };
    extern char *sf_ianim_gabe_files_8010AA64[];
    extern char *sf_ianim_addl_files_8010ACC0[][8];
    extern uint8 sf_ianim_anims_80127DC0[];
    extern struct SfIaSysInfo sf_ianim_sysinfo_80130C88;
    extern char *sf_ianim_level_files_8013C6B0[8];
    extern void sf_ianim_LevelLoadHMD(char **files, void *anims, sint32 from_level_hog);
    sint32 i;
    char *file;

    if (gabe) {
        sf_ianim_LevelLoadHMD(sf_ianim_gabe_files_8010AA64, sf_ianim_anims_80127DC0, 0);
    } else {
        for (i = 0; i < 8; i++) {
            file = sf_ianim_addl_files_8010ACC0[sf_ianim_sysinfo_80130C88.level_00][i];
            if (file == 0) {
                sf_ianim_level_files_8013C6B0[i] = 0;
            } else {
                sf_ianim_level_files_8013C6B0[i] = file;
            }
        }
        sf_ianim_LevelLoadHMD(sf_ianim_level_files_8013C6B0, sf_ianim_anims_80127DC0, 150);
    }
}

/* INIT 0x8014FA84; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); interactive object init (teleport camera, path, per-type box/target/health setup). */
void INTERACTObjInit(void *object, sint32 type)
{
    struct SfIiBox { uint8 opaque00[40]; uint32 flags_28; };
    struct SfIiAnim { uint8 opaque00[8]; uint8 flags_08; uint8 rate_09; uint8 flags_0a; uint8 opaque0b[5]; struct SfIiBox *box_10; uint16 flags_14; uint8 opaque16[2]; sint32 unk_18; };
    struct SfIiHealth { uint8 opaque00[6]; sint16 armor_06; sint16 health_08; };
    struct SfIiRt { uint8 flags0_00; uint8 flags1_01; sint16 id_02; uint8 opaque04[4]; struct SfIiAnim *anim_08; void *move_0c; uint8 opaque10[8];
        struct SfIiHealth *health_18; uint8 opaque1c[6]; uint8 unk_22; };
    extern uint8 sf_iinter_target_8012C8B0[];
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    extern void UseObjectTeleportCameraSetup(void *rt);
    extern void InitAttachObjectPath(void *rt, sint32 mode);
    extern void ObjectRaiseTopOfBoxIfTooShort(void *rt, sint32 h);
    extern void ObjectMakeMaximumBox(void *rt, sint32 w, sint32 h, sint32 d);
    extern void sf_iinter_TargetInitGobj(struct SfIiRt *rt, void *target, sint32 a, sint32 b);
#define rt ((struct SfIiRt *)object)

    rt->unk_22 = 0;
    LevelCreateGOBJ(rt->id_02, 0);
    UseObjectTeleportCameraSetup(rt);
    InitAttachObjectPath(rt, 1);
    rt->flags0_00 &= 0x87;
    switch (type) {
    case 0x57:
        ObjectRaiseTopOfBoxIfTooShort(rt, 0x30);
        rt->anim_08->unk_18 = 0;
        rt->anim_08->rate_09 = 0x10;
        {
            struct SfIiHealth *h = rt->health_18;

            h->armor_06 = 0x7FFF;
            h->health_08 = 0x7FFF;
        }
        break;
    default:
        rt->anim_08->rate_09 = 0x40;
        {
            struct SfIiHealth *h = rt->health_18;

            h->armor_06 = 0x7FFF;
            h->health_08 = 0x7FFF;
        }
        break;
    case 0x58:
        rt->anim_08->flags_08 |= 8;
        sf_iinter_TargetInitGobj(rt, sf_iinter_target_8012C8B0, 0, 0);
        break;
    case 0x64:
        sf_iinter_TargetInitGobj(rt, sf_iinter_target_8012C8B0, 0, 0);
        if (rt->move_0c != 0) {
            rt->anim_08->flags_0a |= 0x20;
            rt->anim_08->box_10->flags_28 |= 0x8000;
            rt->flags0_00 |= 0x10;
        } else {
            rt->anim_08->flags_08 |= 8;
        }
        break;
    case 0x6C:
        ObjectMakeMaximumBox(rt, 386, 3783, 389);
        sf_iinter_TargetInitGobj(rt, sf_iinter_target_8012C8B0, 0, 0);
        rt->anim_08->flags_0a |= 0x20;
        rt->anim_08->box_10->flags_28 |= 0x8000;
        rt->anim_08->flags_14 |= 0x1000;
        break;
    }
#undef rt
}

/* INIT 0x8014F04C; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); door object init. FORCED (shaping_local): see the comment in the body. */
void DOORObjInit(void *object_rt, sint32 type)
{
    struct SfMoBox { uint8 opaque00[40]; uint32 flags_28; };
    struct SfMoAnim { uint8 opaque00[8]; uint8 byte_08; uint8 byte_09; uint8 byte_0a; uint8 byte_0b; uint8 opaque0c[4]; struct SfMoBox *box_10; };
    struct SfMoRuntime { uint8 flags_00; uint8 flags_01; sint16 id_02; sint32 word_04; struct SfMoAnim *anim_08; sint32 *move_0c; uint8 opaque10[16];
        uint8 flags_20; uint8 byte_21; uint8 state_22; uint8 flags_23; };
    extern uint8 sf_init_target_8012C8B0;
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    extern void sf_init_PathSetupEX(void *object, sint32 mode);
    extern void MovementGobjInit(void *object, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void CollisionGobjBasicInit(void *object, sint32 move, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void TargetInitGobj(void *object, void *target, sint32 a, sint32 b);
    extern uint8 sf_init_IsWideDoor(void *object);
    extern void InitFindLinkedCamera(void *object);
#define rt ((struct SfMoRuntime *)object_rt)
    sint32 hi;

    rt->state_22 = 9;
    LevelCreateGOBJ(rt->id_02, 0);
    rt->anim_08->byte_09 = 0x40;
    sf_init_PathSetupEX(rt, 1);
    if (rt->move_0c != 0) {
        PathSetPositionToPoint(rt, 0);
        rt->flags_00 |= 0x40;
    } else {
        rt->flags_00 &= ~0x40;
    }
    {
        uint8 a = rt->flags_01 & 0xF8;

        rt->flags_00 &= 0xD4;
        rt->flags_01 = a;
    }
    if (type != 0xA && type != 0x60 && type != 0x61 && type != 0x54) {
        rt->flags_00 &= ~0x10;
    } else {
        rt->flags_00 |= 0x10;
    }
    if (type != 0x49 && type != 0x60 && type != 0x3B && type != 0x76 && type != 0x54 && type != 0x3E) {
        rt->flags_20 |= 0x80;
        rt->flags_01 &= 0x7F;
        if (type == 0x7E) {
            rt->flags_00 |= 5;
            rt->anim_08->byte_08 |= 8;
        }
    } else {
        rt->flags_01 |= 0x80;
        if (type == 0x3E) {
            rt->flags_00 &= ~4;
            /* FORCED: shaping_local b routes the flags1 update through a temporary so the scheduler issues its load before the flags0 load like retail; best natural 186/190 (the two flag-byte loads swapped). */
            {
                uint8 b = rt->flags_01 & 0xF8;

                rt->flags_01 = b;
            }
            MovementGobjInit(rt, 0, 0, 0, 0);
            PhysicsGobjBasicInit((const SfPhysicsGobj *)rt, 0x2000, 1);
            CollisionGobjBasicInit(rt, rt->move_0c[1], 0x666, 0x800, 1, 0xC00);
        }
    }
    if (type == 0x71 || type == 0x76) {
        TargetInitGobj(rt, &sf_init_target_8012C8B0, 0, 0);
        rt->flags_20 |= 0x10;
    }
    rt->anim_08->byte_0a |= 0x20;
    rt->anim_08->box_10->flags_28 |= 0x8000;
    rt->flags_01 &= 0x80;
    hi = rt->flags_01;
    if (type != 0x3B && type != 7) {
        rt->flags_01 = sf_init_IsWideDoor(rt) ? hi | 0xF : hi | 6;
    } else {
        rt->flags_01 = hi;
    }
    rt->word_04 = -1;
    if (type != 0x3E) {
        InitFindLinkedCamera(rt);
    }
    if ((*(uint32 *)rt & 0x8040) == 0x40) {
        rt->flags_00 |= 0x80;
        rt->anim_08->byte_0b |= 8;
    }
#undef rt
}

/* INIT 0x80150C64; prototype SIPHON.MAP name (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides); target object init. FORCED (shaping_local): see the comment in the body. */
void TGTObjInit(void *object, sint32 type)
{
    struct SfItBox { uint8 opaque00[40]; uint32 flags_28; };
    struct SfItAnim { uint8 flags_00[8]; uint8 flags_08; uint8 rate_09; uint8 flags_0a; uint8 opaque0b[5]; struct SfItBox *box_10; uint8 opaque14[4]; sint32 unk_18; };
    struct SfItMove { uint8 opaque00[4]; sint32 y_04; };
    struct SfItRt { uint8 flags0_00; uint8 flags1_01; sint16 id_02; sint32 unk_04; struct SfItAnim *anim_08; struct SfItMove *move_0c; void *cas_10;
        uint8 opaque14[12]; uint8 flags20_20; uint8 unk_21; uint8 unk_22; };
    extern uint8 sf_itgt_target_8012C8B0[];
    extern void LevelCreateGOBJ(sint16 id, sint32 hmd);
    extern void sf_itgt_TargetInitGobj(struct SfItRt *rt, void *target, sint32 a, sint32 b);
    extern void ObjectMakeMinimumBox(void *rt, sint32 w, sint32 h, sint32 d);
    extern void sf_itgt_MovementGobjInit(struct SfItRt *rt, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_itgt_PhysicsGobjBasicInit(struct SfItRt *rt, sint32 a, sint32 b);
    extern void sf_itgt_CollisionGobjBasicInit(struct SfItRt *rt, sint32 y, sint32 a, sint32 b, sint32 c, sint32 d);
#define rt ((struct SfItRt *)object)

    LevelCreateGOBJ(rt->id_02, 0);
    rt->unk_22 = 3;
    sf_itgt_TargetInitGobj(rt, sf_itgt_target_8012C8B0, 0, 0);
    rt->cas_10 = 0;
    rt->flags0_00 &= 0x37;
    ObjectMakeMinimumBox(rt, 0x10, 0x10, 0x10);
    switch (type) {
    case 0x67:
        rt->anim_08->flags_08 |= 8;
        break;
    case 0x3D:
    case 0x66:
        sf_itgt_MovementGobjInit(rt, 0, 0, 0, 0);
        sf_itgt_PhysicsGobjBasicInit(rt, 0x3000, 1);
        sf_itgt_CollisionGobjBasicInit(rt, rt->move_0c->y_04, 0x666, 0x1000, 0x800, 0);
        rt->anim_08->rate_09 = 0x40;
        rt->flags20_20 |= 0x80;
        break;
    case 0x2C:
        rt->unk_21 = 0x8C;
        rt->unk_04 = 0;
        /* FORCED: shaping_local t1 computes the new flags1 byte before the flags0 update so its load is scheduled first like retail; best natural 131/142 (flag-byte load order and anim pointer hoist). */
        {
            uint8 t1 = rt->flags1_01 & 0x80;

            rt->flags0_00 &= ~0x22;
            rt->flags1_01 = t1;
        }
        rt->anim_08->unk_18 = 0;
        rt->anim_08->rate_09 = 0x18;
        rt->anim_08->flags_0a |= 0x20;
        rt->anim_08->box_10->flags_28 |= 0x8000;
        sf_itgt_MovementGobjInit(rt, 0, 0, 0, 0);
        sf_itgt_PhysicsGobjBasicInit(rt, 0x10000, 1);
        sf_itgt_CollisionGobjBasicInit(rt, rt->move_0c->y_04, 0x666, 0x800, -1, 0xC00);
        rt->flags20_20 |= 0x80;
        break;
    case 0x38:
        rt->unk_04 = 0;
        rt->unk_21 = 0x8C;
        rt->anim_08->flags_08 |= 8;
        rt->flags20_20 |= 0x80;
        break;
    case 0x44:
        rt->anim_08->rate_09 = 0x40;
        rt->flags20_20 |= 0x20;
        break;
    case 0x42:
        rt->anim_08->rate_09 = 0x40;
        break;
    case 0x21:
    default:
        rt->anim_08->rate_09 = 0x40;
        rt->flags20_20 |= 0x80;
        break;
    }
#undef rt
}

/* INIT 0x80152D6C; prototype SIPHON.MAP name InitStreaming (prototype main terrain.c; retail moved it into INIT) (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Clears the texture page map and fills both VRAM hog banks' page table (sector positions) for the level. */
void InitStreaming(void)
{
    struct SfIsVram { uint32 unk_00; uint8 pos[4]; uint8 opaque08; uint8 page; uint8 page2; uint8 opaque0b[5]; };
    extern uint8 gTexturePageMap[64];
    extern char sf_istream_name_8012FF68[];
    extern char sf_istream_format_8014C45C[];
    extern char *gLevelNames[];
    extern sint16 sf_istream_level_80130C88;
    extern char sf_istream_bank0_8014C0A8[];
    extern char sf_istream_bank1_8014C470[];
    extern char sf_istream_file_8014C284[];
    extern uint16 gVramHogCount;
    extern struct SfIsVram gVRAMMap[2][33];
    extern void sf_istream_InitStreamRequests(void);
    extern sint32 sf_istream_sprintf(char *out, char *format, ...);
    extern sint32 sf_istream_EGSFileSearchCD(uint8 *pos, char *name);
    extern void sf_istream_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    extern sint32 sf_istream_CdPosToInt(sint32 pos);
    extern void sf_istream_CdIntToPos(sint32 sector, uint8 *pos);
#if (SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)) && !defined(SF_VERSION_PAL_E)
    uint8 pos[0x18];
#else
    uint8 pos[0x50];
#endif
    uint8 *map;
    sint32 file;
    sint32 sector;
    sint32 bank;
    sint32 i;
    struct SfIsVram *entry;

    sf_istream_InitStreamRequests();
    for (bank = 0, map = gTexturePageMap; bank < 2; bank++) {
        for (i = 31; i >= 0; i--) {
            (map + bank * 32)[i] = 0;
        }
        sf_istream_sprintf(sf_istream_name_8012FF68, sf_istream_format_8014C45C, gLevelNames[sf_istream_level_80130C88],
                           bank ? sf_istream_bank1_8014C470 : sf_istream_bank0_8014C0A8);
        file = sf_istream_EGSFileSearchCD(pos, sf_istream_name_8012FF68);
        if (bank == 0) {
            if (file == 0) {
                sf_istream_EGSDebugAssert(1, 0, sf_istream_file_8014C284, SF_INIT_LINE_STREAMING);
            }
        }
        if (file != 0) {
            gVramHogCount++;
            sector = sf_istream_CdPosToInt(file) + 1;
            for (i = 0; i < 33; i++, sector += 0x10) {
                entry = &gVRAMMap[bank][i];
                entry->unk_00 = 0;
                sf_istream_CdIntToPos(sector, entry->pos);
                entry->page = i;
                entry->page2 = i;
            }
        }
    }
}

/* INIT 0x8015421C; prototype SIPHON.MAP name GameCameraScrimInit (prototype main gamecam.c; retail moved it into INIT and creates the scrim through GameCameraCreateScrimAnim) (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Scrim model setup and the 13 VRAM move primitives of the level's PMI rectangles. */
void GameCameraScrimInit(void)
{
    struct SfIsRect { sint16 x; sint16 y; sint16 w; sint16 h; };
    struct SfIsPmi { sint32 unk_00; sint32 unk_04; uint8 move[24]; };
    struct SfIsLev { uint8 opaque00[84]; sint16 src_x; sint16 src_y; sint16 dst_x; sint16 dst_y; };
    extern char sf_iscrim_name_8014C4F4[];
    extern struct SfIsLev *gLevData;
    extern struct SfIsRect sf_iscrim_rects_8012F950[13];
    extern struct SfIsPmi sf_iscrim_pmi_80130D38[13];
    extern void sf_iscrim_LevelGetModel(char *name, sint16 **model);
    extern void sf_iscrim_GameCameraCreateScrimAnim(sint16 *model);
    extern void sf_iscrim_GameCameraSetScrimFlag(sint32 flag);
    extern void sf_iscrim_GameCameraSetScrimFR(sint32 on);
    extern void sf_iscrim_SetDrawMove(void *move, struct SfIsRect *rect, sint32 x, sint32 y);
    sint16 *model;
    sint32 i;
    struct SfIsPmi *pmi;
    sint32 flag;

    sf_iscrim_LevelGetModel(sf_iscrim_name_8014C4F4, &model);
    if (model != 0) {
        sf_iscrim_GameCameraCreateScrimAnim(model);
        flag = 1;
    } else {
        flag = -1;
    }
    sf_iscrim_GameCameraSetScrimFlag(flag);
    if (gLevData->src_x != 0) {
        struct SfIsRect src;
        struct SfIsRect dst;

        src.x = gLevData->src_x;
        src.y = gLevData->src_y;
        dst.x = gLevData->dst_x;
        dst.y = gLevData->dst_y;
        sf_iscrim_rects_8012F950[0].x = src.x;
        sf_iscrim_rects_8012F950[0].y = src.y;
        sf_iscrim_rects_8012F950[0].w = 1;
        sf_iscrim_rects_8012F950[0].h = 0x40;
        sf_iscrim_rects_8012F950[1].x = src.x + 0x3F;
        sf_iscrim_rects_8012F950[1].y = src.y + 0x40;
        sf_iscrim_rects_8012F950[1].w = 1;
        sf_iscrim_rects_8012F950[1].h = 0x40;
        sf_iscrim_rects_8012F950[2].x = src.x;
        sf_iscrim_rects_8012F950[2].y = src.y + 0x40;
        sf_iscrim_rects_8012F950[2].w = 1;
        sf_iscrim_rects_8012F950[2].h = 0x40;
        sf_iscrim_rects_8012F950[3].x = src.x;
        sf_iscrim_rects_8012F950[3].y = src.y + 0x80;
        sf_iscrim_rects_8012F950[3].w = 1;
        sf_iscrim_rects_8012F950[3].h = 0x40;
        sf_iscrim_rects_8012F950[4].x = src.x + 0x3F;
        sf_iscrim_rects_8012F950[4].y = src.y + 0xC0;
        sf_iscrim_rects_8012F950[4].w = 1;
        sf_iscrim_rects_8012F950[4].h = 0x40;
        sf_iscrim_rects_8012F950[5].x = src.x;
        sf_iscrim_rects_8012F950[5].y = src.y + 0xC0;
        sf_iscrim_rects_8012F950[5].w = 1;
        sf_iscrim_rects_8012F950[5].h = 0x40;
        for (i = 0; i < 6; i++) {
            sf_iscrim_SetDrawMove(sf_iscrim_pmi_80130D38[i].move, &sf_iscrim_rects_8012F950[i], dst.x + i, dst.y);
            pmi = &sf_iscrim_pmi_80130D38[i];
            pmi->unk_04 = 1;
            pmi->unk_00 = 0;
        }
        sf_iscrim_rects_8012F950[6].x = src.x + 1;
        sf_iscrim_rects_8012F950[6].y = src.y;
        sf_iscrim_rects_8012F950[6].w = 0x3F;
        sf_iscrim_rects_8012F950[6].h = 0x100;
        sf_iscrim_SetDrawMove(sf_iscrim_pmi_80130D38[6].move, &sf_iscrim_rects_8012F950[6], src.x, src.y);
        sf_iscrim_pmi_80130D38[6].unk_04 = 1;
        sf_iscrim_pmi_80130D38[6].unk_00 = 0;
        for (i = 7; i < 13; i++) {
            sf_iscrim_rects_8012F950[i].x = dst.x - (7 - i);
            sf_iscrim_rects_8012F950[i].y = dst.y;
            sf_iscrim_rects_8012F950[i].w = 1;
            sf_iscrim_rects_8012F950[i].h = 0x40;
        }
        sf_iscrim_SetDrawMove(sf_iscrim_pmi_80130D38[7].move, &sf_iscrim_rects_8012F950[7], src.x + 0x3F, src.y + 0x40);
        sf_iscrim_pmi_80130D38[7].unk_04 = 1;
        sf_iscrim_pmi_80130D38[7].unk_00 = 0;
        sf_iscrim_SetDrawMove(sf_iscrim_pmi_80130D38[8].move, &sf_iscrim_rects_8012F950[8], src.x + 0x3E, src.y + 0x40);
        sf_iscrim_pmi_80130D38[8].unk_04 = 1;
        sf_iscrim_pmi_80130D38[8].unk_00 = 0;
        sf_iscrim_SetDrawMove(sf_iscrim_pmi_80130D38[9].move, &sf_iscrim_rects_8012F950[9], src.x + 0x3F, src.y);
        sf_iscrim_pmi_80130D38[9].unk_04 = 1;
        sf_iscrim_pmi_80130D38[9].unk_00 = 0;
        sf_iscrim_SetDrawMove(sf_iscrim_pmi_80130D38[10].move, &sf_iscrim_rects_8012F950[10], src.x + 0x3F, src.y + 0xC0);
        sf_iscrim_pmi_80130D38[10].unk_04 = 1;
        sf_iscrim_pmi_80130D38[10].unk_00 = 0;
        sf_iscrim_SetDrawMove(sf_iscrim_pmi_80130D38[11].move, &sf_iscrim_rects_8012F950[11], src.x + 0x3E, src.y + 0xC0);
        sf_iscrim_pmi_80130D38[11].unk_04 = 1;
        sf_iscrim_pmi_80130D38[11].unk_00 = 0;
        sf_iscrim_SetDrawMove(sf_iscrim_pmi_80130D38[12].move, &sf_iscrim_rects_8012F950[12], src.x + 0x3F, src.y + 0x80);
        sf_iscrim_pmi_80130D38[12].unk_04 = 1;
        sf_iscrim_pmi_80130D38[12].unk_00 = 0;
        sf_iscrim_GameCameraSetScrimFR(0);
        return;
    }
    sf_iscrim_GameCameraSetScrimFR(0);
}

/* INIT 0x8014D3A8; prototype SIPHON.MAP name LevelLoadCallback (prototype init/init.c) (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Periodic callback while the level loads: ticks, text update, the interface animation and the display sort on the scratchpad stack, and the mode-six loading lines percentage. ORIGINAL INLINE ASM (orchestrator ruling 2026-12-13): the two scratchpad stack switches (retail 0x8014D40C-0x8014D42C and 0x8014D4B4-0x8014D4DC: lui at,0x1F80; sw sp,0(at); lui sp,0x1F80; ori sp,sp,0x3E0 ... lui sp,0x1F80; lw sp,0(sp)) cannot be produced by C and are written as inline asm (SPAD_ENTER/SPAD_LEAVE); everything else is C. Evidence: C cannot move $sp (the asm macro names follow the UnfilteredSyphon reconstruction header include/scratch.h, which is not prototype source). The percentage division carries the div traps (reviewed --expand-div flag). */
void LevelLoadCallback(void)
{
    extern sint32 sf_llcb_busy_801546F8;
#if (SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)) && !defined(SF_VERSION_PAL_E)
    /* FORCED: volatile - the original reads the counter again at every use, also right after storing it. */
    extern volatile sint32 sf_llcb_ticks_801546A0;
#else
    extern sint32 sf_llcb_ticks_801546A0;
#endif
    extern sint32 sf_llcb_gSystemTick;
    extern sint32 sf_llcb_mode_80116984;
    extern sint16 sf_llcb_level_80130C88;
    extern uint32 sf_llcb_counts_801546A4[20];
    extern void sf_llcb_TextUpdate(void);
    extern void sf_llcb_InterfaceAnimate(void);
    extern void sf_llcb_InitUpdateModeSixLines(sint32 percent);
    extern void sf_llcb_EGSDisplaySort(sint32 a, sint32 b);
/* ORIGINAL INLINE ASM: the original switches to the scratchpad stack (0x1F8003E0, real $sp saved at 0x1F800000) around these calls. */
#define SPAD_ENTER() __asm__(".set noat\n\tlui $1, 0x1F80\n\tsw $29, 0($1)\n\t.set at\n\tlui $29, 0x1F80\n\tori $29, $29, 0x3E0")
#define SPAD_LEAVE() __asm__("lui $29, 0x1F80\n\tlw $29, 0($29)")
    sint32 percent;
    uint32 count;

    if (sf_llcb_busy_801546F8 == 0) {
        sf_llcb_busy_801546F8 = 1;
#if (!SF_PAL_VIDEO && !defined(SF_VERSION_NTSC_J)) || defined(SF_VERSION_PAL_E)
        sf_llcb_ticks_801546A0++;
#endif
        sf_llcb_gSystemTick++;
#if (!SF_PAL_VIDEO && !defined(SF_VERSION_NTSC_J)) || defined(SF_VERSION_PAL_E)
        sf_llcb_TextUpdate();
#endif
        if (sf_llcb_mode_80116984 == 9) {
            SPAD_ENTER();
            sf_llcb_InterfaceAnimate();
            SPAD_LEAVE();
        }
#if defined(SF_VERSION_NTSC_J) /* no progress while the picture page animates */
        else {
#endif
#if (SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)) && !defined(SF_VERSION_PAL_E)
        sf_llcb_ticks_801546A0++;
        sf_llcb_TextUpdate();
#endif
        count = sf_llcb_counts_801546A4[sf_llcb_level_80130C88];
        if (sf_llcb_ticks_801546A0 <= count + 1) {
            percent = sf_llcb_ticks_801546A0 * 100 / (sint32)count;
            if (percent <= 100) {
                sf_llcb_InitUpdateModeSixLines(percent);
            }
#if defined(SF_VERSION_NTSC_J)
        }
#endif
#if (SF_PAL_VIDEO || defined(SF_VERSION_NTSC_J)) && !defined(SF_VERSION_PAL_E)
        }
        if (sf_llcb_ticks_801546A0 <= sf_llcb_counts_801546A4[sf_llcb_level_80130C88] + 1) {
#endif
            SPAD_ENTER();
            sf_llcb_EGSDisplaySort(1, 0x7FFFFFFF);
            SPAD_LEAVE();
        }
        sf_llcb_busy_801546F8 = 0;
    }
#undef SPAD_ENTER
#undef SPAD_LEAVE
}

/* INIT 0x80152EEC; prototype SIPHON.MAP name SetupTerrain (prototype main terrain.c; retail moved it into INIT) (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Builds the sector map from the level's WLDEMD.HOG directory, the terrain sector animations, the stream cache blocks and (when preloading) the preloaded cache blocks. Retail marks big sectors from the level data's 16-entry list at +0x78 instead of the prototype's 'O' name prefix. The block count division carries the divide-by-zero traps (reviewed --expand-div flag). */
void SetupTerrain(sint32 sectorsPerBlock, uint8 preload)
{
    struct SfTeFile { uint8 pos[4]; uint32 size; char name[16]; };
    struct SfTeDir { sint32 unk0; sint32 numBlocks; sint32 offsetTable; sint32 names; sint32 dataStart; };
    struct SfTeMap { char *name; uint8 pos[4]; uint8 numParts; uint8 id; uint8 originalId; uint8 pad0B; sint16 size; sint16 pad0E; };
    struct SfTeModel { uint8 pad00[32]; sint32 data; uint8 pad24[4]; sint32 flags; };
    struct SfTeAnim { uint8 pad00[16]; struct SfTeModel *model; };
    struct SfTeSector { struct SfTeAnim *anim; sint32 parts[14]; };
    struct SfTeCache { sint32 data; struct SfTeAnim *owner; struct SfTeMap *map; sint32 sector; sint32 state; };
    struct SfTeHeader { uint8 pad00[8]; sint32 cacheOffset; uint8 pad0C[36]; sint32 base; uint32 preloadCount; uint8 preload[4]; };
    struct SfTeLev { uint8 pad00[120]; uint8 big[24]; uint8 neighbors[1][15]; };
    struct SfTeReq { uint8 pad00[24]; sint32 tag; uint8 pad1C[12]; };
    extern sint16 sf_iterr_level_80130C88;
    extern sint32 sf_iterr_activation_80116B54;
    extern struct SfTeLev *sf_iterr_gLevData;
    extern sint32 sf_iterr_perblock_8011696C;
    extern char sf_iterr_filename_80128DF8[];
    extern char sf_iterr_fmt_8014C474[];
    extern char *sf_iterr_gLevelNames[20];
    extern char sf_iterr_file_8014C284[];
    extern struct SfTeDir *sf_iterr_dir_80116A44;
    extern struct SfTeMap *sf_iterr_map_80116BA4;
    extern struct SfTeSector *sf_iterr_sector_80116994;
    extern sint32 sf_iterr_count_801169B0;
    extern uint8 sf_iterr_identity_8010E1EC[];
    extern sint32 sf_iterr_blocks_80116950, sf_iterr_free_80116A50, sf_iterr_inactive_801169E4;
    extern struct SfTeCache *sf_iterr_cache_80116A8C;
    extern struct SfTeHeader *sf_iterr_header_80116B94;
    extern sint32 sf_iterr_gcache_8011693C;
    extern sint32 sf_iterr_sprintf(char *out, char *fmt, ...);
    extern struct SfTeFile *sf_iterr_EGSFileSearchCD(struct SfTeFile *file, char *name);
    extern void sf_iterr_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    extern sint32 sf_iterr_CdPosToInt(struct SfTeFile *pos);
    extern sint32 sf_iterr_EGSHogOpenDirectoryOnly(char *path, sint32 unused, struct SfTeDir **out);
    extern void *sf_iterr_EGSMemMalloc(sint32 size);
    extern void sf_iterr_CdIntToPos(sint32 sector, uint8 *pos);
    extern sint32 sf_iterr_strlen(char *s);
    extern char *sf_iterr_strchr(char *s, sint32 c);
    extern void sf_iterr_EGSAnimSimpleCreate(sint32 model, void *frame, sint32 flags, struct SfTeAnim **out);
    extern void sf_iterr_TerrainStreamCallback(struct SfTeReq *req);
    extern void sf_iterr_SysLoadTextureCacheOverlay(sint32 a, sint32 b);
    struct SfTeFile file;
    struct SfTeDir *dir = 0;
    struct SfTeDir *hdr;
    sint32 base;
    sint32 maxBlocks = 0;
    struct SfTeFile *found;
    uint8 *list;
    uint8 big;
    char *names;
    sint32 *offsets;
    sint32 count;
    struct SfTeMap *map;
    sint32 i;
    sint32 end;
    sint32 start;
    sint32 size;
    uint8 c;
    char *dot;
    struct SfTeModel *model;
    sint32 j;
    sint16 blocks;
    uint8 *neighbor;
    sint32 cache;
    struct SfTeCache *entry;
    uint8 sector;
    uint8 last;
    sint32 part;
    struct SfTeHeader *lh;
    uint8 *ids;

    sf_iterr_perblock_8011696C = sectorsPerBlock;
    sf_iterr_activation_80116B54 = 5;
    list = sf_iterr_gLevData->big;
    sf_iterr_sprintf(sf_iterr_filename_80128DF8, sf_iterr_fmt_8014C474, sf_iterr_gLevelNames[sf_iterr_level_80130C88]);
    found = sf_iterr_EGSFileSearchCD(&file, sf_iterr_filename_80128DF8);
    if (found == 0) {
        sf_iterr_EGSDebugAssert(1, 0, sf_iterr_file_8014C284, SF_INIT_LINE_TERRAIN_A);
    }
    base = sf_iterr_CdPosToInt(found);
    if (sf_iterr_EGSHogOpenDirectoryOnly(sf_iterr_filename_80128DF8, 0, &dir) != 0) {
        sf_iterr_EGSDebugAssert(1, 0, sf_iterr_file_8014C284, SF_INIT_LINE_TERRAIN_B);
    }
    sf_iterr_dir_80116A44 = dir;
    hdr = sf_iterr_dir_80116A44;
    names = (char *)hdr + hdr->names;
    count = hdr->numBlocks;
    offsets = (sint32 *)((uint8 *)hdr + hdr->offsetTable);
    sf_iterr_map_80116BA4 = sf_iterr_EGSMemMalloc(count * sizeof(struct SfTeMap));
    sf_iterr_sector_80116994 = sf_iterr_EGSMemMalloc(count * sizeof(struct SfTeSector));
    sf_iterr_count_801169B0 = count;
    for (i = 0; i < count; i++) {
        map = &sf_iterr_map_80116BA4[i];
        big = 0;
        start = offsets[i];
        if (i == count - 1) {
            end = found->size - hdr->dataStart;
        } else {
            end = offsets[i + 1];
        }
        sf_iterr_CdIntToPos(base + ((uint32)(start + hdr->dataStart) >> 11), map->pos);
        size = start + 1;
        size = end - size;
        map->name = names;
        map->size = size;
        map->numParts = ((uint32)size / (sf_iterr_perblock_8011696C << 11) + 1) * sf_iterr_perblock_8011696C;
        map->id = i;
        map->originalId = i;
        c = names[0];
        {
            sint32 k;

            for (k = 0; k < 16; k++) {
                if (list[k] == 0xFF) {
                    break;
                }
                if (list[k] == i) {
                    big = 1;
                    break;
                }
            }
        }
        names += sf_iterr_strlen(names) + 1;
        dot = sf_iterr_strchr(map->name, '.');
        if (dot != 0) {
            *dot = 0;
        }
        sf_iterr_EGSAnimSimpleCreate(-1, sf_iterr_identity_8010E1EC, 0x1000000, &sf_iterr_sector_80116994[i].anim);
        if (big) {
            sf_iterr_sector_80116994[i].anim->model->flags |= 0x20000;
        }
        if (c == '8' || c == '9') {
            model = sf_iterr_sector_80116994[i].anim->model;
            if (c == '9') {
                model->flags |= 0x200000;
            } else {
                model->flags |= 0x100000;
            }
        }
    }
    for (i = 0; i < count; i++) {
        neighbor = sf_iterr_gLevData->neighbors[i];
        blocks = sf_iterr_map_80116BA4[i].numParts / sf_iterr_perblock_8011696C;
        for (j = 0; *neighbor != 0xFF && j < 14; j++, neighbor++) {
            if (*neighbor != 0xFE) {
                struct SfTeMap *m = &sf_iterr_map_80116BA4[*neighbor];

                blocks += m->numParts / sf_iterr_perblock_8011696C;
            }
        }
        if (maxBlocks < blocks) {
            maxBlocks = blocks;
        }
    }
    sf_iterr_blocks_80116950 = maxBlocks;
    sf_iterr_free_80116A50 = maxBlocks;
    sf_iterr_inactive_801169E4 = maxBlocks;
    sf_iterr_cache_80116A8C = sf_iterr_EGSMemMalloc(maxBlocks * sizeof(struct SfTeCache));
    sf_iterr_gcache_8011693C = sf_iterr_header_80116B94->base + sf_iterr_header_80116B94->cacheOffset;
    cache = sf_iterr_gcache_8011693C;
    for (i = 0; i < maxBlocks; i++) {
        sf_iterr_cache_80116A8C[i].data = cache;
        sf_iterr_cache_80116A8C[i].owner = 0;
        sf_iterr_cache_80116A8C[i].map = 0;
        sf_iterr_cache_80116A8C[i].sector = -1;
        sf_iterr_cache_80116A8C[i].state = 1;
        cache += sectorsPerBlock << 11;
    }
    if (preload) {
        struct SfTeReq req;

        last = 0xFE;
        part = 0;
        lh = sf_iterr_header_80116B94;
        ids = lh->preload;
        for (i = 0; i < lh->preloadCount; i++) {
            entry = &sf_iterr_cache_80116A8C[i];
            sector = ids[i];
            entry->sector = sector;
            entry->state = -1;
            entry->map = &sf_iterr_map_80116BA4[sector];
            sf_iterr_free_80116A50--;
            entry->owner = sf_iterr_sector_80116994[sector].anim;
            sf_iterr_inactive_801169E4--;
            if (sector != last) {
                if (last != 0xFE) {
                    req.tag = last;
                    sf_iterr_TerrainStreamCallback(&req);
                }
                part = 0;
                sf_iterr_sector_80116994[sector].anim->model->data = entry->data & 0x7FFFFFFF;
                last = sector;
            } else {
                part++;
            }
            sf_iterr_sector_80116994[sector].parts[part] = entry->data;
        }
        req.tag = last;
        sf_iterr_TerrainStreamCallback(&req);
    }
    sf_iterr_SysLoadTextureCacheOverlay(0, 0);
}

#if defined(SF_VERSION_NTSC_J)
/* INIT 0x8014DCB8 in Japan; authored name. Loads one picture per level and
 * splits it into two sprites. Other releases show the text briefing instead. */
void InitLoadLevelPicture(void)
{
    struct SfIpTexture { void *data; uint8 opaque04[12]; uint16 u_10; uint8 opaque12[30]; };
    struct SfIpSprite { uint8 opaque00[44]; };
    extern void sf_ipic_InterfaceSetMode(sint32 mode);
    extern sint32 sf_ipic_sprintf(char *out, char *format, ...);
    extern sint32 sf_ipic_EGSFileOpen(char *name, sint32 *file);
    extern sint32 sf_ipic_EGSFileRead(sint32 file, void *out, sint32 size, uint32 *got);
    extern sint32 sf_ipic_EGSFileClose(sint32 *file);
    extern void sf_ipic_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    extern void sf_ipic_EGSTextureCreate(struct SfIpTexture *texture);
    extern void sf_ipic_EGSTextureLoad(struct SfIpTexture *texture);
    extern void sf_ipic_EGSTextureCreateSprite(struct SfIpTexture *texture, struct SfIpSprite *sprite, sint32 x, sint32 y, sint32 w, sint32 h);
    extern sint16 sf_ipic_level_80130C88;
    extern char *sf_ipic_gLevelNames[20];
    extern char SfJpLevelPictureFormat[];
    extern char sf_ipic_file_8014C284[];
    extern uint8 SfJpLevelPictureData[0x5000];
    extern struct SfIpSprite SfJpLevelPicture[2];
    struct SfIpTexture texture;
    char name[40];
    sint32 file;
    uint32 got;

    sf_ipic_InterfaceSetMode(6);
    sf_ipic_sprintf(name, SfJpLevelPictureFormat, sf_ipic_gLevelNames[sf_ipic_level_80130C88]);
    if (sf_ipic_EGSFileOpen(name, &file) != 0) {
        sf_ipic_EGSDebugAssert(1, 0, sf_ipic_file_8014C284, 1003);
    }
    sf_ipic_EGSFileRead(file, SfJpLevelPictureData, sizeof(SfJpLevelPictureData), &got);
    if (got >= sizeof(SfJpLevelPictureData)) {
        sf_ipic_EGSDebugAssert(1, 0, sf_ipic_file_8014C284, 1005);
    }
    sf_ipic_EGSFileClose(&file);
    texture.data = SfJpLevelPictureData;
    sf_ipic_EGSTextureCreate(&texture);
    sf_ipic_EGSTextureLoad(&texture);
    sf_ipic_EGSTextureCreateSprite(&texture, &SfJpLevelPicture[0], 60, 33, 256, 0);
    texture.u_10 += 64;
    sf_ipic_EGSTextureCreateSprite(&texture, &SfJpLevelPicture[1], 316, 33, 8, 0);
}
#endif

/* INIT 0x8014E1B8; authored name (no prototype SIPHON.MAP entry; INIT's counterpart of the TITLE AnimateMemCardScreen frame, MrSapps/UnfilteredSyphon title.c used as orientation; retail decides). Builds (frame <= 0) and animates the level-load (mode six) frame: 17 outline polys with their edge lines, 43 grid lines and three accent lines; on = adds them progressively with frame (edges 11/15 stay hidden), off = removes the spare text window and deletes them. Calls InitUpdateModeSixLines(0) after building the polys. */
uint8 InitAnimateModeSixScreen(uint8 on, sint32 frame)
{
    struct SfM6Poly { void *next; sint32 type; uint8 opaque08[4]; sint32 rgbc; uint8 opaque10[20]; };
    struct SfM6Line { void *next; sint32 type; uint8 opaque08[4]; sint32 rgbc; uint8 opaque10[8]; };
#define SF_M6_XY(x, y) (((x) & 0xFFFF) | ((y) << 16))
#define SF_M6_COUNT(a) (sizeof(a) / sizeof((a)[0]))
    extern const sint32 sf_im6_points_8014C17C[18][2];
    extern struct SfM6Poly sf_im6_polys_801546FC[17];
    extern struct SfM6Line sf_im6_edges_80154960[17][2];
    extern struct SfM6Line sf_im6_lines_80154C90[43];
    extern struct SfM6Line sf_im6_extra_80155098[3];
    extern void *sf_im6_camera_80116964;
    extern uint8 sf_im6_window_80115F16;
    extern void sf_im6_EGSDisplayBuildPoly4F(void *poly, sint32 color, sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_im6_EGSDisplayBuildLineF(void *line, sint32 color, sint32 a, sint32 b);
    extern void sf_im6_InitUpdateModeSixLines(sint32 percent);
    extern void sf_im6_EGSDisplayAddPoly(void *camera, void *poly);
    extern void sf_im6_EGSDisplayDeletePoly(void *camera, void *poly);
    extern void sf_im6_TextRemoveWindowNow(sint32 window);
#if defined(SF_VERSION_NTSC_J)
    struct SfM6Sprite { uint8 opaque00[20]; uint8 r, g, b; uint8 opaque17[21]; };
    extern struct SfM6Sprite SfJpLevelPicture[2]; /* authored name */
    extern void sf_im6_EGSDisplayAddSprite(void *camera, struct SfM6Sprite *sprite);
    extern void sf_im6_EGSDisplayDeleteSprite(void *camera, struct SfM6Sprite *sprite);
    extern void *sf_im6_memset(void *out, sint32 value, uint32 n);
#endif
    sint32 i;
    sint32 x;
    sint16 y;
    struct SfM6Line *line;

#if defined(SF_VERSION_NTSC_J)
    if (frame <= 0) if (on) {
#else
    if (frame <= 0 && on) {
#endif
        const sint32 (*pt)[2] = sf_im6_points_8014C17C;
        struct SfM6Poly *poly = sf_im6_polys_801546FC;
        struct SfM6Line *edge = sf_im6_edges_80154960[0];

        line = sf_im6_lines_80154C90;
        for (i = 0; i < SF_M6_COUNT(sf_im6_polys_801546FC); i++, pt++) {
            sint32 nextOuter, nextInner;

            nextOuter = pt[1][0];
            nextInner = pt[1][1];
            sf_im6_EGSDisplayBuildPoly4F(poly, 0x5A281E, pt[0][0], pt[0][1], nextOuter, nextInner);
            poly->type = 2;
            poly++;
            poly->next = 0;
            sf_im6_EGSDisplayBuildLineF(edge, 0xB4645A, pt[0][0], nextOuter);
            edge->type = 1;
            edge++;
            edge->next = 0;
            sf_im6_EGSDisplayBuildLineF(edge, 0xB4645A, pt[0][1], nextInner);
            edge->type = 1;
            edge++;
            edge->next = 0;
        }
        sf_im6_InitUpdateModeSixLines(0);
        for (i = 0; i < 27; i++) {
            x = i * 12 - 156;
            y = 70;
            if (i >= 9 && i < 18) {
                y = 83;
            }
            sf_im6_EGSDisplayBuildLineF(line, 0x461E28, SF_M6_XY(x, -93), SF_M6_XY(x, y));
            line->type = 7;
            line++;
            line->next = 0;
        }
        for (i = 0; i < 16; i++) {
            x = i * 10 - 88;
            sf_im6_EGSDisplayBuildLineF(line, 0x461E28, SF_M6_XY(-167, (uint16)x), SF_M6_XY(167, (uint16)x));
            line->type = 7;
            line++;
            line->next = 0;
        }
        {
            struct SfM6Line *x3 = sf_im6_extra_80155098;

            for (i = 0; i < 3; i++, x3++) {
                sf_im6_EGSDisplayBuildLineF(x3, 0xFFB478, SF_M6_XY(-50, (uint16)(i + 79)), SF_M6_XY(-50, (uint16)(i + 79)));
            }
        }
#if defined(SF_VERSION_NTSC_J)
        sf_im6_EGSDisplayAddSprite(sf_im6_camera_80116964, &SfJpLevelPicture[0]);
        sf_im6_EGSDisplayAddSprite(sf_im6_camera_80116964, &SfJpLevelPicture[1]);
    } else {
        sf_im6_EGSDisplayDeleteSprite(sf_im6_camera_80116964, &SfJpLevelPicture[0]);
        sf_im6_EGSDisplayDeleteSprite(sf_im6_camera_80116964, &SfJpLevelPicture[1]);
    }
#else
    }
#endif
    if (on) {
        struct SfM6Poly *p = sf_im6_polys_801546FC;
        struct SfM6Line *e = sf_im6_edges_80154960[0];
        struct SfM6Line *l;
        sint32 nPolys;

        nPolys = SF_M6_COUNT(sf_im6_polys_801546FC) * frame / 12;
        for (i = 0; i < nPolys; i++) {
            if (p->next == 0) {
                sf_im6_EGSDisplayAddPoly(sf_im6_camera_80116964, p);
            }
            p->rgbc = 0x285A281E;
            p++;
            if (e->next == 0 && i != 11) {
                sf_im6_EGSDisplayAddPoly(sf_im6_camera_80116964, e);
            }
            e++;
            if (e->next == 0 && i != 15) {
                sf_im6_EGSDisplayAddPoly(sf_im6_camera_80116964, e);
            }
            e++;
        }
        if (i < SF_M6_COUNT(sf_im6_polys_801546FC)) {
            sf_im6_EGSDisplayAddPoly(sf_im6_camera_80116964, p);
            p->rgbc = 0x28FFB478;
        }
        l = sf_im6_lines_80154C90;
        nPolys = 43 * frame / 12;
        for (i = 0; i < nPolys; i++) {
            if (l->next == 0) {
                sf_im6_EGSDisplayAddPoly(sf_im6_camera_80116964, l);
            }
            l->rgbc = 0x40461E28;
            l++;
        }
        if (i < 43) {
            sf_im6_EGSDisplayAddPoly(sf_im6_camera_80116964, l);
            l->rgbc = 0x40F0B478;
        }
#if defined(SF_VERSION_NTSC_J)
        {
            /* The picture fades in with the frame. */
            struct { uint8 r, g, b, a; } color;

            sf_im6_memset(&color, 0, 4);
            color.r = frame * 110 / 12;
            color.g = frame * 130 / 12;
            color.b = frame * 200 / 12;
            SfJpLevelPicture[0].r = color.r;
            SfJpLevelPicture[0].g = color.g;
            SfJpLevelPicture[0].b = color.b;
            SfJpLevelPicture[1].r = color.r;
            SfJpLevelPicture[1].g = color.g;
            SfJpLevelPicture[1].b = color.b;
        }
#endif
    } else {
        struct SfM6Poly *p;
        struct SfM6Line *e;
        struct SfM6Line *l;
        sint32 nPolys;

        if (sf_im6_window_80115F16 != 0xFF) {
            sf_im6_TextRemoveWindowNow(sf_im6_window_80115F16);
            sf_im6_window_80115F16 = 0xFF;
        }
        nPolys = SF_M6_COUNT(sf_im6_polys_801546FC) * frame / 12;
        p = &sf_im6_polys_801546FC[nPolys];
        e = sf_im6_edges_80154960[nPolys];
        for (i = nPolys; i < SF_M6_COUNT(sf_im6_polys_801546FC); i++) {
            if (p->next != 0) {
                sf_im6_EGSDisplayDeletePoly(sf_im6_camera_80116964, p);
            }
            p++;
            if (e->next != 0) {
                sf_im6_EGSDisplayDeletePoly(sf_im6_camera_80116964, e);
            }
            e++;
            if (e->next != 0) {
                sf_im6_EGSDisplayDeletePoly(sf_im6_camera_80116964, e);
            }
            e++;
        }
        nPolys = 43 * frame / 12;
        l = &sf_im6_lines_80154C90[nPolys];
        for (i = nPolys; i < 43; i++) {
            if (l->next != 0) {
                sf_im6_EGSDisplayDeletePoly(sf_im6_camera_80116964, l);
            }
            l++;
        }
        l = sf_im6_extra_80155098;
        for (i = 0; i < 3; i++) {
            if (l->next != 0) {
                sf_im6_EGSDisplayDeletePoly(sf_im6_camera_80116964, l);
            }
            l++;
        }
    }
#undef SF_M6_XY
#undef SF_M6_COUNT
    return 1;
}

/* INIT 0x8014D7AC; prototype SIPHON.MAP name ENTEROverlay (prototype init/init.c) (MrSapps/UnfilteredSyphon counterpart used as orientation; retail decides). Level overlay entry: mode 1 (menu) loads the hog textures and player animations, mode 3 (restart) restores the restart heap, otherwise loads fog, the level overlay, sound, the VLF texture pages and the DLF level file; then (re)initialises every subsystem, the loading text and the interface mode. Retail drops the prototype loading-string block from the load path, adds the collision ceiling per level and the mode-six-lines update. The two VRAM rectangles are struct copies of INIT .rdata templates (0x8014C2F0/0x8014C2F8). */
void ENTEROverlay(sint32 mode)
{
    struct SfEnRect { sint16 x, y, w, h; };
    struct SfEnSysInfo { sint16 level; uint8 pad02[30]; };
    struct SfEnHog { void *data; uint8 pad04[12]; };
    struct SfEnHeader { sint32 permHog; uint8 pad04[44]; sint32 base; uint8 pad34[52]; sint32 unk68; };
    struct SfEnLevData { uint8 pad00; uint8 fogColor; sint16 fogDist; uint8 pad04[7]; uint8 terrain; uint8 pad0C[66]; sint16 collideX; sint16 collideZ;
        uint8 pad52[58]; sint32 gabeSector; uint8 pad90[368]; };
    struct SfEnSprite { uint8 bytes[44]; };
    struct SfEnObject { uint8 pad00[52]; void *runtime; uint8 tail[20]; };
    extern struct SfEnSysInfo sf_enter_sysinfo_80130C88;
    extern uint8 sf_enter_camera_8012D78C[];
    extern void *sf_enter_moviedone_80115C80;
    extern void *sf_enter_gBriefings;
    extern void *sf_enter_briefings_80154648[20];
    extern char sf_enter_hogtex_8014C290[], sf_enter_hogtex_8014C2A4[];
    extern struct SfEnHog sf_enter_fakehanhog_80116900;
    extern uint8 sf_enter_pchan_800982FC[];
    extern struct SfEnHog *sf_enter_gHanHogFile;
    extern void *sf_enter_startheap_80115CD0, *sf_enter_restartheap_80115CD4;
    extern char sf_enter_file_8014C284[];
    extern uint8 sf_enter_gLevelReady;
    extern char *sf_enter_gLevelNames[20];
    extern char sf_enter_fogfmt_8014C2C0[], sf_enter_ovlfmt_8014C22C[];
    extern char *sf_enter_ovlnames_801545F4[20];
    extern uint8 sf_enter_ovlbase_80146630[];
    extern char sf_enter_slffmt_8014C2D0[], sf_enter_vlffmt_8014C2E0[], sf_enter_dlffmt_8014C300[];
    extern struct SfEnRect sf_enter_rect_8014C2F0, sf_enter_rect_8014C2F8;
    extern uint8 sf_enter_gTexturePageMap[64];
    extern struct SfEnHeader *sf_enter_header_80116B94;
    extern sint32 sf_enter_word_80116AF4;
    extern struct SfEnLevData sf_enter_levdata_8012F148;
    extern struct SfEnLevData *sf_enter_gLevData;
    extern struct SfEnHog sf_enter_permhog_80116958;
    extern struct SfEnHog *sf_enter_gPermHogFile;
    extern struct SfEnHog sf_enter_hanlvlhog_80116A68;
    extern struct SfEnHog *sf_enter_gHanLvlHogFile;
    extern void *sf_enter_gWorldBin;
    extern sint16 sf_enter_gGabeSector;
    extern sint32 sf_enter_gExeTick;
    extern uint8 sf_enter_eolfade_80116B25, sf_enter_eolstate_801168D8;
    extern sint32 gPlayerOffset;
    extern struct SfEnObject *sf_enter_gameObjectsInfo;
    extern uint8 sf_enter_alerted_80116A95, sf_enter_failed_80116B24;
    extern sint32 sf_enter_word_80116B4C;
    extern uint8 sf_enter_reload_80116AF0;
    extern char *sf_enter_loadstr_80116350;
    extern struct SfEnSprite *sf_enter_gInitHeap;
    extern uint16 sf_enter_loading_8015469C;
    extern void sf_enter_GameCameraInit(void);
    extern void sf_enter_TextInitialize(sint32 a);
    extern void sf_enter_InterfaceSetup(void);
    extern void sf_enter_EGSDisplayCameraMalloc(void *camera, sint32 n);
    extern void sf_enter_SysStatePush(sint32 state);
    extern void sf_enter_EGSDisplayFadeOff(void);
    extern void sf_enter_InitLoadHogTextures(char *name);
    extern void sf_enter_LoadPlayerAnimations(sint32 a);
    extern void sf_enter_SetupSound(sint32 a);
    extern void sf_enter_SysInitMenuSoundBank(void);
    extern void *sf_enter_EGSMemGetHeap(void);
    extern void sf_enter_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    extern void sf_enter_LevelLoadData(void);
    extern void sf_enter_SysPlaySong(sint32 a, sint32 b, sint32 c, sint32 d);
    extern void sf_enter_EGSMemSetHeap(void *heap);
    extern void sf_enter_InitStreamRequests(void);
    extern sint32 sf_enter_sprintf(char *buf, char *fmt, ...);
    extern void sf_enter_EGSFileOpenFog(char *name);
    extern void sf_enter_SysLoadOverlay(char *name, void *base, sint32 a);
    extern void sf_enter_LevelShowBriefing(void);
    extern void sf_enter_ClearHeapBelow(void *heap);
    extern void sf_enter_SysInitSound(char *path, sint32 a, uint8 *sound, sint32 b);
    extern void sf_enter_EGSDeviceCounterSetPeriodicCallback(void *callback, sint32 period, sint32 *handle);
    extern void sf_enter_LevelLoadCallback(void);
    extern void sf_enter_InitStreaming(void);
    extern sint32 sf_enter_EGSHogOpen(char *path, sint32 a, uint32 ***hog);
    extern void sf_enter_LoadImage(struct SfEnRect *rect, uint32 *data);
    extern void sf_enter_DrawSync(sint32 a);
    extern void sf_enter_EGSHogClose(uint32 ***hog);
    extern void sf_enter_EGSMiscMemcpy(void *dst, void *src, sint32 n);
    extern void sf_enter_EGSDisplaySetCollideXZ(sint16 x, sint16 z);
    extern void sf_enter_EGSDisplaySetCollideY(sint16 y);
    extern void sf_enter_EGSMemFree(void *p);
    extern void sf_enter_EGSDisplaySetTerrainFog(sint32 dist, sint32 color);
    extern void sf_enter_InitRelocateWorld(sint32 reload);
    extern void sf_enter_ParticleInit(void);
    extern void sf_enter_CASAnimInit(void);
    extern void sf_enter_NPCInit(void);
    extern void sf_enter_TargetInit(void);
    extern void sf_enter_SetupTerrain(sint32 terrain, sint32 reload);
    extern void sf_enter_GameCameraScrimInit(void);
    extern void sf_enter_DamageInit(void);
    extern void sf_enter_NPCInitData(void);
    extern void sf_enter_PickupInitData(void);
    extern void sf_enter_FixupTerrain(void);
    extern void sf_enter_CobjInit(sint32 a);
    extern void sf_enter_SysExeTickQueueInit(void);
    extern void sf_enter_InitCreateRuntimes(void);
    extern void sf_enter_LevelFindModels(void);
    extern void sf_enter_LevelSetupLights(void);
    extern void sf_enter_CollisionInit(void);
    extern void sf_enter_AnimateInit(void);
    extern void sf_enter_StringInitMessages(void);
    extern void sf_enter_GameCameraActivateAndDisplay(sint32 a, void *rt);
    extern void sf_enter_GameCameraRequestCutToBehind(void);
    extern void sf_enter_SysPostMessage(sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f, sint32 g, sint32 h);
    extern void sf_enter_InitUpdateModeSixLines(sint32 a);
    extern void sf_enter_EGSDeviceCounterUnsetPeriodicCallback(sint32 handle);
    extern void sf_enter_SysStatePop(void);
    extern void sf_enter_InitResetLevelDispatch(sint32 mode);
    extern void sf_enter_GameSysSetLetterBoxMode(sint32 a);
    extern void sf_enter_EGSDisplayQueueInterrupt(void *fn, sint32 a, sint32 b);
    extern void sf_enter_LevelPlaySOLMovie(void);
    extern void sf_enter_EGSDisplayFadeFull(void);
    extern void sf_enter_EGSDisplayFade(sint32 a, sint32 b, void *c);
    extern sint32 sf_enter_strlen(char *s);
    extern void sf_enter_TextSpriteInitialize(struct SfEnSprite *sprites, sint32 n);
    extern uint16 sf_enter_TextAddPersistentString(char *s, struct SfEnSprite *sprites, sint32 x, sint32 y);
    extern void sf_enter_TextSetStringJustification(uint16 id, sint32 a);
    extern sint32 sf_enter_TextStringLength(uint16 id, sint32 a);
    extern void sf_enter_TextSetStringIntensity(uint16 id, sint32 r, sint32 g, sint32 b);
    extern void sf_enter_EGSDisplayMalloc(sint32 n);
    extern sint32 sf_enter_EGSMemAvail(void);
    extern void sf_enter_InterfaceSetMode(sint32 a);
    extern void sf_enter_LevelSetMusic(sint16 level);
#if defined(SF_VERSION_NTSC_J)
    struct SfEnCamera { uint8 pad00[12]; struct SfEnRect *view_0c; };
    extern struct SfEnCamera *sf_enter_text_camera;
    extern sint16 SfJpLetterBox_8012CEAA[]; /* authored name */
    extern volatile sint32 sf_enter_ticks_801546A0;
    extern void InitLoadLevelPicture(void);
#endif
#define LEVEL sf_enter_sysinfo_80130C88.level
    char path[32];
    uint8 sound[32];
    char str[80];
    sint32 callback;
    uint32 **hog;
    sint32 i;
    uint32 *data;
    uint32 pages;
    sint32 page;
    uint32 *file;
    sint32 reload;
    struct SfEnSprite *sprites;

    callback = 0;
    sf_enter_GameCameraInit();
    sf_enter_TextInitialize(1);
    sf_enter_InterfaceSetup();
    sf_enter_EGSDisplayCameraMalloc(sf_enter_camera_8012D78C, 400);
    sf_enter_SysStatePush(1);
    sf_enter_EGSDisplayFadeOff();
    sf_enter_moviedone_80115C80 = 0;
    sf_enter_gBriefings = sf_enter_briefings_80154648[LEVEL];
    if (mode == 1) {
        sf_enter_InitLoadHogTextures(sf_enter_hogtex_8014C290);
        sf_enter_InitLoadHogTextures(sf_enter_hogtex_8014C2A4);
        sf_enter_fakehanhog_80116900.data = sf_enter_pchan_800982FC;
        sf_enter_gHanHogFile = &sf_enter_fakehanhog_80116900;
        sf_enter_LoadPlayerAnimations(1);
        sf_enter_SetupSound(1);
        sf_enter_SysInitMenuSoundBank();
        sf_enter_startheap_80115CD0 = sf_enter_EGSMemGetHeap();
    } else if (mode == 3) {
        if (sf_enter_restartheap_80115CD4 == 0) {
            sf_enter_EGSDebugAssert(1, 0, sf_enter_file_8014C284, SF_INIT_LINE_ENTER_A);
        }
        sf_enter_LevelLoadData();
        sf_enter_SysPlaySong(3, 0, 0, 0);
        sf_enter_EGSMemSetHeap(sf_enter_restartheap_80115CD4);
        sf_enter_InitStreamRequests();
        sf_enter_gLevelReady = 1;
    } else {
        sf_enter_sprintf(str, sf_enter_fogfmt_8014C2C0, sf_enter_gLevelNames[LEVEL]);
        sf_enter_EGSFileOpenFog(str);
        sf_enter_sprintf(str, sf_enter_ovlfmt_8014C22C, sf_enter_ovlnames_801545F4[LEVEL]);
        sf_enter_SysLoadOverlay(str, sf_enter_ovlbase_80146630, 1);
#if defined(SF_VERSION_NTSC_J)
        InitLoadLevelPicture();
#else
        sf_enter_LevelShowBriefing();
#endif
        sf_enter_EGSMemSetHeap(sf_enter_startheap_80115CD0);
        sf_enter_ClearHeapBelow(sf_enter_startheap_80115CD0);
        sf_enter_sprintf(path, sf_enter_slffmt_8014C2D0, sf_enter_gLevelNames[LEVEL]);
        sf_enter_SysInitSound(path, 0, sound, 0);
        sf_enter_SysPlaySong(3, 0, 0, 0);
        sf_enter_EGSDeviceCounterSetPeriodicCallback(sf_enter_LevelLoadCallback, 3, &callback);
#if defined(SF_VERSION_NTSC_J)
        if (mode == 4) {
            struct SfEnCamera *camera;

            /* FORCED: volatile - the callback above changes the counter while this loop waits for it. */
            while (sf_enter_ticks_801546A0 == 0) {
            }
            camera = sf_enter_text_camera;
            camera->view_0c->y = SfJpLetterBox_8012CEAA[0] + 74;
            camera->view_0c->h = 166 - SfJpLetterBox_8012CEAA[0];
        }
#endif
        sf_enter_InitStreaming();
        sf_enter_sprintf(path, sf_enter_vlffmt_8014C2E0, sf_enter_gLevelNames[LEVEL]);
        if (sf_enter_EGSHogOpen(path, 0, &hog) != 0) {
            sf_enter_EGSDebugAssert(1, 0, sf_enter_file_8014C284, SF_INIT_LINE_ENTER_B);
        }
        pages = **hog;
        page = 0;
        data = *hog;
        do {
            struct SfEnRect rect;

            rect = sf_enter_rect_8014C2F0;
            if (pages & 1) {
                i = page;
                if ((page & 0xF) < 6) {
                    i = page + 6;
                }
                rect.x = (i & 0xF) << 6;
                if (i >= 0x10) {
                    rect.y = 256;
                } else {
                    rect.y = 0;
                }
                sf_enter_LoadImage(&rect, data);
                sf_enter_DrawSync(0);
                data += 0x2000;
                sf_enter_gTexturePageMap[page] = 1;
            }
            page++;
            pages >>= 1;
        } while (page < 32);
        {
            struct SfEnRect rect;

            rect = sf_enter_rect_8014C2F8;
            sf_enter_LoadImage(&rect, data);
            sf_enter_DrawSync(0);
        }
        sf_enter_EGSHogClose(&hog);
        sf_enter_sprintf(path, sf_enter_dlffmt_8014C300, sf_enter_gLevelNames[LEVEL]);
        if (sf_enter_EGSHogOpen(path, 0, &hog) != 0) {
            sf_enter_EGSDebugAssert(1, 0, sf_enter_file_8014C284, SF_INIT_LINE_ENTER_C);
        }
        file = *hog;
        sf_enter_header_80116B94 = (struct SfEnHeader *)((uint8 *)file + file[11]);
        sf_enter_EGSMiscMemcpy(sf_enter_header_80116B94, file, 0x2E);
        sf_enter_header_80116B94->base = (sint32)file;
        sf_enter_word_80116AF4 = (sint32)((uint8 *)file + sf_enter_header_80116B94->unk68);
        sf_enter_EGSMiscMemcpy(&sf_enter_levdata_8012F148, (uint8 *)file + file[4], 0x200);
        sf_enter_gLevData = &sf_enter_levdata_8012F148;
        sf_enter_EGSDisplaySetCollideXZ(sf_enter_levdata_8012F148.collideX, sf_enter_levdata_8012F148.collideZ);
        {
            sint32 y = 392;

            if (LEVEL == 6 || LEVEL == 11 || LEVEL == 12 || LEVEL == 13) {
                y += 64;
            }
            sf_enter_EGSDisplaySetCollideY(y);
        }
        sf_enter_permhog_80116958.data = (uint8 *)file + file[0];
        sf_enter_gPermHogFile = &sf_enter_permhog_80116958;
        if (file[1] != file[2]) {
            sf_enter_hanlvlhog_80116A68.data = (uint8 *)file + file[1];
            sf_enter_gHanLvlHogFile = &sf_enter_hanlvlhog_80116A68;
            sf_enter_LoadPlayerAnimations(0);
        }
        sf_enter_restartheap_80115CD4 = (void *)(sf_enter_header_80116B94->base + sf_enter_header_80116B94->permHog);
        sf_enter_EGSMemFree(sf_enter_restartheap_80115CD4);
    }
    sf_enter_EGSDisplaySetTerrainFog(sf_enter_gLevData->fogDist != 0 ? sf_enter_gLevData->fogDist : 0x7FF, sf_enter_gLevData->fogColor);
    if (mode != 1) {
        if (mode == 3) {
            sf_enter_ClearHeapBelow(sf_enter_restartheap_80115CD4);
        }
        reload = mode != 3;
        sf_enter_InitRelocateWorld(reload);
        sf_enter_EGSMemFree(sf_enter_gWorldBin);
        sf_enter_ClearHeapBelow(sf_enter_gWorldBin);
        sf_enter_ParticleInit();
        sf_enter_CASAnimInit();
        sf_enter_NPCInit();
        sf_enter_TargetInit();
        sf_enter_SetupTerrain(sf_enter_gLevData->terrain, reload);
        sf_enter_GameCameraScrimInit();
        sf_enter_DamageInit();
        sf_enter_NPCInitData();
        sf_enter_PickupInitData();
        if (mode == 3) {
            sf_enter_FixupTerrain();
        }
        sf_enter_gGabeSector = sf_enter_gLevData->gabeSector;
        sf_enter_CobjInit(0);
        sf_enter_gExeTick = 0;
        sf_enter_SysExeTickQueueInit();
        sf_enter_InitCreateRuntimes();
        sf_enter_LevelFindModels();
        sf_enter_LevelSetupLights();
        sf_enter_CollisionInit();
        sf_enter_eolfade_80116B25 = 0;
        sf_enter_eolstate_801168D8 = 0;
        sf_enter_AnimateInit();
        sf_enter_StringInitMessages();
        sf_enter_GameCameraActivateAndDisplay(1, sf_enter_gameObjectsInfo[gPlayerOffset].runtime);
        sf_enter_GameCameraRequestCutToBehind();
        sf_enter_alerted_80116A95 = 0;
        sf_enter_failed_80116B24 = 0;
        sf_enter_word_80116B4C = -1;
        sf_enter_SysPostMessage(1, 5, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    }
    if (callback != 0) {
        sf_enter_InitUpdateModeSixLines(100);
        sf_enter_EGSDeviceCounterUnsetPeriodicCallback(callback);
        callback = 0;
    }
    sf_enter_SysStatePop();
    if (mode != 1) {
        sf_enter_InitResetLevelDispatch(mode);
        sf_enter_GameSysSetLetterBoxMode(3);
#if defined(SF_VERSION_NTSC_J)
        if (mode == 4) {
            struct SfEnCamera *camera = sf_enter_text_camera;

            camera->view_0c->y = SfJpLetterBox_8012CEAA[0] + 74;
            camera->view_0c->h = 166 - SfJpLetterBox_8012CEAA[0];
        }
#endif
        if (mode != 3 && sf_enter_reload_80116AF0 == 0) {
            sf_enter_EGSDisplayQueueInterrupt(sf_enter_LevelPlaySOLMovie, 2, 0);
        } else {
            if (sf_enter_reload_80116AF0 != 0) {
                sf_enter_gLevelReady = 1;
            }
            sf_enter_EGSDisplayFadeFull();
            sf_enter_EGSDisplayFade(-1, 15, 0);
        }
    }
    if (mode != 1 && mode != 3) {
        sprites = sf_enter_gInitHeap;
        sf_enter_TextSpriteInitialize(sprites, sf_enter_strlen(sf_enter_loadstr_80116350));
        sf_enter_loading_8015469C = sf_enter_TextAddPersistentString(sf_enter_loadstr_80116350, sprites, 170, 98);
        sf_enter_TextSetStringJustification(sf_enter_loading_8015469C, 1);
        sprites += sf_enter_TextStringLength(sf_enter_loading_8015469C, 1);
        sf_enter_gInitHeap = sprites;
        sf_enter_TextSetStringIntensity(sf_enter_loading_8015469C, 0, 0, 0);
        sf_enter_SysStatePush(8);
    } else {
        sf_enter_EGSDisplayMalloc(sf_enter_EGSMemAvail());
        sf_enter_loading_8015469C = 0xFFFF;
    }
    if (mode == 3) {
        sf_enter_InterfaceSetMode(1);
    } else {
        sf_enter_InterfaceSetMode(0);
    }
    sf_enter_LevelSetMusic(LEVEL);
#undef LEVEL
}

/* INIT 0x80150FBC; prototype SIPHON.MAP name CASAnimInit (prototype 0x80149ECC; MrSapps/UnfilteredSyphon init.c CASAnimInit used as orientation; retail decides). Clears the 158-slot CAS animation table, then sets the per-animation flags, timing words and callback tables; slot groups are filled once and copied by structure assignment. Retail renumbers the slots (163 -> 158), changes several timing values (0x102, 0x46, 0x82), copies slot 58 to 59/60, gives slots 100/101/126/127/71-73 their own callback tables and resets slot 38's death-cam fields. FORCED (block_barrier, shaping_local, asm_barrier): see the comments in the body. */
void CASAnimInit(void)
{
    struct SfCasSlot { uint8 active; sint32 unk04; sint32 unk08; sint32 unk0C; sint32 unk10; uint8 unk14; uint8 unk15; uint32 unk18; void (*unk1C)(); };
    extern struct SfCasSlot gCASAnimInfo[158];
    extern uint8 sf_cas_cb_80103F94[];
    extern uint8 sf_cas_cb_80103FA4[];
    extern uint8 sf_cas_cb_80104024[];
    extern uint8 sf_cas_cb_8010403C[];
    extern uint8 sf_cas_cb_8010404C[];
    extern uint8 sf_cas_cb_80104074[];
    extern uint8 sf_cas_cb_8010408C[];
    extern uint8 sf_cas_cb_801040A4[];
    extern uint8 sf_cas_cb_801040B4[];
    extern uint8 sf_cas_cb_801040C4[];
    extern uint8 sf_cas_cb_801040D4[];
    extern uint8 sf_cas_cb_801040E4[];
    extern uint8 sf_cas_cb_801040F4[];
    extern uint8 sf_cas_cb_80104104[];
    extern uint8 sf_cas_cb_8010411C[];
    extern uint8 sf_cas_cb_80104134[];
    extern uint8 sf_cas_cb_8010414C[];
    extern uint8 sf_cas_cb_8010415C[];
    extern uint8 sf_cas_cb_8010416C[];
    extern uint8 sf_cas_cb_8010417C[];
    extern uint8 sf_cas_cb_80104194[];
    extern uint8 sf_cas_cb_801041AC[];
    extern uint8 sf_cas_cb_801041C4[];
    extern uint8 sf_cas_cb_801041DC[];
    extern uint8 sf_cas_cb_801041F4[];
    extern uint8 sf_cas_cb_80104204[];
    extern uint8 sf_cas_cb_80104214[];
    extern uint8 sf_cas_cb_80104224[];
    extern uint8 sf_cas_cb_80104234[];
    extern uint8 sf_cas_cb_80104244[];
    struct SfCasSlot *cas = gCASAnimInfo;

    InitClearRecords((SfInitRecord32 *)gCASAnimInfo, 158);
    gCASAnimInfo[144].active = 1;
    gCASAnimInfo[146].active = 1;
    gCASAnimInfo[97].active = 1;
    gCASAnimInfo[98].active = 1;
    gCASAnimInfo[43].active = 1;
    cas[144].unk1C = (void (*)())sf_cas_cb_8010414C;
    cas[146].unk1C = (void (*)())sf_cas_cb_8010414C;
    cas[97].unk1C = (void (*)())sf_cas_cb_8010414C;
    cas[98].unk1C = (void (*)())sf_cas_cb_8010414C;
    cas[43].unk1C = (void (*)())sf_cas_cb_8010414C;
    gCASAnimInfo[89].active = 1;
    cas[89].unk08 = 0x20;
    cas[89].unk1C = (void (*)())sf_cas_cb_80103F94;
    gCASAnimInfo[92].active = 1;
    cas[92].unk08 = 0x20;
    cas[92].unk1C = (void (*)())sf_cas_cb_80103F94;
    gCASAnimInfo[110].active = 1;
    cas[110].unk08 = 0x20;
    cas[110].unk1C = (void (*)())sf_cas_cb_80103F94;
    gCASAnimInfo[111].active = 1;
    cas[111].unk08 = 0x20;
    cas[111].unk1C = (void (*)())sf_cas_cb_80103F94;
    gCASAnimInfo[53].active = 1;
    cas[53].unk08 = 0x20;
    cas[53].unk1C = (void (*)())sf_cas_cb_80103F94;
    gCASAnimInfo[54].active = 1;
    cas[54].unk08 = 0x20;
    cas[54].unk1C = (void (*)())sf_cas_cb_80103F94;
    gCASAnimInfo[4].active = 1;
    cas[4].unk08 = 0x20;
    cas[4].unk1C = (void (*)())sf_cas_cb_80103F94;
    gCASAnimInfo[6].active = 1;
    cas[6].unk08 = 0x20;
    cas[6].unk1C = (void (*)())sf_cas_cb_80103F94;
    gCASAnimInfo[135].active = 1;
    cas[135].unk08 = 0x20;
    cas[135].unk1C = (void (*)())sf_cas_cb_80103F94;
    gCASAnimInfo[138].active = 1;
    cas[138].unk08 = 0x20;
    cas[138].unk1C = (void (*)())sf_cas_cb_80103F94;
    gCASAnimInfo[114].active = 1;
    cas[114].unk08 = 0x1000000;
    cas[114].unk10 = 0x102;
    cas[115] = gCASAnimInfo[114];
    cas[141] = gCASAnimInfo[114];
    cas[142] = gCASAnimInfo[114];
    cas[95] = gCASAnimInfo[114];
    cas[96] = gCASAnimInfo[114];
    cas[61] = gCASAnimInfo[114];
    cas[62] = gCASAnimInfo[114];
    cas[63] = gCASAnimInfo[114];
    cas[10] = gCASAnimInfo[114];
    cas[11] = gCASAnimInfo[114];
    cas[12] = gCASAnimInfo[114];
    /* FORCED: block_barrier - the empty loop ends cse1's constant-address equivalences, so the following gCASAnimInfo[121] reads and the .active store go through the s0 base like retail. */
    do { } while (0);
    gCASAnimInfo[121].active = 1;
    cas[121].unk04 = 0x1000000;
    cas[121].unk0C = 0x102;
    cas[122] = gCASAnimInfo[121];
    cas[148] = gCASAnimInfo[121];
    cas[149] = gCASAnimInfo[121];
    cas[102] = gCASAnimInfo[121];
    cas[103] = gCASAnimInfo[121];
    cas[68] = gCASAnimInfo[121];
    cas[69] = gCASAnimInfo[121];
    cas[70] = gCASAnimInfo[121];
    cas[14] = gCASAnimInfo[121];
    cas[15] = gCASAnimInfo[121];
    cas[16] = gCASAnimInfo[121];
    gCASAnimInfo[52].active = 1;
    gCASAnimInfo[118].active = 1;
    cas[118].unk14 = 1;
    cas[118].unk18 = 0x80000000;
    cas[118].unk04 = 0x80000;
    cas[118].unk08 = 0x80000;
    cas[118].unk0C = 6;
    cas[118].unk10 = 6;
    cas[119] = gCASAnimInfo[118];
    gCASAnimInfo[74].active = 1;
    /* FORCED: block_barrier - same effect for slot 74: its field stores after this point are s0-relative like retail. */
    do { } while (0);
    cas[74].unk14 = 1;
    cas[74].unk04 = 0x80000;
    cas[74].unk18 = 0x80000000;
    cas[74].unk08 = 0x180000;
    cas[74].unk0C = 6;
    cas[74].unk10 = 6;
    cas[75] = gCASAnimInfo[74];
    gCASAnimInfo[58].active = 1;
    cas[58].unk0C = 0x46;
    cas[58].unk10 = 0x46;
    cas[59] = gCASAnimInfo[58];
    cas[60] = gCASAnimInfo[58];
    gCASAnimInfo[17].active = 1;
    cas[17].unk0C = 6;
    cas[17].unk10 = 6;
    gCASAnimInfo[124].active = 1;
    cas[124].unk04 = 0x8000008;
    cas[124].unk08 = 0x8000000;
    cas[124].unk14 = 1;
    cas[124].unk18 = 0x80000000;
    cas[125] = gCASAnimInfo[124];
    gCASAnimInfo[104].active = 1;
    cas[104].unk04 = 0x4000008;
    cas[104].unk08 = 0x4000008;
    cas[104].unk0C = 2;
    cas[104].unk10 = 2;
    cas[104].unk14 = 1;
    cas[104].unk18 = 0x80000000;
    cas[105] = gCASAnimInfo[104];
    {
    /* FORCED: shaping_local - c1/c2 hold the two shared slot 81/82 words and p4 the slot 81 callback, created before the barrier so their constants are scheduled first like retail. */
    sint32 c1 = 0x82000, c2 = 0x882000;
    void (*p4)() = (void (*)())sf_cas_cb_80104024;
    cas[81].active = 1;
    /* FORCED: block_barrier - with c1/c2/p4 born before it, sched2 emits the constants, the callback address and the slot 81 .active store in retail order. */
    do { } while (0);
    cas[81].unk1C = p4;
    cas[82].unk1C = (void (*)())sf_cas_cb_8010403C;
    cas[81].unk04 = c1;
    cas[81].unk08 = c2;
    cas[81].unk18 = 0x80000000;
    cas[81].unk14 = 1;
    cas[82].active = 1;
    cas[82].unk04 = c1;
    cas[82].unk08 = c2;
    /* FORCED: asm_barrier - empty asm use of c1/c2 raises their local-alloc priority (a1/v1 like retail instead of a2). Best natural form (no barriers, no shaping locals): 8216/7580 bytes, 349/1895 words. */
    __asm__("" : : "r"(c1), "r"(c2));
    }
    cas[82].unk18 = 0x80000000;
    cas[82].unk14 = 1;
    cas[0].active = 1;
    cas[0].unk0C = 0x82;
    cas[0].unk10 = 0x82;
    cas[0].unk1C = (void (*)())sf_cas_cb_8010404C;
    gCASAnimInfo[109].active = 1;
    gCASAnimInfo[48].active = 1;
    gCASAnimInfo[46].active = 1;
    gCASAnimInfo[45].active = 1;
    gCASAnimInfo[49].active = 1;
    gCASAnimInfo[47].active = 1;
    gCASAnimInfo[120].active = 1;
    cas[120].unk04 = 0x800;
    cas[120].unk08 = 0x800;
    cas[120].unk0C = 2;
    cas[120].unk10 = 2;
    cas[120].unk1C = (void (*)())sf_cas_cb_801040B4;
    cas[147] = gCASAnimInfo[120];
    cas[147].unk1C = (void (*)())sf_cas_cb_801040C4;
    cas[99] = gCASAnimInfo[120];
    cas[99].unk1C = (void (*)())sf_cas_cb_801040D4;
    cas[64] = gCASAnimInfo[120];
    cas[64].unk1C = (void (*)())sf_cas_cb_801040E4;
    cas[13] = gCASAnimInfo[120];
    cas[13].unk1C = (void (*)())sf_cas_cb_801040F4;
    gCASAnimInfo[100].active = 1;
    cas[100].unk04 = 0x400;
    cas[100].unk08 = 0x400;
    cas[100].unk1C = (void (*)())sf_cas_cb_80104204;
    cas[101] = gCASAnimInfo[100];
    cas[101].unk1C = (void (*)())sf_cas_cb_80104214;
    cas[126] = gCASAnimInfo[100];
    cas[126].unk1C = (void (*)())sf_cas_cb_80104224;
    cas[127] = gCASAnimInfo[100];
    cas[127].unk1C = (void (*)())sf_cas_cb_80104234;
    cas[71] = gCASAnimInfo[100];
    cas[71].unk1C = (void (*)())sf_cas_cb_80104244;
    cas[72] = gCASAnimInfo[100];
    cas[72].unk1C = (void (*)())sf_cas_cb_80104244;
    cas[73] = gCASAnimInfo[100];
    cas[73].unk1C = (void (*)())sf_cas_cb_80104244;
    gCASAnimInfo[50].active = 1;
    cas[50].unk08 = 0x1000;
    cas[50].unk1C = (void (*)())sf_cas_cb_80103FA4;
    cas[50].unk04 = 0x801000;
    gCASAnimInfo[123].active = 1;
    cas[123].unk04 = 0x1000000;
    cas[123].unk08 = 0x1000000;
    cas[123].unk0C = 0x22;
    cas[123].unk10 = 0x22;
    cas[123].unk14 = 1;
    cas[123].unk18 = 0x80000000;
    cas[123].unk1C = (void (*)())sf_cas_cb_8010417C;
    cas[136] = gCASAnimInfo[123];
    cas[136].unk1C = (void (*)())sf_cas_cb_801041C4;
    cas[90] = gCASAnimInfo[123];
    cas[90].unk1C = (void (*)())sf_cas_cb_80104194;
    cas[113] = gCASAnimInfo[123];
    cas[113].unk1C = (void (*)())sf_cas_cb_801041AC;
    cas[112] = gCASAnimInfo[123];
    cas[112].unk0C |= 0x10;
    cas[112].unk10 |= 0x10;
    cas[139] = gCASAnimInfo[123];
    cas[139].unk0C |= 0x10;
    cas[139].unk10 |= 0x10;
    cas[140] = gCASAnimInfo[123];
    cas[140].unk1C = (void (*)())sf_cas_cb_801041C4;
    cas[94] = gCASAnimInfo[123];
    cas[94].unk1C = (void (*)())sf_cas_cb_801041AC;
    cas[93] = gCASAnimInfo[123];
    cas[93].unk0C = 0x12;
    cas[93].unk10 = 0x12;
    cas[93].unk1C = (void (*)())sf_cas_cb_801041AC;
    cas[57] = gCASAnimInfo[123];
    cas[57].unk1C = (void (*)())sf_cas_cb_801041AC;
    cas[56] = gCASAnimInfo[123];
    cas[56].unk1C = (void (*)())sf_cas_cb_801041AC;
    cas[55] = gCASAnimInfo[123];
    cas[55].unk1C = (void (*)())sf_cas_cb_801041AC;
    cas[55].unk0C |= 0x10;
    cas[55].unk10 |= 0x10;
    cas[7] = gCASAnimInfo[123];
    cas[7].unk1C = (void (*)())sf_cas_cb_801041AC;
    cas[7].unk0C |= 0x10;
    cas[7].unk10 |= 0x10;
    cas[9] = gCASAnimInfo[123];
    cas[9].unk1C = (void (*)())sf_cas_cb_801041DC;
    cas[8] = gCASAnimInfo[123];
    cas[8].unk1C = (void (*)())sf_cas_cb_801041DC;
    cas[44].unk1C = (void (*)())sf_cas_cb_801040A4;
    cas[44].active = 1;
    gCASAnimInfo[106].active = 1;
    cas[106].unk04 = 0x20000;
    cas[106].unk08 = 0x20000;
    cas[106].unk18 = 0x80000000;
    cas[106].unk1C = (void (*)())sf_cas_cb_80104074;
    cas[106].unk14 = 1;
    gCASAnimInfo[107].active = 1;
    cas[107].unk04 = 0x20000;
    cas[107].unk08 = 0x20000;
    cas[107].unk1C = (void (*)())sf_cas_cb_8010408C;
    cas[107].unk18 = 0x80000000;
    cas[107].unk14 = 1;
    gCASAnimInfo[133].active = 1;
    cas[133].unk0C = 8;
    cas[133].unk1C = (void (*)())sf_cas_cb_80104104;
    cas[133].unk10 = 8;
    gCASAnimInfo[87].active = 1;
    cas[87].unk1C = (void (*)())sf_cas_cb_80104134;
    cas[87].unk0C = 8;
    cas[87].unk10 = 8;
    gCASAnimInfo[1].active = 1;
    cas[1].unk1C = (void (*)())sf_cas_cb_8010411C;
    cas[1].unk0C = 8;
    cas[1].unk10 = 8;
    gCASAnimInfo[26].active = 1;
    cas[26].unk18 = 0x80000000;
    cas[26].unk14 = 1;
    cas[26].unk15 = 1;
    cas[26].unk1C = (void (*)())sf_cas_cb_8010416C;
    cas[27] = gCASAnimInfo[26];
    cas[28] = gCASAnimInfo[26];
    cas[29] = gCASAnimInfo[26];
    cas[30] = gCASAnimInfo[26];
    cas[31] = gCASAnimInfo[26];
    cas[32] = gCASAnimInfo[26];
    cas[33] = gCASAnimInfo[26];
    cas[18] = gCASAnimInfo[26];
    cas[19] = gCASAnimInfo[26];
    cas[20] = gCASAnimInfo[26];
    cas[21] = gCASAnimInfo[26];
    cas[22] = gCASAnimInfo[26];
    cas[23] = gCASAnimInfo[26];
    cas[24] = gCASAnimInfo[26];
    cas[25] = gCASAnimInfo[26];
    cas[37] = gCASAnimInfo[26];
    cas[25] = gCASAnimInfo[26];
    cas[36] = gCASAnimInfo[26];
    cas[38] = gCASAnimInfo[26];
    cas[38].unk18 = 0;
    cas[38].unk14 = 0;
    cas[38].unk15 = 0;
    cas[39] = gCASAnimInfo[26];
    cas[34] = gCASAnimInfo[26];
    gCASAnimInfo[129].active = 1;
    cas[129].unk14 = 1;
    cas[129].unk18 = 0x80000000;
    cas[130] = gCASAnimInfo[129];
    gCASAnimInfo[51].active = 1;
    cas[51].unk14 = 1;
    cas[51].unk18 = 0x80000000;
    cas[51].unk1C = (void (*)())sf_cas_cb_8010415C;
    gCASAnimInfo[85].active = 1;
    cas[85].unk15 = 1;
    cas[85].unk18 = 0x80000000;
    cas[86] = gCASAnimInfo[85];
    gCASAnimInfo[128].active = 1;
    cas[128].unk1C = (void (*)())sf_cas_cb_801041F4;
    gCASAnimInfo[131].active = 1;
    cas[131].unk04 = 0x80;
    cas[131].unk08 = 0x80;
    cas[132] = gCASAnimInfo[131];
}

/* INIT 0x80153A50; authored name (prototype counterpart player.c func_80025F18, no MAP name; MrSapps/UnfilteredSyphon used as orientation; retail decides). Player collision setup: fills the body/head/foot contact lists, initialises the collision object (mode 3), creates the body, head and two foot detectors (node, offset, radius and limits per detector), links the feet to the move info, registers the push-detector list, deselects the linked entry and sets the collision mode and the physics constant 1433; returns 1. FORCED (block_barrier, asm_barrier, shaping_local): see the comments in the body. */
sint32 InitPlayerCollision(void *object)
{
    sint32 ret;
    /* FORCED: shaping_local mv - the move-info pointer loaded first after the barrier, so the scheduler puts li v0,1 in its load delay like retail. */
    struct SfIpMove *mv;
    struct SfIpHit { uint8 opaque00[144]; };
    struct SfIpParams { void *node; sint32 x; sint32 y; sint32 z; sint32 unk_10; sint32 radius; sint32 min; sint32 max; sint32 slope; sint32 max2;
        sint32 unk_28; sint32 unk_2C; sint32 scale_30; sint32 scale_34; struct SfIpHit **list; };
    struct SfIpSkel { uint8 opaque00[4]; void *foot_04; uint8 opaque08[20]; void *foot_1C; uint8 opaque20[24]; void *head_38; };
    struct SfIpAnim { uint8 opaque00[12]; void *node_0C; uint8 opaque10[8]; struct SfIpSkel *skel_18; };
    struct SfIpColl { sint32 mode; uint8 opaque04[40]; sint32 unk_2C; sint32 unk_30; sint32 unk_34; };
    struct SfIpPhys { uint8 opaque00[4]; sint32 unk_04; };
    struct SfIpMove { uint8 opaque00[408]; struct SfIpPhys *phys_198; uint8 opaque19c[4]; struct SfIpColl *coll_1A0; };
    struct SfIpRt { uint8 opaque00[8]; struct SfIpAnim *anim_08; struct SfIpMove *move_0C; };
    extern struct SfIpHit *sf_ipcol_bodylist_8012FFB8[15];
    extern struct SfIpHit *sf_ipcol_headlist_8012FFF8[15];
    extern struct SfIpHit *sf_ipcol_footlist_80130038[15];
    extern struct SfIpHit sf_ipcol_body_80134298[15];
    extern struct SfIpHit sf_ipcol_head_80134B08[15];
    extern struct SfIpHit sf_ipcol_foot_80135378[15];
    extern sint32 sf_ipcol_det_80116AD8;
    extern sint32 sf_ipcol_det_801169B4;
    extern sint32 sf_ipcol_det_80116B5C;
    extern sint32 sf_ipcol_det_80116AC0;
    extern void sf_ipcol_CollisionGobjInit(void *object, sint32 *mode);
    extern void sf_ipcol_CollisionDetectorCreate(sint32 *detector, struct SfIpParams *params, void *object);
    extern void sf_ipcol_CollisionDetectorAddToList(sint32 detector, sint32 index, sint32 *mask);
    extern void sf_ipcol_CollisionGobjSetPushDetectorList(void *object, sint32 mask);
    extern void sf_ipcol_SfSelectLinkedEntry(void *object, sint32 index);
#define rt ((struct SfIpRt *)object)
    struct SfIpParams params;
    sint32 mode;
    sint32 mask;
    sint32 i;

    mode = 3;
    for (i = 0; i < 15; i++) {
        sf_ipcol_bodylist_8012FFB8[i] = &sf_ipcol_body_80134298[i];
        sf_ipcol_headlist_8012FFF8[i] = &sf_ipcol_head_80134B08[i];
        sf_ipcol_footlist_80130038[i] = &sf_ipcol_foot_80135378[i];
    }
    sf_ipcol_CollisionGobjInit(rt, &mode);
    params.node = rt->anim_08->node_0C;
    params.x = 0;
    params.y = -73;
    params.z = 0;
    params.radius = 48;
    params.min = 0x80000001;
    params.max = 0x7FFFFFFF;
    params.slope = 0xB50;
    params.max2 = 0x7FFFFFFF;
    params.unk_28 = 0;
    params.unk_2C = 0;
    params.scale_30 = 0x1000;
    params.scale_34 = 0x1000;
    params.list = sf_ipcol_bodylist_8012FFB8;
    sf_ipcol_CollisionDetectorCreate(&sf_ipcol_det_80116AD8, &params, rt);
    params.node = rt->anim_08->skel_18->head_38;
    params.x = 0;
    params.y = -4;
    params.z = 0;
    params.radius = 20;
    params.min = 0x80000001;
    params.max = 0x7FFFFFFF;
    params.slope = 0xB50;
    params.max2 = 0x7FFFFFFF;
    params.unk_28 = 0;
    params.unk_2C = 0;
    params.scale_30 = 0x1000;
    params.scale_34 = 0x1000;
    params.list = sf_ipcol_headlist_8012FFF8;
    sf_ipcol_CollisionDetectorCreate(&sf_ipcol_det_801169B4, &params, rt);
    params.node = rt->anim_08->skel_18->foot_1C;
    params.x = 0;
    params.y = 3;
    params.z = -5;
    params.radius = 16;
    params.min = 0x80000001;
    params.max = 0x7FFFFFFF;
    params.slope = 0xB50;
    params.max2 = 0x7FFFFFFF;
    params.unk_28 = 0;
    params.unk_2C = 0;
    params.scale_30 = 0x1000;
    params.scale_34 = 0x1000;
    params.list = sf_ipcol_footlist_80130038;
    sf_ipcol_CollisionDetectorCreate(&sf_ipcol_det_80116B5C, &params, rt);
    params.node = rt->anim_08->skel_18->foot_04;
    params.x = 0;
    params.y = 3;
    params.z = -5;
    params.radius = 16;
    params.min = 0x80000001;
    params.max = 0x7FFFFFFF;
    params.slope = 0xB50;
    params.max2 = 0x7FFFFFFF;
    params.unk_28 = 0;
    params.unk_2C = 0;
    params.scale_30 = 0x1000;
    params.scale_34 = 0x1000;
    params.list = sf_ipcol_footlist_80130038;
    sf_ipcol_CollisionDetectorCreate(&sf_ipcol_det_80116AC0, &params, rt);
    rt->move_0C->coll_1A0->unk_34 = 0;
    rt->move_0C->coll_1A0->unk_2C = sf_ipcol_det_80116AD8;
    rt->move_0C->coll_1A0->unk_30 = sf_ipcol_det_80116AD8;
    mask = 0;
    sf_ipcol_CollisionDetectorAddToList(sf_ipcol_det_80116B5C, 0, &mask);
    sf_ipcol_CollisionDetectorAddToList(sf_ipcol_det_80116AC0, 1, &mask);
    sf_ipcol_CollisionDetectorAddToList(sf_ipcol_det_801169B4, 2, &mask);
    sf_ipcol_CollisionGobjSetPushDetectorList(rt, mask);
    sf_ipcol_SfSelectLinkedEntry(rt, -1);
    rt->move_0C->coll_1A0->mode = 3;
    /* FORCED: block_barrier - keeps the return value set below the mode store (sched1 would hoist it). */
    do {
    } while (0);
    mv = rt->move_0C;
    ret = 1;
    /* FORCED: asm_barrier - pins ret in v0 before the last store, so the store uses v1/a0 like retail.
       Best natural form (prototype player.c func_80025F18 order): 828/824 bytes. */
    __asm__("" : "=r"(ret) : "0"(ret));
    mv->phys_198->unk_04 = 1433;
#undef rt
    return ret;
}

/* INIT 0x80153D88; authored name PlayerInit (prototype player.c func_80025A98, no MAP name; MrSapps/UnfilteredSyphon used as orientation; retail decides). Creates the player object: Gabe's HMD model and reference animation (retail adds the bounding-box rebuild with a temporary size 32), display/bullet-box/flashlight point source, start matrix raised by 105, movement/CAS/physics init and InitPlayerCollision, the two grenade objects, health info, flashlight, shooting state, the per-level footstep effect (level 3: 1; 7, 9, 10: 2) and the level hook call. FORCED (block_barrier, shaping_local, duplicate_alias): see the comments in the body; publisher round 10 adds two: FORCED: shaping_local level - the level is read into a local before the footstep compares and passed to the hook from it (passing the global directly: 1184/1172 bytes, 271/293 words); FORCED: duplicate_alias SfIpCam - the camera global is viewed as a one-field struct holding the display word (prototype reconstruction PlayerCamHolder) instead of its shared type; a plain sint32 * view gives 285/293 words. The hook declared with an int parameter is plain (a sint16 parameter gives identical bytes). */
void PlayerInit(void *object, sint32 *frame)
{
    struct SfIpVec { sint32 vx; sint32 vy; sint32 vz; };
    struct SfIpMatrix { sint16 m[3][3]; sint16 pad; struct SfIpVec t; };
    struct SfIpBox { uint8 opaque00[24]; sint32 unk_18; };
    struct SfIpSkel { void *frame_00; uint8 opaque04[28]; void *frame_20; };
    struct SfIpAnim { uint8 opaque00[9]; uint8 flags_09; uint8 opaque0a[2]; sint32 frame_0C; struct SfIpBox *box_10; sint16 unk_14; sint16 unk_16; struct SfIpSkel *skel_18; };
    struct SfIpGobj { uint8 flags_00; uint8 opaque01; sint16 id_02; sint32 unk_04; struct SfIpAnim *anim_08; sint32 unk_0C; sint32 unk_10; uint8 opaque14[4];
        void *info_18; uint8 opaque1c[6]; uint8 unk_22; uint8 unk_23; };
    struct SfIpLev { uint8 opaque00[8]; uint8 r; uint8 g; uint8 b; };
    extern char sf_iplinit_hmdname_8014C4DC[];
    extern sint32 sf_iplinit_hmd_80116AEC;
    extern uint8 iAnimationArray[];
    extern struct SfIpGobj *sf_iplinit_player_80116B9C;
    struct SfIpCam { sint32 display; };
    extern struct SfIpCam *sf_iplinit_camera_80115D84;
    extern uint8 sf_iplinit_point_80135D88[];
    extern struct SfIpGobj *mGrenadeGobj[2];
    extern char sf_iplinit_file_8014C284[];
    extern sint32 sf_iplinit_frames_80116A80[2];
    extern char sf_iplinit_grenade_8014C4E8[];
    extern uint8 *sf_iplinit_info_80115CCC;
    extern uint8 gPlayerFlashlight[];
    extern struct SfIpLev *gLevData;
    extern uint8 sf_iplinit_byte_80127D98;
    extern sint32 sf_iplinit_word_80127DA0;
    extern sint32 sf_iplinit_word_80127D9C;
    extern uint8 mShootReqFlag;
    extern sint32 sf_iplinit_sniper_80115E80;
    extern uint8 sf_iplinit_byte_80116B32;
    extern uint8 gPlayerRadioFlag;
    extern sint16 sf_iplinit_level_80130C88;
    extern sint32 mFootFx;
    extern sint32 sf_iplinit_word_80116938;
    extern sint16 mUseInfo;
    extern sint16 sf_iplinit_target_80116A9A;
    extern uint8 gPlayerOnFireFlag;
    extern void sf_iplinit_LevelGetHMDModel(char *name, sint32 *model);
    extern void sf_iplinit_EGSAnimHMDCreate(sint32 model, void *anims, sint32 a, sint32 b, struct SfIpAnim **anim, sint32 c);
    extern void sf_iplinit_EGSAnimSetReferenceAnim(struct SfIpAnim *anim);
    extern void sf_iplinit_InitBxv(struct SfIpBox *box);
    extern void sf_iplinit_EGSDisplayAddAnim(sint32 camera, struct SfIpAnim *anim);
    extern void sf_iplinit_CobjAddBulletCollisionBoxGobj(void *gobj, sint32 a, sint32 b, sint32 c);
    extern void sf_iplinit_EGSDisplayPointSourceInit(void *source);
    extern void sf_iplinit_EGSDisplayPointSourceFrame(void *source, void *frame);
    extern void sf_iplinit_EGSDisplayPointSourceParams(void *source, sint32 a, sint32 color);
    extern void sf_iplinit_LevelGetGameObjectMatrix(sint16 id, struct SfIpMatrix *m);
    extern void sf_iplinit_MovementGobjInit(void *gobj, struct SfIpMatrix *m, sint32 a, sint32 b, sint32 c);
    extern void sf_iplinit_MovementGobjInitCAS(void *gobj, sint32 a, sint32 b, sint32 c, sint32 d, sint32 e, sint32 f);
    extern void sf_iplinit_PhysicsGobjBasicInit(void *gobj, sint32 a, sint32 b);
    extern sint32 InitPlayerCollision(void *object);
    extern void *sf_iplinit_EGSMemMalloc(sint32 size);
    extern void sf_iplinit_EGSDebugAssert(sint32 a, sint32 b, char *file, sint32 line);
    extern void sf_iplinit_EGSFrameCreate(sint32 *frame);
    extern void sf_iplinit_LevelGetModel(char *name, sint32 *model);
    extern void sf_iplinit_EGSAnimSimpleCreate(sint32 model, sint32 frame, sint32 flags, struct SfIpAnim **anim);
    extern void sf_iplinit_CollisionGobjBasicInit(void *gobj, sint32 a, sint32 b, sint32 c, sint32 d, sint32 e);
    extern void sf_iplinit_EGSDisplayFlashlightInit(void *light);
    extern void sf_iplinit_EGSDisplayFlashlightFrame(void *light, void *frame, sint32 a);
    extern void sf_iplinit_EGSDisplayFlashlightParams(void *light, sint32 r, sint32 g, sint32 b);
    extern void sf_iplinit_PlayerSetFlashlightChangeStateCallback(void *callback);
    extern void sf_iplinit_SysSoundResetXARequests(sint32 level);
#define rt ((struct SfIpGobj *)object)
    struct SfIpMatrix m;
    struct SfIpVec pos;
    sint32 model;
    sint32 i;
    sint32 level;
    /* FORCED: shaping_local v - one byte local for the grenade flag/state constants, so the constant 1 after the loop is a fresh register (s1) like retail. */
    uint8 v;
    /* FORCED: shaping_local id - the object id read into a local before the flags23 store, so the load comes first. */
    sint32 id;

    sf_iplinit_LevelGetHMDModel(sf_iplinit_hmdname_8014C4DC, &sf_iplinit_hmd_80116AEC);
    sf_iplinit_EGSAnimHMDCreate(sf_iplinit_hmd_80116AEC, iAnimationArray, 0, 30, &rt->anim_08, 0);
    rt->anim_08->unk_14 = rt->id_02 + 0x2000;
    sf_iplinit_EGSAnimSetReferenceAnim(rt->anim_08);
    {
        struct SfIpBox *box = rt->anim_08->box_10;
        sint16 save = box->unk_18;

        box->unk_18 = 32;
        sf_iplinit_InitBxv(rt->anim_08->box_10);
        box->unk_18 = save;
    }
    sf_iplinit_player_80116B9C = rt;
    sf_iplinit_EGSDisplayAddAnim(sf_iplinit_camera_80115D84->display, rt->anim_08);
    rt->anim_08->unk_16 = -1;
    sf_iplinit_CobjAddBulletCollisionBoxGobj(rt, 1, 0, 0);
    sf_iplinit_EGSDisplayPointSourceInit(sf_iplinit_point_80135D88);
    sf_iplinit_EGSDisplayPointSourceFrame(sf_iplinit_point_80135D88, rt->anim_08->skel_18->frame_20);
    sf_iplinit_EGSDisplayPointSourceParams(sf_iplinit_point_80135D88, 200, 0x20282828);
    *frame = rt->anim_08->frame_0C;
    sf_iplinit_LevelGetGameObjectMatrix(rt->id_02, &m);
    pos.vx = m.t.vx;
    pos.vy = m.t.vy;
    pos.vz = m.t.vz;
    pos.vy += 105;
    m.t.vx = pos.vx;
    m.t.vy = pos.vy;
    m.t.vz = pos.vz;
    sf_iplinit_MovementGobjInit(rt, &m, 0, 0, 1);
    sf_iplinit_MovementGobjInitCAS(rt, 30144, 0x18500, 0x1000, 3686, 1433, 1);
    sf_iplinit_PhysicsGobjBasicInit(rt, 0x1000, 1);
    InitPlayerCollision(rt);
    for (i = 0; i < 2; i++) {
        mGrenadeGobj[i] = sf_iplinit_EGSMemMalloc(0x24);
        if (mGrenadeGobj[i] == 0) {
            sf_iplinit_EGSDebugAssert(1, 0, sf_iplinit_file_8014C284, SF_INIT_LINE_PLAYER);
        }
        sf_iplinit_EGSFrameCreate(&sf_iplinit_frames_80116A80[i]);
        sf_iplinit_LevelGetModel(sf_iplinit_grenade_8014C4E8, &model);
        sf_iplinit_EGSAnimSimpleCreate(model, sf_iplinit_frames_80116A80[i], 0x04010000, &mGrenadeGobj[i]->anim_08);
        mGrenadeGobj[i]->anim_08->skel_18 = 0;
        mGrenadeGobj[i]->anim_08->flags_09 = 0x11;
        mGrenadeGobj[i]->anim_08->skel_18 = 0;
        mGrenadeGobj[i]->unk_0C = 0;
        sf_iplinit_MovementGobjInit(mGrenadeGobj[i], &m, 0, 0, 0);
        sf_iplinit_PhysicsGobjBasicInit(mGrenadeGobj[i], 0x1000, 1);
        sf_iplinit_CollisionGobjBasicInit(mGrenadeGobj[i], 0x80000001, 409, 3993, -1, -1);
        mGrenadeGobj[i]->unk_10 = 0;
        mGrenadeGobj[i]->id_02 = 666;
        mGrenadeGobj[i]->unk_22 = 15;
        v = 1;
        mGrenadeGobj[i]->flags_00 = v;
        v = 19;
        mGrenadeGobj[i]->unk_04 = v;
    }
    id = rt->id_02;
    rt->unk_23 = 0;
    /* FORCED: block_barrier - ends the scheduling region after the flags23 store, which then fills the id load delay like retail. */
    do {
    } while (0);
    rt->info_18 = sf_iplinit_info_80115CCC + id * 76 + 0x38;
    /* FORCED: block_barrier - keeps the npcState store after the health-info computation (it lands in the jal delay slot like retail).
       Best natural form: 1180/1172 bytes (no barriers or shaping locals); without the barriers only, 1172 bytes with 16 differing lines. */
    do {
    } while (0);
    rt->unk_22 = 1;
    sf_iplinit_EGSDisplayFlashlightInit(gPlayerFlashlight);
    sf_iplinit_EGSDisplayFlashlightFrame(gPlayerFlashlight, rt->anim_08->skel_18->frame_00, 1);
    sf_iplinit_EGSDisplayFlashlightParams(gPlayerFlashlight, gLevData->r, gLevData->g, gLevData->b);
    sf_iplinit_PlayerSetFlashlightChangeStateCallback(0);
    sf_iplinit_byte_80127D98 = 1;
    sf_iplinit_word_80127DA0 = 0;
    sf_iplinit_word_80127D9C = 0;
    mShootReqFlag = 0;
    sf_iplinit_sniper_80115E80 = 0;
    sf_iplinit_byte_80116B32 = 0;
    gPlayerRadioFlag = 0;
    level = sf_iplinit_level_80130C88;
    if (sf_iplinit_level_80130C88 == 3) {
        mFootFx = 1;
    } else if (sf_iplinit_level_80130C88 == 7 || sf_iplinit_level_80130C88 == 9 || sf_iplinit_level_80130C88 == 10) {
        mFootFx = 2;
    } else {
        mFootFx = 0;
    }
    sf_iplinit_word_80116938 = 0;
    mUseInfo = 0;
    sf_iplinit_target_80116A9A = -1;
    gPlayerOnFireFlag = 0;
    sf_iplinit_SysSoundResetXARequests(level);
#undef rt
}

#else
typedef int sf_overlay_init_counterparts_ps1_only;
#endif

