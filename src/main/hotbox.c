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


/* SF1 unit: claude_main_r3 part 24 of 35 */
/* 0x800834D8: TextExpirePersistentStrings (retail inventory name). When the persistent-string expiry tick is due (or the system is not playing), cancels the pending sub_80086830 interrupt, posts message 31 and re-arms the tick. Match-main round 3, reconstructed from the US retail executable. */
void TextExpirePersistentStrings(void)
{
    extern uint32_t gSystemTick[];
    extern uint32_t SfWord_80116828;
    extern void sub_80086830(void);
    int32_t playing = (uint8_t)SfSysStateIsPlaying_80016160();
    uint32_t tick = gSystemTick[0];
    uint32_t next = SfWord_80116828;

    if ((tick + 1 < next && !playing) || next < tick) {
        if (SfWord_80116828 != (uint32_t)-1)
            EGSDisplayQueueInterrupt((uint32_t)(uintptr_t)sub_80086830, 0, 0);
        SysPostMessage(31, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
        SfWord_80116828 = gSystemTick[0] + 1;
    }
}


/* SF1 unit: text part 2 of 3 */
/* US 1.0 tests the generation before checking the slot limit. */
SfAddress SfTextLookupStringHandle(uint16_t handle)
{
    int32_t slot = (uint8_t)handle;
    int32_t generation = handle >> 8;
    SfAddress record = SF_TEXT_RECORD_BASE + 28 * slot;
    if (generation != SF_TEXT_BYTE(record + 21))
        return 0;
    return slot < 40 ? record : 0;
}


/* SF1 unit: demo_map_matches part 120 of 270 */
/* 0x800835C8: TextAlignStringLines (authored name; counterpart is an unnamed static text helper in the prototype (UnfilteredSyphon text.c func_80082CE8)). Re-aligns a text string's 44-byte characters line by line: for each run of increasing x, shifts the run so it is right-aligned (flag 0x40), centred (flag 8) or left-aligned to the string's x offset. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TextAlignStringLines(uint8_t *string)
{
    typedef struct SfTextChar {
        uint8_t opaque00[4];
        int16_t x;
        uint8_t opaque06[2];
        uint16_t w;
        uint8_t opaque0a[34];
    } SfTextChar;
    typedef struct SfTextString {
        SfTextChar *chars;
        uint8_t opaque04[8];
        uint16_t length;
        int16_t xOffset;
        uint8_t opaque10[4];
        uint8_t flags;
    } SfTextString;
    SfTextString *text = (SfTextString *)string;
    SfTextChar *start = text->chars;
    SfTextChar *end;
    int32_t offset;

    for (end = start; start < &text->chars[text->length]; end++) {
        while (end[1].x > end->x && end < &text->chars[text->length - 1]) {
            end++;
        }
        if (text->flags & 0x40) {
            offset = text->xOffset - (end->x + end->w);
        } else if (text->flags & 8) {
            offset = text->xOffset - (((end->x + end->w) - start->x) / 2 + start->x);
        } else {
            offset = text->xOffset - start->x;
        }
        if (offset != 0) {
            for (; start <= end; start++) {
                start->x += offset;
            }
        } else {
            start = end + 1;
        }
    }
}
#endif


/* SF1 unit: claude_main_r3 part 26 of 35 */
/* 0x80083750: TextMoveStringChain (retail inventory name). Moves a text string chain: stores the new x through TextAlignStringLines, sets the first sprite y and shifts the other sprites of every string in the chain by the same delta. Match-main round 3, reconstructed from the US retail executable. */
void TextMoveStringChain(uint8_t *text, int32_t x, int32_t y)
{
    typedef struct SfTmSprite {
        uint8_t pad00[6];
        int16_t y;
        uint8_t pad08[36];
    } SfTmSprite;
    typedef struct SfTmText {
        SfTmSprite *sprites;
        uint8_t pad04[8];
        uint16_t count;
        int16_t x;
        uint8_t pad10[8];
        struct SfTmText *next;
    } SfTmText;
    extern void TextAlignStringLines(uint8_t *text, int32_t x);
    SfTmText *t = (SfTmText *)text;
    int32_t delta;
    int32_t i;

    t->x = x;
    delta = y - t->sprites->y;
    TextAlignStringLines(text, x);
    t->sprites->y = y;
    for (; t != 0; t = t->next)
        for (i = 1; i < t->count; i++)
            t->sprites[i].y += delta;
}


/* SF1 unit: demo_map_matches part 122 of 270 */
/* 0x80083800: TextClipSegmentX (authored name; retail-only routine, absent from both MAPs). Clips a two-endpoint screen segment against the text window's horizontal bounds (x 134 and -150): rejects it when both endpoints lie outside the same bound or outside the -88..72 y range, otherwise slides each outside endpoint along the segment onto the bound; returns 1 if anything remains visible. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t TextClipSegmentX(int32_t *p0, int32_t *p1, int32_t *delta, int32_t *codes)
{
    int32_t dx = 0;
    int32_t dy = 0;
    int32_t i;
    int32_t *p;
    int32_t j;

    for (i = 0; i < 2; i++) {
        p = p1;
        if (i == 0) {
            p = p0;
        }
        j = !i;
        if (delta[0] == 0) {
            continue;
        }
        if ((codes[i] & 2) && !(codes[j] & 2)) {
            dx = p[0] - 134;
            dy = delta[1] * dx / delta[0];
            p[0] -= dx;
            p[1] -= dy;
        }
        if ((codes[i] & 1) && !(codes[j] & 1)) {
            dx = p[0] + 150;
            dy = delta[1] * dx / delta[0];
            p[0] -= dx;
            p[1] -= dy;
        }
        if (p[1] < -88 || p[1] > 72) {
            p[0] += dx;
            p[1] += dy;
            return 0;
        }
    }
    return 1;
}
#endif

/* 0x8008398C: TextClipSegmentY (authored name; retail-only routine, absent from both MAPs). Vertical twin of TextClipSegmentX: clips the segment against y 72 and -88 (rejecting it outside the -150..134 x range) and slides each outside endpoint onto the bound; returns 1 if anything remains visible. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t TextClipSegmentY(int32_t *p0, int32_t *p1, int32_t *delta, int32_t *codes)
{
    int32_t dy = 0;
    int32_t dx = 0;
    int32_t i;
    int32_t *p;
    int32_t j;

    for (i = 0; i < 2; i++) {
        p = p1;
        if (i == 0) {
            p = p0;
        }
        j = !i;
        if (delta[1] == 0) {
            continue;
        }
        if ((codes[i] & 8) && !(codes[j] & 8)) {
            dy = p[1] - 72;
            dx = delta[0] * dy / delta[1];
            p[0] -= dx;
            p[1] -= dy;
        }
        if ((codes[i] & 4) && !(codes[j] & 4)) {
            dy = p[1] + 88;
            dx = delta[0] * dy / delta[1];
            p[0] -= dx;
            p[1] -= dy;
        }
        if (p[0] < -150 || p[0] > 134) {
            p[0] += dx;
            p[1] += dy;
            return 0;
        }
    }
    return 1;
}
#endif


/* SF1 unit: demo_map_matches part 219 of 270 */
/* Retail 0x80083B1C, 732 bytes. Screen-segment clipping coordinator, kept
 * under its authored address name because no original MAP identity is known.
 * Builds two endpoint outcodes for x -150..134 and y -88..72. It computes
 * the three coordinate differences, calls the existing clipping helpers and,
 * for a single shared outside edge, collapses the two screen endpoints in
 * the original order. Zero or unhandled shared masks run both helpers; their
 * return values are intentionally ignored. Only x/y are copied on collapse.
 * The four-word difference vector retains its unwritten fourth component.
 * Local names and vector views are authored; original source attribution is
 * unknown. Reconstructed independently from the US retail executable.
 * The native draft implementation remains unchanged. */
#ifdef SF_PS1_MATCHING
void TextClipSegmentToWindow(int32_t *first, int32_t *second)
{
    extern int32_t TextClipSegmentX(int32_t *, int32_t *, int32_t *, int32_t *);
    extern int32_t TextClipSegmentY(int32_t *, int32_t *, int32_t *, int32_t *);
    int32_t delta[4]; /* Only the three observed coordinate differences are written. */
    int32_t flags[2] = { 0, 0 };
    int32_t i;
    int32_t *point;
    for (i = 0; i < 2; i++) {
        point = second;
        if (i == 0) point = first;
        if (point[0] > 134) flags[i] |= 2;
        if (point[0] < -150) flags[i] |= 1;
        if (point[1] > 72) flags[i] |= 8;
        if (point[1] < -88) flags[i] |= 4;
    }
    if (!flags[0] && !flags[1]) return;
    delta[0] = first[0]-second[0];
    delta[1] = first[1]-second[1];
    delta[2] = first[2]-second[2];
    if ((flags[0] & flags[1]) != 0) {
        switch (flags[0] & flags[1]) {
        case 4:
            TextClipSegmentX(first, second, delta, flags);
            if (first[1]<second[1]) {
                first[1]=second[1];
                first[0]=second[0];
            }
            else if (first[1]>second[1]) {
                second[1]=first[1];
                second[0]=first[0];
            }
            return;
        case 8:
            TextClipSegmentX(first, second, delta, flags);
            if (first[1]>second[1]) {
                first[1]=second[1];
                first[0]=second[0];
            }
            else if (first[1]<second[1]) {
                second[1]=first[1];
                second[0]=first[0];
            }
            return;
        case 1:
            TextClipSegmentY(first, second, delta, flags);
            if (first[0]<second[0]) {
                first[1]=second[1];
                first[0]=second[0];
            }
            else if (first[0]>second[0]) {
                second[1]=first[1];
                second[0]=first[0];
            }
            return;
        case 2:
            TextClipSegmentY(first, second, delta, flags);
            if (first[0]>second[0]) {
                first[1]=second[1];
                first[0]=second[0];
            }
            else if (first[0]<second[0]) {
                second[1]=first[1];
                second[0]=first[0];
            }
            return;
        default: break;
        }
    }
    TextClipSegmentX(first, second, delta, flags);
    TextClipSegmentY(first, second, delta, flags);
}
#endif


/* SF1 unit: claude_main_r13 part 2 of 3 */
/* 0x80083DF8: TextPlaceObjectLabel (prototype text.c func_80082F20, a static with no MAP entry; called by TextAnimateWindowStrings for strings with flag 2). Places a pointer-text label on an object: projects the object's anchor (NPCs in state 2: the head bone and the frame position nudged by the frame up column / 128, hidden (sub_80086050) and 0 returned when the NPC has no marker flag 0x200; other modelled objects: the box centre bottom and top through the anim frame, then shifted by the frame position; objects without a model: the record position), clips the two points (TextClipSegmentToWindow), clamps the label to the screen, right-justifies it past x 142 with a shortened pointer (flag 0x40), and while the string is live lays out and links the two pointer lines in SfTextLines (unlinks them off-screen, extending a young string's end tick), then moves the string (TextMoveStringChain). Retail returns endTick > gSystemTick. Two prototype constructs are taken as-is: the record address written gobj->id * sizeof + (uint32_t)gameObjectsInfo (natural &gameObjectsInfo[id]: 521/522, addu operand order) and the line pair test through l1 = &line[1], l1[-1].tag (plain line[0]: 453/522). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/text.c, used with the author's permission) as orientation. PS1-only: host builds keep their xport definition. */
#ifdef SF_PS1_MATCHING
int32_t TextPlaceObjectLabel(void *string, int32_t index)
{
    typedef struct SfTpVec { int32_t vx, vy, vz, pad; } SfTpVec;
    typedef struct SfTpChar { uint8_t pad00[4]; int16_t x; uint8_t pad06[2]; uint16_t w; uint8_t pad0A[10]; uint8_t r, g, b; uint8_t pad17[21]; } SfTpChar;
    typedef struct SfTpString {
        SfTpChar *chars;
        uint32_t startTick;
        uint32_t endTick;
        uint16_t length;
        uint8_t pad0E[6];
        uint8_t flags;
        uint8_t pad15;
        uint16_t speed;
    } SfTpString;
    typedef struct SfTpLine { int32_t tag; uint8_t pad04[8]; uint32_t color; uint32_t xy0; uint32_t xy1; } SfTpLine;
    typedef struct SfTpFrame { int16_t m[3][3]; int16_t pad; int32_t x, y, z; } SfTpFrame;
    typedef struct SfTpBone { uint8_t pad00[20]; int32_t x, y, z; } SfTpBone;
    typedef struct SfTpSkel { SfTpFrame *frame; uint8_t pad04[52]; SfTpBone *head; } SfTpSkel;
    typedef struct SfTpModel { SfTpVec min; SfTpVec max; } SfTpModel;
    typedef struct SfTpAnim { int32_t active; uint8_t pad04[8]; SfTpBone *frame; SfTpModel *model; uint8_t pad14[4]; SfTpSkel *skel; } SfTpAnim;
    typedef struct SfTpNpc { uint8_t pad00[32]; uint32_t flags; } SfTpNpc;
    typedef struct SfTpGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[4]; SfTpAnim *anim; uint8_t pad0C[16]; SfTpNpc *npc; uint8_t pad20[2]; uint8_t npcState; } SfTpGobj;
    typedef struct SfTpInfo { int32_t model; uint8_t pad04[20]; int32_t t[3]; uint8_t pad24[16]; SfTpGobj *runtime; uint8_t pad38[20]; } SfTpInfo;
    typedef struct SfTpModelData { uint8_t hasModel; } SfTpModelData;
    typedef struct SfTpModelInfo { uint8_t pad00[4]; SfTpModelData *data; uint8_t pad08[12]; } SfTpModelInfo;
    extern SfTpInfo *sfTpInfo_ __asm__("gameObjectsInfo");
    extern SfTpModelInfo *sfTpModelInfo_ __asm__("gameObjectsModelInfo");
    extern SfTpLine sfTpLines_[] __asm__("SfTextLines");
    extern uint32_t gSystemTick;
    extern void *sfTpCamera_ __asm__("gCamera");
    extern void *sfTpTextCamera_ __asm__("gTextCamera");
    extern void sfTpHide_(SfTpString *s) __asm__("sub_80086050");
    extern void sfTpTransform_(SfTpVec *in, SfTpBone *frame, int32_t relative, SfTpVec *out) __asm__("EGSFrameTransformVector");
    extern void sfTpGetDisplay_(void *camera, void **display) __asm__("CameraGetDisplay");
    extern void sfTpSetup_(void *display) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern void sfTpToScreen_(SfTpVec *in, SfTpVec *out) __asm__("EGSDisplayTransformWorldToScreen");
    extern void sfTpClip_(SfTpVec *a, SfTpVec *b) __asm__("TextClipSegmentToWindow");
    extern void sfTpAddPoly_(void *camera, SfTpLine *poly) __asm__("EGSDisplayAddPoly");
    extern void sfTpDeletePoly_(void *camera, SfTpLine *poly) __asm__("EGSDisplayDeletePoly");
    extern void sfTpPlace_(SfTpString *s, int32_t x, int32_t y) __asm__("TextMoveStringChain");
#define HALF(x) ((x) >= 0 ? (x) >> 1 : -(-(x) >> 1))
    SfTpString *s = string;
    SfTpVec pos;
    SfTpVec head;
    SfTpVec mid;
    SfTpVec at;
    void *display;
    SfTpChar *chars;
    SfTpGobj *gobj;
    SfTpFrame *frame;
    SfTpModel *model;
    SfTpInfo *info;
    SfTpLine *line;
    int32_t bone;
    int32_t width;
    int32_t arrow;
    int32_t x;
    int32_t t;
    uint32_t color;

    bone = 0;
    chars = s->chars;
    gobj = sfTpInfo_[s->speed].runtime;
    line = &sfTpLines_[index * 2];
    info = (SfTpInfo *)(gobj->id * sizeof(SfTpInfo) + (uint32_t)sfTpInfo_);
    if (sfTpModelInfo_[info->model].data->hasModel) {
        if (gobj->npcState == 2) {
            if (!(gobj->npc->flags & 0x200)) {
                if (s->endTick > gSystemTick) {
                    sfTpHide_(s);
                }
                return 0;
            }
            head.vx = gobj->anim->skel->head->x;
            head.vy = gobj->anim->skel->head->y;
            head.vz = gobj->anim->skel->head->z;
            head.vy = -head.vy;
            frame = gobj->anim->skel->frame;
            pos.vx = frame->x;
            pos.vy = frame->y;
            pos.vz = frame->z;
            pos.vy = -pos.vy;
            pos.vx -= frame->m[0][1] / 128;
            pos.vy += frame->m[1][1] / 128;
            pos.vz -= frame->m[2][1] / 128;
            bone = 1;
        } else {
            if (gobj->anim->active == 0) {
                return 0;
            }
            model = gobj->anim->model;
            pos.vx = head.vx = (model->min.vx + model->max.vx) / 2;
            pos.vy = -model->min.vy;
            head.vy = -model->max.vy;
            pos.vz = head.vz = (model->min.vz + model->max.vz) / 2;
            sfTpTransform_(&pos, gobj->anim->frame, 0, &pos);
            sfTpTransform_(&head, gobj->anim->frame, 0, &head);
            sfTpGetDisplay_(sfTpCamera_, &display);
            sfTpSetup_(display);
            mid.vx = gobj->anim->frame->x;
            mid.vy = gobj->anim->frame->y;
            mid.vz = gobj->anim->frame->z;
            mid.vy = -mid.vy;
            pos.vx = mid.vx + pos.vx;
            pos.vy = mid.vy + pos.vy;
            pos.vz = mid.vz + pos.vz;
            head.vx = mid.vx + head.vx;
            head.vy = mid.vy + head.vy;
            head.vz = mid.vz + head.vz;
        }
        sfTpToScreen_(&pos, &pos);
        sfTpToScreen_(&head, &head);
    } else {
        pos.vx = info->t[0];
        pos.vy = info->t[1];
        pos.vz = info->t[2];
        sfTpToScreen_(&pos, &pos);
        head.vx = pos.vx;
        head.vy = pos.vy;
        head.vz = pos.vz;
    }
    if (pos.vz > 0 || head.vz > 0) {
        pos.vz = head.vz = head.vz < pos.vz ? pos.vz : head.vz;
        width = chars[s->length - 1].x + chars[s->length - 1].w - chars[0].x;
        if (pos.vx != head.vx || pos.vy != head.vy) {
            sfTpClip_(&pos, &head);
        }
        if (bone) {
            mid.vx = pos.vx;
            mid.vy = pos.vy;
            mid.vz = pos.vz;
        } else {
            mid.vx = pos.vx + head.vx;
            mid.vy = pos.vy + head.vy;
            mid.vz = pos.vz + head.vz;
            mid.vx = HALF(mid.vx);
            mid.vy = HALF(mid.vy);
            mid.vz = HALF(mid.vz);
        }
        at.vy = mid.vy + 8;
        at.vy = at.vy < -80 ? -80 : at.vy;
        at.vy = at.vy <= 80 ? at.vy : 80;
        if (mid.vx + (t = width + 8) > 142) {
            x = 150 - mid.vx;
            arrow = x * 6 / (width + 16);
            at.vx = 142;
            if (arrow < 0) {
                arrow = 0;
            }
            x = width * x / (width + 16);
            if (x < 0) {
                x = 0;
            }
            x = 142 - x;
            s->flags |= 0x40;
        } else {
            s->flags &= ~0x40;
            if (mid.vx + 8 < -142) {
                at.vx = -142;
            } else {
                at.vx = mid.vx + 8;
            }
            x = at.vx;
            arrow = 6;
        }
        if (s->endTick > gSystemTick) {
            line[0].xy0 = (uint16_t)mid.vx | (-mid.vy << 16);
            line[0].xy1 = (x & 0xFFFF) | (-at.vy << 16);
            line[1].xy0 = ((x + arrow) & 0xFFFF) | (-at.vy << 16);
            line[1].xy1 = ((x - (6 - arrow)) & 0xFFFF) | (-at.vy << 16);
            color = ((chars[0].b << 16) + (chars[0].g << 8) + chars[0].r) | 0x40000000;
            line[1].color = color;
            line[0].color = color;
            {
                SfTpLine *l1 = &line[1];
                if (l1[-1].tag == 0) {
                    sfTpAddPoly_(sfTpTextCamera_, &line[0]);
                    sfTpAddPoly_(sfTpTextCamera_, l1);
                }
            }
        }
        at.vy += 8;
    } else {
        if (gSystemTick - s->startTick < 100 && s->endTick < 0xFFFFFFFF) {
            s->endTick++;
        }
        at.vy = 300;
        if (line[0].tag != 0) {
            sfTpDeletePoly_(sfTpTextCamera_, &line[0]);
            sfTpDeletePoly_(sfTpTextCamera_, &line[1]);
        }
    }
    sfTpPlace_(s, at.vx, -at.vy);
    return s->endTick > gSystemTick;
#undef HALF
}
#endif


