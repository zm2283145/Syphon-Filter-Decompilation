/* SF1 unit: main_a_retail part 174 of 278 */
/* HotboxInit: retail 0x80082FD8, 212 bytes; prototype 0x8008275C (SIPHON.MAP). */
void HotboxInit(void *root)
{
    extern void EGSDisplayGetSectorRotBoxList(void *root, uint32_t *count, uint8_t **list);
    extern void NPCInitHotBoxGenerator(int32_t id);
    uint32_t count;
    uint8_t *list;
    uint32_t i;
    EGSDisplayGetSectorRotBoxList(root, &count, &list);
    for (i = 0; i < count; i++) {
        uint8_t *box = list + i * 72;
        int32_t type = box[0];
        if (type == 16) {
            int32_t id = *(int32_t *)(box + 68);
            if (id & 0x80000000)
                NPCInitHotBoxGenerator(id & 0x7fffffff);
        }
        if (type == 18)
            *(int32_t *)(box + 68) = (int32_t)(uintptr_t)(box + (*(int32_t *)(box + 68) + 68));
    }
}


/* SF1 unit: demo_map_matches part 167 of 270 */
/* 0x800830AC: HotboxCallback (prototype and demo SIPHON.MAP name HotboxCallback (hotbox.c), at the aligned position). Hotbox trigger callback for the player: ignores events until the level is ready or while the player is dead. Type 0x14 is an electric fence (levels 14 and 15: throttled sparks on two random player frames and damage from the box data; elsewhere a message to set the player on fire). Types 0x11/0x18 toggle climb up/down actions, type 0x12 toggles the fixed camera with the box data, and type 0x10 toggles NPC generator messages (or enables a generator directly for a negative id on entry). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t HotboxCallback(void *eventArg)
{
    typedef struct { int32_t flags; uint8_t pad04[64]; int32_t data; } SfHbBox;
    typedef struct { uint8_t pad00[20]; int32_t x; int32_t y; int32_t z; } SfHbFrame;
    typedef struct { uint8_t pad00[24]; SfHbFrame **frames; } SfHbAnim;
    typedef struct { uint8_t pad00[8]; int16_t health; } SfHbHealth;
    typedef struct { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; SfHbAnim *anim; uint8_t pad0C[12]; SfHbHealth *healthInfo; } SfHbRuntime;
    typedef struct { uint8_t pad00[52]; SfHbRuntime *runtime; uint8_t pad38[20]; } SfHbObjInfo;
    typedef struct { int32_t x; int32_t y; int32_t z; } SfHbVec;
    extern SfHbObjInfo *sfHbInfos __asm__("gameObjectsInfo");
    extern int32_t sfHbPlayerOff __asm__("gPlayerOffset");
    extern uint8_t sfHbReady __asm__("gLevelReady");
    extern uint16_t sfHbLevel __asm__("gSysInfo");
    extern SfHbRuntime *sfHbObjPlayer __asm__("gObjPlayer");
    extern uint8_t sfHbOnFire __asm__("gPlayerOnFireFlag");
    extern uint8_t sfHbFence __asm__("gElectricFenceFlag");
    extern int32_t sfHbTick __asm__("gSystemTick");
    extern int rand(void);
    extern void SfHbParticleSparkFence(SfHbVec *pos, int32_t color) __asm__("ParticleSparkFence");
    extern void SfHbDamageGOBJ(int32_t a, int32_t b, int32_t id, uint8_t amount, int32_t kind) __asm__("DamageGOBJ");
    extern void SfHbCASRequestAction(int32_t id, int32_t action) __asm__("CASRequestAction");
    extern void SfHbGameCameraSetModeFixed(int32_t on, int32_t a, int32_t data, int32_t b, int32_t c) __asm__("GameCameraSetModeFixed");
    extern void SfHbNPCEnableGenerator(int32_t id) __asm__("NPCEnableGenerator");
    extern void SfHbSysPostMessage(int32_t msg, int32_t a, int32_t b, int32_t c, void *d, int32_t e, int32_t f, int32_t g) __asm__("SysPostMessage");
#define event ((SfHbBox **)eventArg)
    SfHbRuntime *player;
    SfHbBox *box;
    uint32_t flags;
    uint32_t type;
    int32_t spark;
    int32_t spark2;
    SfHbVec pos;

    player = sfHbInfos[sfHbPlayerOff].runtime;
    if (!sfHbReady)
        return 0;
    if (player->healthInfo->health <= 0)
        return 0;
    box = *event;
    flags = box->flags;
    type = flags & 0xFF;
    if (type == 0x14) {
        if (sfHbLevel != 0xE && sfHbLevel != 0xF) {
            if (sfHbObjPlayer->healthInfo->health > 0 && !sfHbOnFire)
                SfHbSysPostMessage(0xD, 4, 0x29A, sfHbPlayerOff, 0, 0, 0, 0);
            return 1;
        }
        if (!sfHbFence)
            return 1;
        if (sfHbTick & 3)
            return 1;
        spark = rand() % 15;
        pos.x = player->anim->frames[spark]->x;
        pos.y = player->anim->frames[spark]->y;
        pos.z = player->anim->frames[spark]->z;
        pos.y = -pos.y;
        SfHbParticleSparkFence(&pos, 0xFF8080);
        spark2 = rand() % 15;
        if (spark != spark2) {
            pos.x = player->anim->frames[spark2]->x;
            pos.y = player->anim->frames[spark2]->y;
            pos.z = player->anim->frames[spark2]->z;
            pos.y = -pos.y;
            SfHbParticleSparkFence(&pos, 0xFF8080);
        }
        SfHbDamageGOBJ(-1, -1, player->id, box->data, 0x10);
        return 1;
    }
    if (type == 0x11 || type == 0x18) {
        if (flags & 0x200) {
            box->flags = flags & ~0x200;
            if (type == 0x11) {
                SfHbCASRequestAction(player->id, 0x37);
                return 1;
            }
            SfHbCASRequestAction(player->id, 0x38);
            return 1;
        }
        box->flags = flags | 0x200;
        if (type == 0x11) {
            SfHbCASRequestAction(player->id, 0x35);
            return 1;
        }
        SfHbCASRequestAction(player->id, 0x36);
        return 1;
    }
    if (type == 0x12) {
        if (flags & 0x200) {
            box->flags = flags & ~0x200;
            SfHbGameCameraSetModeFixed(0, 0, box->data, 0, 1);
        } else {
            box->flags = flags | 0x200;
            SfHbGameCameraSetModeFixed(1, 0, box->data, 0, 1);
        }
        return 1;
    }
    if (type == 0x10) {
        if (flags & 0x200) {
            box->flags = flags & ~0x200;
            if (box->data >= 0)
                SfHbSysPostMessage(0x13, 4, 0xFFFE, box->data, box, 0, 0, 0);
        } else {
            box->flags = flags | 0x200;
            if (box->data < 0) {
                SfHbNPCEnableGenerator(box->data & 0x7FFFFFFF);
                return 1;
            }
            SfHbSysPostMessage(0x12, 4, 0xFFFE, box->data, box, 0, 0, 0);
        }
    }
    return 1;
#undef event
}
#endif