/* SF1 unit: demo_map_matches part 70 of 270 */
/* 0x80084620: TextDeleteWindowLines (authored name; counterpart unnamed in both MAPs). Deletes the display polys of the text lines from window*2 up to line 10 from the text camera. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void TextDeleteWindowLines(int32_t window)
{
    typedef struct SfTxtLine { uint32_t tag; uint8_t pad_4[20]; } SfTxtLine;
    extern SfTxtLine SfTextLines[];
    extern void *gTextCamera;
    int32_t i = window * 2;
    SfTxtLine *line = &SfTextLines[i];

    for (; i < 10; i++, line++) {
        if (line->tag) {
            EGSDisplayDeletePoly(gTextCamera, &line->tag);
        }
    }
}
#endif


/* SF1 unit: counterpart_matches part 89 of 127 */
/* 0x80084698: TextInitialize (prototype and demo MAP name). Optionally creates the text camera, resets the six text windows and the spare window, clears the 40 text string records and the marker list, initialises the 120 text sprites, builds the ten text lines and the retail-only backdrop polygon. Defined void here (retail leaves 3 in v0); the shared declaration still says int32_t. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TextInitialize(int32_t createCamera)
{
    typedef struct SfTxtParams { int32_t v[4]; } SfTxtParams;
    typedef struct SfTxtWindow {
        uint32_t flags;
        uint8_t r, g, b;
        int8_t yAdjust;
        int16_t x, y, w, h;
        void *strings;
    } SfTxtWindow;
    typedef struct SfTxtString {
        void *chars;
        int32_t startTick;
        int32_t endTick;
        uint16_t length;
        uint8_t pad_e[6];
        uint8_t flags;
        uint8_t pad_15[3];
        void *next;
    } SfTxtString;
    typedef struct SfTxtLine { uint32_t tag; uint8_t pad_4[20]; } SfTxtLine;
    typedef struct SfTxtPoly { uint32_t tag; int32_t mode; } SfTxtPoly;
    extern SfTxtParams SfTextCameraParamsInit;
    extern uint8_t SfTextCameraView;
    extern void *gTextCamera;
#ifdef SF_PS1_MATCHING
    extern void *SfTextCameraAddress[];
#define SF_TIN_CAMERA_ADDRESS SfTextCameraAddress
#define SF_TIN_RECORDS sf_text_string_records
#else
#define SF_TIN_CAMERA_ADDRESS (&gTextCamera)
#define SF_TIN_RECORDS ((uint8_t *)sf_draft_guest_ptr(SF_TEXT_RECORD_BASE))
#endif
    extern SfTxtLine SfTextLines[];
    extern SfTxtPoly SfTextBackdropPoly[];
    extern uint8_t SfTextSprites[];
    extern uint8_t SfTextWindows[];
    extern uint32_t SfWord_801160D8;
    extern int32_t SfWord_801160D0;
    extern int16_t SfHalf_801160D4;
    extern int32_t SfWord_80116828;
    extern int32_t EGSCameraCreate(int32_t a0, SfTxtParams *params, int32_t a2, void *view, int32_t a4, int32_t a5, int32_t a6, void **camera);
    extern void sub_800848D4(uint8_t *sprites, int32_t count);
    SfTxtParams params = SfTextCameraParamsInit;
    SfTxtWindow *w;
    SfTxtString *s;
    int32_t i;

    w = (SfTxtWindow *)SfTextWindows;
    s = (SfTxtString *)SF_TIN_RECORDS;
    if (createCamera) {
        EGSCameraCreate(0, &params, 1, &SfTextCameraView, 4, 2, 0, SF_TIN_CAMERA_ADDRESS);
        ((uint16_t *)gTextCamera)[3] |= 1;
    }
    SfWord_801160D0 = 0;
    SfHalf_801160D4 = 0;
    SfWord_80116828 = -1;
    for (i = 0; i < 6; i++, w++) {
        w->y = 0;
        w->x = 0;
        w->h = 0;
        w->w = 0;
        w->strings = 0;
        w->flags = 0;
        w->b = 0x80;
        w->g = 0x80;
        w->r = 0x80;
        w->yAdjust = 0;
    }
    w->x = -0x7A;
    w->y = 0x5A;
    w->w = 0xD2;
    w->h = 0x3C;
    w->strings = 0;
    w->b = 0x80;
    w->g = 0x80;
    w->r = 0x80;
    w->yAdjust = 0;
    w[1].strings = 0;
    w->flags |= 4;
    for (i = 0; i < 40; i++, s++) {
        s->length = 0;
        s->endTick = 0;
        s->startTick = 0;
        s->chars = 0;
        s->next = 0;
        s->flags = 0;
    }
    SfWord_801160D8 = 0;
    sub_800848D4(SfTextSprites, 120);
    for (i = 0; i < 10; i++) {
        EGSDisplayBuildLineF((uint32_t)(uintptr_t)&SfTextLines[i], 0, 0x4000400, 0x4000400);
        SfTextLines[i].tag = 0;
    }
    EGSDisplayBuildPoly4F((uint32_t)(uintptr_t)SfTextBackdropPoly, 0x503028, 0x4000400, 0x4000400, 0x4000400, 0x4000400);
    SfTextBackdropPoly[0].tag = 0;
    SfTextBackdropPoly[0].mode = 3;
}

