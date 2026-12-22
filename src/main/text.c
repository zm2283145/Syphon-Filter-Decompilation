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
        if (p[1] < -88 - SF_HUD_VERTICAL_OFFSET || p[1] > 72 + SF_HUD_VERTICAL_OFFSET) {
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
            dy = p[1] - (72 + SF_HUD_VERTICAL_OFFSET);
            dx = delta[0] * dy / delta[1];
            p[0] -= dx;
            p[1] -= dy;
        }
        if ((codes[i] & 4) && !(codes[j] & 4)) {
            dy = p[1] + (88 + SF_HUD_VERTICAL_OFFSET);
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
        if (point[1] > 72 + SF_HUD_VERTICAL_OFFSET) flags[i] |= 8;
        if (point[1] < -88 - SF_HUD_VERTICAL_OFFSET) flags[i] |= 4;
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
/* 0x80083DF8: TextPlaceObjectLabel (prototype text.c func_80082F20, a static with no MAP entry; called by TextAnimateWindowStrings for strings with flag 2). Places a pointer-text label on an object: projects the object's anchor (NPCs in state 2: the head bone and the frame position nudged by the frame up column / 128, hidden (TextExpireStringChain) and 0 returned when the NPC has no marker flag 0x200; other modelled objects: the box centre bottom and top through the anim frame, then shifted by the frame position; objects without a model: the record position), clips the two points (TextClipSegmentToWindow), clamps the label to the screen, right-justifies it past x 142 with a shortened pointer (flag 0x40), and while the string is live lays out and links the two pointer lines in SfTextLines (unlinks them off-screen, extending a young string's end tick), then moves the string (TextMoveStringChain). Retail returns endTick > gSystemTick. Two prototype constructs are taken as-is: the record address written gobj->id * sizeof + (uint32_t)gameObjectsInfo (natural &gameObjectsInfo[id]: 521/522, addu operand order) and the line pair test through l1 = &line[1], l1[-1].tag (plain line[0]: 453/522). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/text.c, used with the author's permission) as orientation. PS1-only: host builds keep their xport definition. */
#ifdef SF_PS1_MATCHING
int32_t TextPlaceObjectLabel(void *string, int32_t index)
{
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
    typedef struct SfTpModel { SfGteVector min; SfGteVector max; } SfTpModel;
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
    extern void sfTpHide_(SfTpString *s) __asm__("TextExpireStringChain");
    extern void sfTpTransform_(SfGteVector *in, SfTpBone *frame, int32_t relative, SfGteVector *out) __asm__("EGSFrameTransformVector");
    extern void sfTpGetDisplay_(void *camera, void **display) __asm__("CameraGetDisplay");
    extern void sfTpSetup_(void *display) __asm__("EGSDisplaySetupTransformWorldToScreen");
    extern void sfTpToScreen_(SfGteVector *in, SfGteVector *out) __asm__("EGSDisplayTransformWorldToScreen");
    extern void sfTpClip_(SfGteVector *a, SfGteVector *b) __asm__("TextClipSegmentToWindow");
    extern void sfTpAddPoly_(void *camera, SfTpLine *poly) __asm__("EGSDisplayAddPoly");
    extern void sfTpDeletePoly_(void *camera, SfTpLine *poly) __asm__("EGSDisplayDeletePoly");
    extern void sfTpPlace_(SfTpString *s, int32_t x, int32_t y) __asm__("TextMoveStringChain");
#define HALF(x) ((x) >= 0 ? (x) >> 1 : -(-(x) >> 1))
    SfTpString *s = string;
    SfGteVector pos;
    SfGteVector head;
    SfGteVector mid;
    SfGteVector at;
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
        at.vy = at.vy < (-SF_LETTERBOX_HEIGHT / 2) ? (-SF_LETTERBOX_HEIGHT / 2) : at.vy;
        at.vy = at.vy <= SF_LETTERBOX_HEIGHT / 2 ? at.vy : SF_LETTERBOX_HEIGHT / 2;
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


/* SF1 unit: counterpart_matches part 90 of 128 */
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
    extern void TextSpriteInitialize(uint8_t *sprites, int32_t count);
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
    w->y = SF_TEXT_WINDOW_Y;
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
    TextSpriteInitialize(SfTextSprites, 120);
    for (i = 0; i < 10; i++) {
        EGSDisplayBuildLineF((uint32_t)(uintptr_t)&SfTextLines[i], 0, 0x4000400, 0x4000400);
        SfTextLines[i].tag = 0;
    }
    EGSDisplayBuildPoly4F((uint32_t)(uintptr_t)SfTextBackdropPoly, 0x503028, 0x4000400, 0x4000400, 0x4000400, 0x4000400);
    SfTextBackdropPoly[0].tag = 0;
    SfTextBackdropPoly[0].mode = 3;
}

/* SF1 unit: claude_main_r6 part 2 of 2 */
/* 0x800848D4: TextSpriteInitialize (prototype MAP name and US INIT import; UnfilteredSyphon text.c). Initialises count 44-byte text glyph sprites (attribute, 8-pixel height, texture page 13, CLUT 0x300/0x1E3, unit scale, cleared links) and marks each semi-transparent through EGSTextureSetSpriteTransparency. Walking the byte pointer parameter itself (no typed local copy) gives retail's 48-byte frame without the upstream draft's unused local. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in. */
#ifdef SF_PS1_MATCHING
void TextSpriteInitialize(uint8_t *spritesPtr, int32_t count)
{
    typedef struct SfTsChar {
        uint32_t attribute;
        uint8_t pad04[6];
        int16_t h;
        int16_t tpage;
        uint8_t pad0e[2];
        int16_t cx;
        int16_t cy;
        uint8_t r;
        uint8_t g;
        uint8_t b;
        uint8_t pad17;
        int16_t mx;
        int16_t my;
        int16_t scalex;
        int16_t scaley;
        int32_t rotate;
        int32_t unk24;
        int32_t unk28;
    } SfTsChar;

    for (count--; count != -1; count--) {
        ((SfTsChar *)spritesPtr)->attribute = 0x1000000;
        ((SfTsChar *)spritesPtr)->h = 8;
        ((SfTsChar *)spritesPtr)->tpage = 0xD;
        ((SfTsChar *)spritesPtr)->cx = 0x300;
        ((SfTsChar *)spritesPtr)->mx = 0;
        ((SfTsChar *)spritesPtr)->my = 0;
        ((SfTsChar *)spritesPtr)->cy = 0x1E3;
        ((SfTsChar *)spritesPtr)->r = 0;
        ((SfTsChar *)spritesPtr)->g = 0;
        ((SfTsChar *)spritesPtr)->b = 0;
        ((SfTsChar *)spritesPtr)->rotate = 0;
        ((SfTsChar *)spritesPtr)->scalex = 0x1000;
        ((SfTsChar *)spritesPtr)->scaley = 0x1000;
        ((SfTsChar *)spritesPtr)->unk24 = 0;
        ((SfTsChar *)spritesPtr)->unk28 = 0;
        EGSTextureSetSpriteTransparency((SfSprite *)spritesPtr, 1);
        spritesPtr += sizeof(SfTsChar);
    }
}
#endif

/* SF1 unit: main_a_retail part 123 of 278 */
/* TextAddWindow: retail 0x80084998, 448 bytes; prototype 0x800838AC (SIPHON.MAP). */
uint8_t TextAddWindow(int16_t x, int16_t y, int16_t width, int16_t height)
{
    extern uint32_t gSystemTick[];
    extern uint8_t SfTextWindows[];
    extern void iTextDeleteString(void *string);
    typedef struct Window {
        uint32_t flags;
        uint8_t color[3], unknown_07;
        int16_t x, y, width, height;
        uint32_t strings;
    } Window;
    typedef struct Node {
        uint8_t *value;
        uint32_t opaque_04;
        struct Node *next;
    } Node;
    Window *window = (Window *)SfTextWindows;
    int32_t index;
    for (index = 0; index < 6; ++index, ++window) {
        if (window->x == x && window->y == y && window->width == width && window->height == height) {
            Node *node;
            window->flags |= 3;
            if (window->strings) {
                node = (Node *)(uintptr_t)window->strings;
                do {
                    uint8_t *string = node->value;
                    if (gSystemTick[0] >= *(uint32_t *)(string + 8)) {
                        Node *next = node->next;
                        iTextDeleteString(string);
                        EGSListRemove(&window->strings, (uint32_t)(uintptr_t)node);
                        node = next;
                    } else
                        node = node->next;
                } while (node);
            }
            window->unknown_07 = 0;
            return (uint8_t)index;
        }
    }
    window = (Window *)SfTextWindows;
    index = 0;
    while ((window->flags & 1) && index < 6) {
        ++window;
        ++index;
    }
    if (index >= 6)
        return 255;
    window->color[0] = window->color[1] = window->color[2] = 0x80;
    window->x = x;
    window->y = y;
    window->width = width;
    window->height = height;
    window->unknown_07 = 0;
    window->flags = 3;
    return (uint8_t)index;
}


/* SF1 unit: counterpart_matches part 65 of 128 */
/* 0x80084B58: iTextRemoveWindow (prototype and demo MAP name). Deletes every string attached to one of the first six text windows, or clears its active bit when it has none. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t iTextRemoveWindow(uint32_t *window)
{
    extern uint8_t SfTextWindows[];
    extern void TextExpireStringChain(SfAddress text);
    typedef struct SfTextNode {
        SfAddress text;
        uint32_t unknown_04;
        struct SfTextNode *next;
    } SfTextNode;
    SfTextNode *node;

    if (window >= (uint32_t *)(SfTextWindows + 120)) {
        return 0;
    }
    if (window[4] != 0) {
        node = (SfTextNode *)(uintptr_t)window[4];
        while (node != 0) {
            TextExpireStringChain(node->text);
            node = node->next;
        }
    } else {
        window[0] &= ~1;
    }
    return 1;
}

/* 0x80086018: TextRemoveString (prototype and demo MAP name). Deletes a text string by handle and refreshes the text state. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TextRemoveString(int32_t id)
{
    extern SfAddress SfTextLookupStringHandle(uint16_t handle);
    extern void TextExpireStringChain(SfAddress text);
    extern void TextExpirePersistentStrings(void);
    SfAddress text;

    text = SfTextLookupStringHandle(id);
    if (text != 0) {
        TextExpireStringChain(text);
        TextExpirePersistentStrings();
    }
}

/* 0x80086208: TextMoveString (prototype and demo MAP name: the slot between TextStringMakeNoise and TextSetStringJustification). Moves a text string by handle. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TextMoveString(int32_t id, int32_t a, int32_t b)
{
    extern SfAddress SfTextLookupStringHandle(uint16_t handle);
    extern void TextMoveStringChain(SfAddress text, int32_t a, int32_t b);
    SfAddress text;

    text = SfTextLookupStringHandle(id);
    if (text != 0) {
        TextMoveStringChain(text, a, b);
    }
}

/* 0x80086254: TextSetStringJustification (prototype and demo MAP name). Sets the left, centre or default justification bits of a text string and refreshes it. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void TextSetStringJustification(int32_t id, int32_t mode)
{
    extern SfAddress SfTextLookupStringHandle(uint16_t handle);
    extern void TextAlignStringLines(uint8_t *text);
    uint8_t *text;

    text = (uint8_t *)(uintptr_t)SfTextLookupStringHandle(id);
    if (text == 0) {
        return;
    }
    if (mode == 0) {
        text[20] = (text[20] | 0x08) & 0xBF;
    } else if (mode == 1) {
        text[20] = (text[20] | 0x40) & 0xF7;
    } else {
        text[20] &= 0xB7;
    }
    TextAlignStringLines(text);
}


/* SF1 unit: main_a_retail part 37 of 278 */
/* TextRemoveWindow: retail 0x80084BD8, 88 bytes; prototype 0x80083AF4 (SIPHON.MAP). */
uint32_t TextRemoveWindow(uint32_t index)
{
    extern uint8_t SfTextWindows[];
    typedef struct Window {
        uint32_t flags;
        uint8_t opaque_04[16];
    } Window;
    extern uint32_t iTextRemoveWindow(void *window);
    uint8_t slot = (uint8_t)index;
    Window *window;
    if (slot >= 7)
        window = 0;
    else
        window = (Window *)SfTextWindows + slot;
    if (window != 0)
        return (uint8_t)iTextRemoveWindow(window);
    return 0;
}


/* SF1 unit: counterpart_matches part 38 of 128 */
/* 0x80084C30: TextRemoveWindowNow (prototype MAP name). Deletes every string attached to a text window, clears its flags and
   refreshes the window state. */
int32_t TextRemoveWindowNow(uint32_t index)
{
    extern uint8_t SfTextWindows[];
    extern void iTextDeleteString(void *string);
    extern void TextExpirePersistentStrings(void);
    typedef struct Window {
        uint32_t flags;
        uint8_t opaque_04[12];
        uint32_t strings;
    } Window;
    uint8_t slot = (uint8_t)index;
    Window *window;
    if (slot >= 7)
        window = 0;
    else
        window = (Window *)SfTextWindows + slot;
    if (window == 0)
        return 0;
    while (window->strings != 0) {
        iTextDeleteString((void *)(uintptr_t)*(uint32_t *)(uintptr_t)window->strings);
        EGSListRemove(&window->strings, window->strings);
    }
    window->flags = 0;
    TextExpirePersistentStrings();
    return 1;
}


/* SF1 unit: main_a_retail part 29 of 278 */
/* TextSetWindowJustification: retail 0x80084CC0, 176 bytes; prototype 0x80083BD8 (SIPHON.MAP). */
void TextSetWindowJustification(uint32_t index, int32_t justification)
{
    extern uint8_t SfTextWindows[];
    typedef struct Window {
        uint32_t flags;
        uint8_t opaque_04[16];
    } Window;
    uint8_t slot = (uint8_t)index;
    Window *window;
    if (slot >= 7)
        window = 0;
    else
        window = (Window *)SfTextWindows + slot;
    if (window != 0) {
        switch (justification) {
        case 0:
            window->flags |= 4;
            window->flags &= ~8u;
            break;
        case -1:
            window->flags &= ~4u;
            window->flags &= ~8u;
            break;
        case 1:
            window->flags &= ~4u;
            window->flags |= 8;
            break;
        }
    }
}


/* SF1 unit: main_a_retail part 22 of 278 */
/* TextSetWindowMini: retail 0x80084D70, 96 bytes; prototype 0x80083C88 (SIPHON.MAP). */
void TextSetWindowMini(uint32_t index, uint32_t mini)
{
    extern uint8_t SfTextWindows[];
    typedef struct Window {
        uint32_t flags;
        uint8_t opaque_04[16];
    } Window;
    uint8_t slot = (uint8_t)index;
    Window *window;
    if (slot >= 7)
        window = 0;
    else
        window = (Window *)SfTextWindows + slot;
    if (window != 0) {
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
        /* These releases always clear the mini-font flag. */
        window->flags &= ~0x10u;
#else
        if ((uint8_t)mini)
            window->flags |= 0x10;
        else
            window->flags &= ~0x10u;
#endif
    }
}


/* SF1 unit: upstream_named_reuse part 29 of 30 */
uint32 TextSetWindowColor(uint8 index, sint8 red, sint8 green, sint8 blue)
{
    SfTextWindowView20 *window = sf_upstream_window_for_index(index);
    if (window)
    {
        window->color[0] = (uint8)red;
        window->color[1] = (uint8)green;
        window->color[2] = (uint8)blue;
    }
    return SF_UPSTREAM_GUEST_ADDRESS(window);
}


/* SF1 unit: demo_map_matches part 200 of 270 */
/* 0x80084E18: TextActivateAllWindows (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Shows or hides the sprites of all text windows and the marker list, then either resets the ten line endpoints or, when activating, calls TextExpirePersistentStrings. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TextActivateAllWindows(uint8_t active)
{
    typedef struct SfTaChar { uint8_t pad00[40]; uint32_t attr; } SfTaChar;
    typedef struct SfTaString { SfTaChar *chars; uint8_t pad04[8]; uint16_t length; uint8_t pad0E[6]; uint8_t flags; } SfTaString;
    typedef struct SfTaNode { SfTaString *data; uint8_t pad04[4]; struct SfTaNode *next; } SfTaNode;
    typedef struct SfTaWindow { uint32_t flags; uint8_t pad04[12]; SfTaNode *strings; } SfTaWindow;
    typedef struct SfTaLine { uint8_t pad00[16]; int32_t xy0; int32_t xy1; } SfTaLine;
    /* Seven windows are used. The eighth pass reads only the marker list,
       but the w++ step still forms a pointer to the eighth slot, so the
       window count stays unspecified here instead of claiming [7]. */
    extern SfTaWindow SfTextWindows[];
    extern SfTaNode *SfTextMarkerListAddr;
    extern SfDisplayView *gTextCamera;
    extern SfTaLine SfTextLines[10];
    extern void TextExpirePersistentStrings(void);
    SfTaWindow *w;
    SfTaNode *node;
    SfTaString *s;
    SfTaChar *ch;
    SfTaLine *line;
    int32_t i;

    for (w = SfTextWindows, i = 0; i < 8; i++, w++) {
        if (i < 7) {
            if (!(w->flags & 1)) {
                continue;
            }
            node = w->strings;
            if (active) {
                w->flags |= 2;
            } else {
                w->flags &= ~2;
            }
        } else {
            node = SfTextMarkerListAddr;
        }
        for (; node != 0; node = node->next) {
            s = node->data;
            ch = &s->chars[s->length];
            if (active) {
                s->flags &= ~0x10;
                while (s->chars < ch--) {
                    EGSDisplayAddSprite(gTextCamera, (SfDisplaySprite *)ch);
                }
            } else {
                s->flags |= 0x10;
                while (s->chars < ch--) {
                    EGSDisplayDeleteSprite(gTextCamera, (SfDisplaySprite *)ch);
                    ch->attr = 0x80000000;
                }
            }
        }
    }
    if (!active) {
        for (i = 0; i < 10; i++) {
            line = &SfTextLines[i];
            line->xy1 = 0x4000400;
            SfTextLines[i].xy0 = 0x4000400;
        }
    } else {
        TextExpirePersistentStrings();
    }
}
#endif


/* SF1 unit: game_shape_ports part 14 of 14 */
/* 0x80085024: same instruction shape as Syphon Filter 2 (SCUS-94451) Textstrlen at 0x800A6238. Name aligned by demo SIPHON.MAP sha256 a53e94af (order). */
uint32_t Textstrlen(const uint8_t *text)
{
    uint32_t c = *text;
    uint32_t count = 0;
    if (c == 0)
        return 0;
    do {
        if ((uint8_t)c != ' ' && (c - 9u) >= 2u && (uint8_t)c != '\r')
            ++count;
        ++text;
        c = *text;
    } while (c != 0);
    return count;
}

/* SF1 unit: demo_map_matches part 185 of 270 */
/* 0x8008582C: TextAddString (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Add one string to text window `window` (0-6): fetch the window's pen offsets, build the string through sub_8008507C, append its record to the window's string list and, for centred (flag 4) or right-aligned (flag 8) windows, shift it by half or all of the window width before refreshing it. Returns the string handle, or 0xFFFF on failure. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t TextAddString(uint8_t window, char *text, int32_t ticks, void *glyphs)
{
    typedef struct SfTaWindow { uint32_t flags; uint8_t rgb[4]; int16_t x, y, w, h; void *strings; } SfTaWindow;
    typedef struct SfTaString { void *chars; uint32_t start, end; uint16_t length; uint16_t xOffset; uint8_t rgb[3]; uint8_t lineHeight; uint8_t flags; uint8_t serial; uint16_t speed; struct SfTaString *next; } SfTaString;
    extern SfTaWindow sfTaWindows[7] __asm__("SfTextWindows");
    extern void sfTaOffsets(SfTaWindow *w, int16_t *x, int16_t *y) __asm__("iTextGetWindowOffsets");
    extern uint16_t sfTaBuild(SfTaWindow *w, char *text, int32_t ticks, void *glyphs, int16_t *x, int16_t *y) __asm__("sub_8008507C");
    extern SfTaString *sfTaLookup(uint16_t id) __asm__("SfTextLookupStringHandle");
    extern void sfTaAppend(void *list, void *after, void *node) __asm__("EGSListAddToEnd");
    extern void sfTaRefresh(SfTaString *s) __asm__("TextAlignStringLines");
    extern void sfTaCommit(void) __asm__("TextExpirePersistentStrings");
    SfTaWindow *w;
    SfTaString *s;
    int16_t x;
    int16_t y;
    uint16_t id;

    if (window >= 7) {
        w = 0;
    } else {
        w = &sfTaWindows[window];
    }
    if (w == 0) {
        return 0xFFFF;
    }
    sfTaOffsets(w, &x, &y);
    id = sfTaBuild(w, text, ticks, glyphs, &x, &y);
    if (id != 0xFFFF) {
        s = sfTaLookup(id);
        s->next = 0;
        sfTaAppend(&w->strings, 0, s);
        if (w->flags & 4) {
            s->flags |= 8;
            s->xOffset += w->w / 2;
            sfTaRefresh(s);
        } else if (w->flags & 8) {
            s->flags |= 0x40;
            s->xOffset += w->w;
            sfTaRefresh(s);
        }
        sfTaCommit();
    }
    return id;
}
#endif

/* 0x800859A0: TextAddStringMulti (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Add `count` strings to text window `window` as one linked block: each string is built at the running pen position with the glyph buffer advanced by the previous string's length; later strings chain onto the first and grow its line height. A failed build removes the strings already added and fills `ids` with 0xFFFF. Centred windows re-centre every line against the block's right edge; right-aligned windows shift the block to the window edge. Returns the first handle, or 0xFFFF. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t TextAddStringMulti(uint8_t window, int32_t count, char **texts, int32_t ticks, void *glyphs, uint16_t *ids)
{
    typedef struct SfTmGlyph { uint32_t attribute; int16_t x, y; uint16_t w, h; uint8_t unknown_0C[32]; } SfTmGlyph;
    typedef struct SfTmWindow { uint32_t flags; uint8_t rgb[4]; int16_t x, y, w, h; void *strings; } SfTmWindow;
    typedef struct SfTmString { SfTmGlyph *chars; uint32_t start, end; uint16_t length; uint16_t xOffset; uint8_t rgb[3]; uint8_t lineHeight; uint8_t flags; uint8_t serial; uint16_t speed; struct SfTmString *next; } SfTmString;
    extern SfTmWindow sfTmWindows[7] __asm__("SfTextWindows");
    extern void sfTmOffsets(SfTmWindow *w, int16_t *x, int16_t *y) __asm__("iTextGetWindowOffsets");
    extern uint16_t sfTmBuild(SfTmWindow *w, char *text, int32_t ticks, SfTmGlyph *glyphs, int16_t *x, int16_t *y) __asm__("sub_8008507C");
    extern SfTmString *sfTmLookup(uint16_t id) __asm__("SfTextLookupStringHandle");
    extern void sfTmAppend(void *list, void *after, void *node) __asm__("EGSListAddToEnd");
    extern void sfTmRefresh(SfTmString *s) __asm__("TextAlignStringLines");
    extern void sfTmRemove(SfTmString *s) __asm__("TextExpireStringChain");
    SfTmWindow *w;
    SfTmString *s;
    SfTmString *t;
    SfTmGlyph *last_glyph;
    int16_t x;
    int16_t y;
    uint16_t id;
    uint16_t first;
    uint16_t last;
    int32_t i;
    int32_t shift;
    int32_t edge;
    int32_t right;
    char *text;

    last = 0xFFFF;
    first = 0xFFFF;
    if (window >= 7) {
        w = 0;
    } else {
        w = &sfTmWindows[window];
    }
    if (w == 0) {
        return 0xFFFF;
    }
    sfTmOffsets(w, &x, &y);
    for (i = 0; i < count; i++) {
        text = texts[i];
        id = sfTmBuild(w, text, ticks, glyphs, &x, &y);
        if (id == 0xFFFF) {
            while (i-- > 0) {
                sfTmRemove(sfTmLookup(ids[i]));
            }
            for (i = 0; i < count; i++) {
                ids[i] = 0xFFFF;
            }
            return 0xFFFF;
        }
        s = sfTmLookup(id);
        if (last != 0xFFFF) {
            sfTmLookup(last)->next = s;
            sfTmLookup(first)->lineHeight += s->lineHeight - 1;
        } else {
            sfTmAppend(&w->strings, 0, s);
            first = id;
        }
        if (ids != 0) {
            ids[i] = id;
        }
        last = id;
        glyphs = (SfTmGlyph *)glyphs + s->length;
    }
    if (w->flags & 4) {
        right = w->x + w->w;
        t = sfTmLookup(last);
        last_glyph = &t->chars[t->length - 1];
        shift = last_glyph->x + last_glyph->w;
        right -= shift;
        shift = right / 2;
        for (t = sfTmLookup(first); t != 0; t = t->next) {
            last_glyph = &t->chars[t->length - 1];
            t->xOffset = ((int16_t)t->xOffset + last_glyph->x + last_glyph->w) / 2 + shift;
            t->flags |= 8;
            sfTmRefresh(t);
        }
    }
    if (w->flags & 8) {
        s = sfTmLookup(first);
        edge = w->x + w->w;
        edge -= (int16_t)sfTmLookup(last)->xOffset;
        for (; s != 0; s = s->next) {
            s->xOffset += edge;
            s->flags |= 0x40;
            sfTmRefresh(s);
        }
    }
    return first;
}
#endif

/* 0x8008507C: iTextAddStringCommon (demo SIPHON.MAP name at Textstrlen+0x58, the same offset as in US retail; not in the prototype MAP, whose counterpart 0x80083F1C is unnamed). Common string builder behind TextAddString, TextAddStringMulti and TextAddPersistentString. Rejects zero-sized windows and in-use caller glyph sets, claims the next free string record (40 slots, wrapping) and a run of glyph slots (120, scanning back for live nodes and retrying once from 0), stamps start/end ticks, then lays out each character: spaces, tabs (25-pixel stops), carriage returns and newlines move the pen, `%` escapes go through TextGetButtonIconGlyph, other characters through TextGetGlyphIndex with per-word wrapping against the window width and a height check that drops the string. Records length, line count, checksum-based flags and returns the record index, or 0xFFFF. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t iTextAddStringCommon(void *w, char *text, int32_t ticks, void *sprites, int16_t *x, int16_t *y)
{
    typedef struct SfTbGlyph {
        uint32_t attribute; int16_t x, y; uint16_t w, h; uint16_t tpage; uint8_t u, v; int16_t cx, cy;
        uint8_t r, g, b, pad; uint8_t unknown_18[16]; void *node;
    } SfTbGlyph;
    typedef struct SfTbString { SfTbGlyph *chars; uint32_t start, end; uint16_t length; uint16_t xOffset; uint8_t r, g, b; uint8_t lineHeight; uint8_t flags; uint8_t serial; uint16_t speed; struct SfTbString *next; } SfTbString;
    typedef struct SfTbWindow { uint32_t flags; uint8_t r, g, b; int8_t yAdjust; int16_t x, y, w, h; void *strings; } SfTbWindow;
    extern uint16_t sfTbStringIndex __asm__("SfHalf_801160D4");
    extern int32_t sfTbGlyphIndex __asm__("SfWord_801160D0");
    extern SfTbString sfTbStrings[40] __asm__("sf_text_string_records");
    extern SfTbGlyph sfTbGlyphs[120] __asm__("SfTextSprites");
    extern uint32_t sfTbLastTick __asm__("SfWord_80116828");
    extern uint32_t sfTbTick __asm__("gSystemTick");
    extern uint8_t *sfTbCamera __asm__("gTextCamera");
    extern int32_t sfTbStrlen(char *text) __asm__("Textstrlen");
    extern void *sfTbListAdd(void *list, void *data) __asm__("EGSListAdd");
    extern int32_t sfTbEscape(char *text, SfTbGlyph *glyph) __asm__("TextGetButtonIconGlyph");
    extern uint8_t sfTbGlyph(uint8_t c, SfTbGlyph *glyph, uint8_t mini) __asm__("TextGetGlyphIndex");
    extern void sfTbDelete(SfTbString *s) __asm__("iTextDeleteString");
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
#define SF_TB_LINE 8 /* no 6-pixel lines for the small font */
#else
#define SF_TB_LINE ((w != 0 && (((SfTbWindow *)w)->flags & 0x10)) ? 6 : 8)
#endif
    SfTbString *s;
    SfTbGlyph *ch;
    SfTbGlyph *wordStart;
    SfTbGlyph *p;
    int32_t len;
    int32_t i;
    int32_t lines;
    int32_t startX;
    int32_t sum;
    int32_t dx;
    int32_t rows;
    int32_t dy;
    uint32_t tick;
    uint32_t end;
    int32_t late;
    int32_t n;
    int32_t old;
    int32_t next;
    int32_t total;
    int32_t wrapped;
    uint8_t code;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    extern uint8_t SfTextHyphenGlyph[3]; /* the large font's '-' entry */
    /* Japan and PAL: a backslash marks a soft hyphen; a '-' is drawn there if the line wraps at it. */
    int32_t soft;
#endif

#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    wordStart = 0;
    lines = 1;
    sum = 0;
    startX = *x;
#else
    wordStart = 0;
    sum = 0;
    startX = *x;
    lines = 1;
#endif
    if ((w != 0 && (((SfTbWindow *)w)->w == 0 || ((SfTbWindow *)w)->h == 0)) || (sprites != 0 && ((SfTbGlyph *)sprites)->node != 0)) {
        return 0xFFFF;
    }
    n = sfTbStringIndex;
    s = &sfTbStrings[n];
    while (s->flags & 1) {
        if (++sfTbStringIndex >= 40) {
            sfTbStringIndex = 0;
        }
        if (n == sfTbStringIndex) {
            return 0xFFFF;
        }
        s = &sfTbStrings[sfTbStringIndex];
    }
    len = sfTbStrlen(text);
    wrapped = 0;
    n = sfTbGlyphIndex;
    s->chars = sprites;
    if (sprites == 0) {
        old = n;
        do {
            if (len + n >= 120) {
                if (wrapped) {
                    return 0xFFFF;
                }
                wrapped = 1;
                n = 0;
            }
            s->chars = &sfTbGlyphs[n];
            for (i = len - 1; i >= 0; i--) {
                if (s->chars[i].node != 0) {
                    next = n + i + 1;
                    total = next + len;
                    if ((n < old && next >= old) || (total >= 120 && old < len)) {
                        return 0xFFFF;
                    }
                    n = next;
                    s->chars = 0;
                    break;
                }
            }
        } while (s->chars == 0);
    }
    sfTbGlyphIndex = n;
    if (w != 0) {
        ((SfTbWindow *)w)->flags |= 3;
    }
    late = sfTbLastTick != sfTbTick;
    tick = sfTbTick;
    s->start = tick + late;
    end = tick + ticks;
    {
        int16_t xOffset = *x;

        s->end = end;
        s->xOffset = xOffset;
    }
    if (end < tick) {
        s->end = -1;
    }
    ch = s->chars;
    n = 0;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    soft = 0;
#endif
    for (; *text != 0; text++) {
        code = *text;
        sum += code;
        switch (code) {
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
        case '\\':
            soft = 1;
            wordStart = 0;
            break;
#endif
        case ' ':
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
            soft = 0;
#endif
            wordStart = 0;
            *x += 4;
            break;
        case '\r':
            break;
        case '\t':
            if (w != 0) {
                *x = ((SfTbWindow *)w)->x + ((*x - ((SfTbWindow *)w)->x) / 25 + 1) * 25;
            } else {
                *x = ((SfTbGlyph *)sprites)->x + ((*x - ((SfTbGlyph *)sprites)->x) / 25 + 1) * 25;
            }
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
            soft = 0;
#endif
            wordStart = 0;
            break;
        case '\n':
            *x = startX;
            *y += SF_TB_LINE;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
            soft = 0;
#endif
            wordStart = 0;
            lines++;
            break;
        default:
            if (w != 0 && ((SfTbWindow *)w)->y + ((SfTbWindow *)w)->h < *y) {
                s->length = n;
                sfTbDelete(s);
                return 0xFFFF;
            }
            if (w == 0 || *x < ((SfTbWindow *)w)->x + ((SfTbWindow *)w)->w) {
                if (wordStart == 0) {
                    wordStart = ch;
                }
                ch->x = *x;
                ch->y = *y;
                ch->b = 0;
                ch->g = 0;
                ch->r = 0;
                ch->tpage = 13;
                if (ch->node == 0) {
                    ch->node = sfTbListAdd(sfTbCamera + 144, ch);
                }
                if (*text == '%') {
                    text++;
                    *x += sfTbEscape(text, ch);
                    if (*text == 'r' || *text == 'l' || *text == 's') {
                        text++;
                    }
                } else {
                    *x += sfTbGlyph(*text, ch, w != 0 && (((SfTbWindow *)w)->flags & 0x10));
                }
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
                if (*text == '-') {
                    soft = 0;
                    wordStart = 0;
                }
#endif
                ch++;
                n++;
            } else {
                if (wordStart != 0) {
                    dx = wordStart->x - startX;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
                    if (soft) {
                        int16_t top;
                        uint8_t u;
                        uint8_t v;
                        uint8_t width;

                        n++;
                        ch->x = wordStart->x;
                        top = wordStart->y;
                        width = SfTextHyphenGlyph[2];
                        u = SfTextHyphenGlyph[0];
                        v = SfTextHyphenGlyph[1];
                        ch->y = top;
                        ch->h = 8;
                        ch->w = width;
                        ch->u = u;
                        ch->v = v;
                        ch->b = 0;
                        ch->g = 0;
                        ch->r = 0;
                        ch->tpage = 13;
                        if (ch->node == 0) {
                            ch->node = sfTbListAdd(sfTbCamera + 144, ch);
                        }
                    }
#endif
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
                    for (; wordStart != ch; wordStart++) {
                        wordStart->x -= dx;
                        wordStart->y += SF_TB_LINE;
                    }
#else
                    for (p = wordStart; p != ch; p++) {
                        p->x -= dx;
                        p->y += SF_TB_LINE;
                    }
#endif
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
                    if (soft) {
                        ch++;
                        soft = 0;
                    }
#endif
                    wordStart = 0;
                    *x -= dx;
                } else {
                    *x = startX;
                }
                *y += SF_TB_LINE;
                lines++;
                text--;
            }
            break;
        }
    }
    s->length = n;
    sum &= 0xFF;
    s->lineHeight = lines;
    s->serial = sum;
    if (s->length != 0) {
        dy = s->chars[n - 1].y - s->chars[0].y;
#if !(defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S))
        if (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) {
            rows = dy / 6;
        } else
#endif
        {
            rows = dy / 8;
        }
        if (rows < 15) {
            s->speed = (rows + 1) << 12;
        } else {
            s->speed = 0xFFFF;
        }
    } else {
        s->speed = 0x1000;
    }
    s->r = ((SfTbWindow *)w)->r;
    s->g = ((SfTbWindow *)w)->g;
    s->b = ((SfTbWindow *)w)->b;
    if (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) {
        s->flags |= 0x80;
    }
    if (sprites == 0) {
        sfTbGlyphIndex += n;
    }
    s->flags |= 1;
    return sfTbStringIndex | (sum << 8);
#undef SF_TB_LINE
}
#endif


/* SF1 unit: demo_map_matches part 1 of 270 */
#include "sf/recovered.h"
#include "sf/psx_inline.h"

/* Retail MAIN routines named from the SCUS-94362 demo SIPHON.MAP
   (sha256 a53e94afceadd6550cbad22605889bcebd757f0d6cddb5997599d3535799853c) and the
   Nov 1998 prototype SIPHON.MAP where address order, size and body agree; the
   names are naming evidence only. Bodies are reconstructed independently from the
   US retail executable and verified byte-exact against it. PS1-only: host builds
   keep their existing stand-ins (tools/host_compat). */

/* 0x80085E04: TextAddPersistentString (prototype MAP name; counterpart 0x80084D4C). Adds a persistent string to text window 0 (no timeout) through sub_8008507C, then refreshes the text state (TextExpirePersistentStrings), links the string record into the persistent multi-list at SfWord_801160D8 and clears bit 7 of its flag byte. Returns the string id, or 0xFFFF when no sprite set is given or the add fails. The demo SIPHON.MAP aligns this slot with TextStatusMessage, but the body is the prototype TextAddPersistentString; the name follows the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t TextAddPersistentString(char *str, void *sprites, int16_t x, int16_t y)
{
    extern uint32_t sub_8008507C(int32_t window, char *str, int32_t ticks, void *sprites, int16_t *x, int16_t *y);
    extern void TextExpirePersistentStrings(void);
    extern uint32_t SfWord_801160D8[];
    uint16_t id;

    if (sprites == NULL)
        return 0xFFFF;
    id = sub_8008507C(0, str, -1, sprites, &x, &y);
    if (id != 0xFFFF) {
        TextExpirePersistentStrings();
        sf_multi_list_add(SfWord_801160D8, (SfMultiRecord44 *)SfTextLookupStringHandle(id));
        ((uint8_t *)SfTextLookupStringHandle(id))[20] &= 0x7F;
    }
    return id;
}
#endif

/* 0x80085794: iTextGetWindowOffsets (prototype MAP name; counterpart 0x80084624). Sums the line heights of the window's strings, scales by 8 (6 for small-font windows, flag 0x10), subtracts the window's signed y adjustment, negates for the bottom window (SfTextWindows + 120) and returns the window x and the resulting y. int16 locals reproduce the original halfword arithmetic. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void iTextGetWindowOffsets(void *window, int16_t *x, int16_t *y)
{
    typedef struct { uint8_t pad[19]; uint8_t lineHeight; } SfTwString;
    typedef struct SfTwNode { SfTwString *data; uint32_t pad; struct SfTwNode *next; } SfTwNode;
    typedef struct { uint32_t flags; uint8_t pad4[3]; int8_t yAdjust; uint16_t x; uint16_t y; uint32_t pad12; SfTwNode *strings; } SfTwWindow;
    extern uint8_t SfTextWindows[];
    SfTwWindow *w = window;
    SfTwNode *node;
    int16_t lines = 0;
    int16_t scale;

    for (node = w->strings; node != NULL; node = node->next)
        lines += node->data->lineHeight;
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    /* These releases always use 8-pixel lines. */
    scale = 8;
#else
    scale = 8;
    if (w != NULL && (w->flags & 0x10))
        scale = 6;
#endif
    lines *= scale;
    lines -= w->yAdjust;
    if (w == (SfTwWindow *)(SfTextWindows + 120))
        lines = -lines;
    lines += w->y;
    *y = lines;
    *x = w->x;
}
#endif


/* SF1 unit: demo_map_matches part 94 of 270 */
/* 0x80085D04: TextStatusMessage (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Adds a status-window string (window 6) and, when it was added, sets its expiry to `ticks` from now or, for 0, to 24 ticks plus two per character; multi-line strings have their glyphs raised by eight per extra line. Returns the string id or 0xFFFF. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint16_t TextStatusMessage(char *msg, int32_t ticks)
{
    typedef struct SfStatusGlyph { uint8_t pad0[6]; uint16_t y; uint8_t pad8[36]; } SfStatusGlyph;
    typedef struct SfStatusText { SfStatusGlyph *glyphs; uint8_t pad4[4]; uint32_t end_tick; uint16_t length; uint8_t pad14[5]; uint8_t lines; } SfStatusText; extern uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags); extern SfAddress SfTextLookupStringHandle(uint16_t handle); extern uint32_t gSystemTick;
    SfStatusText *text;
    uint16_t id;
    uint32_t tick;
    uint32_t lines;
    int32_t offset;
    int32_t i;

    id = TextAddString(6, msg, -1, 0);
    if (id != 0xFFFF) {
        text = (SfStatusText *)(uintptr_t)SfTextLookupStringHandle(id);
        if (ticks != 0)
            text->end_tick = gSystemTick + ticks;
        else
        {
            tick = gSystemTick + 24;
            text->end_tick = tick + (text->length << 1);
        }
        lines = text->lines;
        if (lines >= 2) {
            offset = (lines - 1) * 8;
            for (i = 0; i < text->length; i++)
                text->glyphs[i].y -= offset;
        }
    }
    return id;
}
#endif


/* SF1 unit: counterpart_matches part 76 of 128 */
/* 0x80085EB0: TextAddMarker (prototype and demo MAP name). Refuses a marker that is already shown (asserting fewer than five markers), adds the string, links it into the marker list, flags it as a marker and tints it grey. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
uint16_t TextAddMarker(uint16_t marker, char *str, int32_t ticks, void *sprites)
{
    extern const char SfTextSourceFile[12];
    extern uint32_t SfWord_801160D8;
#ifdef SF_PS1_MATCHING
    extern uint32_t sfMarkerList[] __asm__("SfTextMarkerListAddr");
#else
#define sfMarkerList (&SfWord_801160D8)
#endif
    extern uint32_t sub_8008507C(uint8_t *window, char *str, int32_t ticks, void *sprites, int16_t *x, int16_t *y);
    extern void TextExpirePersistentStrings(void);
    extern void TextAlignStringLines(uint8_t *string);
    uint32_t *node;
    uint8_t *s;
    int16_t x;
    int16_t y;
    uint16_t id;

    x = 0;
    y = 300;
    for (node = (uint32_t *)(uintptr_t)SfWord_801160D8; node != 0; node = (uint32_t *)(uintptr_t)node[2]) {
        s = (uint8_t *)(uintptr_t)node[0];
        if (s[20] & 2) {
            if (*(uint16_t *)(s + 22) == marker) {
                return 0xFFFF;
            }
            x++;
        }
    }
    if (x >= 5) {
        sf_ui_assert(1, 0, SfTextSourceFile, SF_TEXT_ADD_MARKER_LINE);
    }
    x = 0;
    id = sub_8008507C(0, str, ticks, sprites, &x, &y);
    if (id != 0xFFFF) {
        s = (uint8_t *)(uintptr_t)SfTextLookupStringHandle(id);
        TextExpirePersistentStrings();
        EGSListAdd(sfMarkerList, (uint32_t)(uintptr_t)s);
        s[20] = (s[20] & 0x7F) | 2;
        TextAlignStringLines(s);
        *(uint16_t *)(s + 22) = marker;
        s[16] = 224;
        s[17] = 224;
        s[18] = 224;
    }
    return id;
}


/* SF1 unit: demo_map_matches part 11 of 270 */
/* 0x80086050: TextExpireStringChain (authored name). Walks a linked list of on-screen text strings; for each string copies every character's r/g/b from the preceding character and clamps the string's timer to gSystemTick. The demo-order alignment suggests TextRemoveString, but that US routine calls this one. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TextExpireStringChain(void *list)
{
    typedef struct {
        uint8_t pad[20];
        uint8_t r, g, b;
        uint8_t pad2[21];
    } SfTextChar;
    typedef struct SfTextString {
        SfTextChar *chars;
        int32_t unk4;
        uint32_t timer;
        uint16_t length;
        uint8_t pad[10];
        struct SfTextString *next;
    } SfTextString;
    extern uint32_t gSystemTick;
    SfTextString *s;
    int32_t i;

    for (s = list; s != NULL; s = s->next) {
        for (i = 1; i < s->length; i++) {
            s->chars[i].r = s->chars[i - 1].r;
            s->chars[i].g = s->chars[i - 1].g;
            s->chars[i].b = s->chars[i - 1].b;
        }
        if (s->timer > gSystemTick)
            s->timer = gSystemTick;
    }
}
#endif


/* SF1 unit: counterpart_matches part 58 of 128 */
/* 0x80086104: TextIsStringShowing (prototype MAP name). True while the
 * handle's serial still owns its text record and the record has not
 * expired. Reconstructed from US retail (no prototype +8 grace ticks) with
 * MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's
 * permission) as orientation. */
int32_t TextIsStringShowing(uint16_t id)
{
#ifdef SF_PS1_MATCHING
    extern uint32_t sfTisTick[] __asm__("gSystemTick");
#define SF_TIS_TICK sfTisTick[0]
#define SF_TIS_RECORDS sf_text_string_records
#else
    extern uint32_t gSystemTick[];
#define SF_TIS_TICK gSystemTick[0]
#define SF_TIS_RECORDS ((uint8_t *)sf_draft_guest_ptr(SF_TEXT_RECORD_BASE))
#endif
    uint8_t *record;
    int32_t showing;

    if (id != 0xFFFF) {
        record = SF_TIS_RECORDS + (uint8_t)id * 28;
        showing = record[21] == (id >> 8);
        if (*(uint32_t *)(record + 8) != (uint32_t)-1) {
            showing &= SF_TIS_TICK < *(uint32_t *)(record + 8);
        }
    } else {
        showing = 0;
    }
    return showing;
#undef SF_TIS_TICK
}


/* SF1 unit: text part 3 of 3 */
uint32_t TextStringMakeNoise(uint16_t handle, uint8_t enabled)
{
#ifdef SF_PROTOTYPE_19981111
    uint32_t slot = (uint8_t)handle;
    SfAddress record;
    if (slot >= 50)
        record = 0;
    else
        record = SF_TEXT_RECORD_BASE + 28 * slot;
#else
    SfAddress record = SfTextLookupStringHandle(handle);
#endif
    if (record) {
        uint32_t flags;
        if (enabled)
            flags = SF_TEXT_BYTE(record + 20) | 4;
        else
            flags = SF_TEXT_BYTE(record + 20) & 0xfb;
        SF_TEXT_BYTE(record + 20) = (uint8_t)flags;
        return flags;
    }
    return enabled;
}

uint32_t TextSetStringSpeed(uint16_t handle, uint16_t speed)
{
    uint32_t previous;
#ifdef SF_PROTOTYPE_19981111
    uint32_t slot = (uint8_t)handle;
    SfAddress record;
    if (slot >= 50)
        record = 0;
    else
        record = SF_TEXT_RECORD_BASE + 28 * slot;
#else
    SfAddress record = SfTextLookupStringHandle(handle);
#endif
    previous = 0;
    if (record) {
        previous = SF_TEXT_HALF(record + 22);
        SF_TEXT_HALF(record + 22) = speed;
    }
    return previous;
}

uint32_t TextStringLength(uint16_t handle, int32_t include_chain)
{
    uint32_t length;
#ifdef SF_PROTOTYPE_19981111
    uint32_t slot = (uint8_t)handle;
    SfAddress record;
    if (slot >= 50)
        record = 0;
    else
        record = SF_TEXT_RECORD_BASE + 28 * slot;
#else
    SfAddress record = SfTextLookupStringHandle(handle);
#endif
#ifndef SF_PROTOTYPE_19981111
    length = 0;
#endif
    if (include_chain) {
#ifdef SF_PROTOTYPE_19981111
        length = 0;
#endif
        while (record) {
            length += SF_TEXT_HALF(record + 12);
            record = SF_TEXT_WORD(record + 24);
        }
    } else {
#if defined(SF_PROTOTYPE_19981111) && !defined(SF_PS1_MATCHING)
        /* The prototype reads physical RAM at 0xC for an invalid slot. */
        if (!record)
            record = 0x80000000u;
#endif
#ifndef SF_PROTOTYPE_19981111
        if (record)
#endif
            length = SF_TEXT_HALF(record + 12);
    }
    return length;
}

/* SF1 unit: counterpart_matches part 88 of 128 */
/* 0x8008634C: SfTextStringRectOf (AUTHORED name; no SIPHON.MAP symbol, the prototype inlines it into TextStringRect). Measures the screen rectangle covered by a text string (all lines, or the first only) into the shared static box and returns its address. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int16_t *SfTextStringRectOf(uint8_t *s, int32_t all)
{
    typedef struct SfTextRectBox { int16_t x; int16_t y; int16_t w; int16_t h; } SfTextRectBox;
    typedef struct SfTextRectChar { uint8_t pad_0[4]; int16_t x; int16_t y; uint16_t w; uint8_t pad_a[34]; } SfTextRectChar;
    typedef struct SfTextRectString {
        SfTextRectChar *chars;
        uint8_t pad_4[8];
        uint16_t length;
        uint8_t pad_e[6];
        uint8_t flags;
        uint8_t pad_15[3];
        uint8_t *next;
    } SfTextRectString;
    extern SfTextRectBox SfTextStringRectBox;
#ifdef SF_PS1_MATCHING
    extern int16_t SfTextStringRectBoxAddress[];
#define SF_TSR_BOX_ADDRESS SfTextStringRectBoxAddress
#else
#define SF_TSR_BOX_ADDRESS (&SfTextStringRectBox.x)
#endif
    SfTextRectString *str = (SfTextRectString *)s;
    SfTextRectChar *ch;
    int32_t i;
    int32_t lineHeight;

    if (str == 0) {
        return 0;
    }
    lineHeight = 8;
    /* Italian, French, German and Spanish: fixed 8-pixel lines. */
#if !(defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S))
    if (str->flags & 0x80) {
        lineHeight = 6;
    }
#endif
    ch = str->chars;
    SfTextStringRectBox.x = ch->x;
    SfTextStringRectBox.y = ch->y;
    SfTextStringRectBox.w = ch->w;
    SfTextStringRectBox.h = lineHeight;
    if (all && str->next != 0) {
        SfTextStringRectOf(str->next, 1);
    }
    for (i = 0; i < str->length; i++, ch++) {
        if (SfTextStringRectBox.x > ch->x) {
            SfTextStringRectBox.w += SfTextStringRectBox.x - ch->x;
            SfTextStringRectBox.x = ch->x;
        }
        if (SfTextStringRectBox.y > ch->y) {
            SfTextStringRectBox.h += SfTextStringRectBox.y - ch->y;
            SfTextStringRectBox.y = ch->y;
        }
        if (SfTextStringRectBox.w + SfTextStringRectBox.x < ch->x + ch->w) {
            SfTextStringRectBox.w = ch->x + ch->w - SfTextStringRectBox.x;
        }
        if (SfTextStringRectBox.h + SfTextStringRectBox.y < ch->y + lineHeight) {
            SfTextStringRectBox.h = ch->y + lineHeight - SfTextStringRectBox.y;
        }
    }
    return SF_TSR_BOX_ADDRESS;
}
#undef SF_TSR_BOX_ADDRESS

/* 0x800864F8: TextStringRect (prototype MAP name; demo MAP 0x800891BC). Looks up a text handle and returns its string rectangle, or 0 when the handle is unused. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int16_t *TextStringRect(uint16_t id, int32_t all)
{
    extern SfAddress SfTextLookupStringHandle(uint16_t handle);
    extern int16_t *SfTextStringRectOf(uint8_t *s, int32_t all);
    uint8_t *s;

    s = (uint8_t *)(uintptr_t)SfTextLookupStringHandle(id);
    if (s == 0) {
        return 0;
    }
    return SfTextStringRectOf(s, all);
}


/* SF1 unit: claude_main_r2 part 4 of 8 */
/* 0x80086540: TextExtendStringExpiry (retail inventory name). Extends a text string's expiry tick to gSystemTick + ticks (saturating at -1 on wrap) and returns it. Match-main round 2, reconstructed from the US retail executable. */
uint32_t TextExtendStringExpiry(uint16_t marker, int32_t ticks)
{
#ifdef SF_PS1_MATCHING
    extern uint32_t gSystemTick;
#define SF_R2_TICK gSystemTick
#else
#define SF_R2_TICK gSystemTick[0]
#endif
    extern void TextExpirePersistentStrings(void);
    uint8_t *text = (uint8_t *)(uintptr_t)SfTextLookupStringHandle(marker);
    uint32_t end;

    if (text == 0)
        return 0;
    end = SF_R2_TICK + ticks;
    if (end >= *(uint32_t *)(text + 8)) {
        if (end < SF_R2_TICK)
            *(uint32_t *)(text + 8) = (uint32_t)-1;
        else
            *(uint32_t *)(text + 8) = end;
        TextExpirePersistentStrings();
    }
    return *(uint32_t *)(text + 8);
#undef SF_R2_TICK
}


/* SF1 unit: text part 1 of 3 */
#include "sf/recovered.h"

uint32_t TextComputeChecksum(const uint8_t *text)
{
    uint32_t checksum;
    uint8_t character = *text;
    checksum = 0;
    while (character != 0) {
        checksum = character + checksum;
        ++text;
        character = *text;
    }
    return (uint8_t)checksum;
}


/* SF1 unit: demo_map_matches part 258 of 270 */
#ifdef SF_PS1_MATCHING
void TextFitWindowBackdrop(uint32_t panel)
{
    typedef struct {
        uint8_t *text;
        uint32_t reserved;
        void *next;
    } TextPanel;
    typedef struct { int16_t x, y, w, h; } TextRect;
    extern TextRect *textPanelRect(uint8_t *, int32_t) __asm__("SfTextStringRectOf");
    extern SfDisplayView *gTextCamera;
    extern uint32_t SfTextBackdropPoly[];
    extern uint32_t SfRadarPolyColor;
    TextPanel *line = (TextPanel *)(uintptr_t)panel;
    TextRect rect;
    TextRect *child = textPanelRect(line->text, 1);
    int32_t x0, y0, x1, y1;
    uint32_t left;

    rect.x = child->x;
    rect.y = child->y;
    rect.w = child->w;
    rect.h = child->h;
    while ((line = line->next) != 0) {
        child = textPanelRect(line->text, 1);
        if (child->x < rect.x) {
            rect.w += rect.x - child->x;
            rect.x = child->x;
        }
        if (child->y < rect.y) {
            rect.h += rect.y - child->y;
            rect.y = child->y;
        }
        if (child->x + child->w > rect.x + rect.w)
            rect.w = child->x + child->w - rect.x;
        if (child->y + child->h > rect.y + rect.h)
            rect.h = child->y + child->h - rect.y;
    }
    x0 = (rect.x -= 3);
    left = (uint32_t)x0 & 0xFFFFu;
    y0 = (rect.y -= 2);
    rect.w += 7;
    rect.h += 4;
    x1 = rect.x + rect.w;
    y1 = rect.y + rect.h;
    SfTextBackdropPoly[4] = left | ((uint32_t)y0 << 16);
    SfTextBackdropPoly[5] = left | ((uint32_t)y1 << 16);
    SfTextBackdropPoly[6] = (uint16_t)x1 | ((uint32_t)y0 << 16);
    SfTextBackdropPoly[7] = (uint16_t)x1 | ((uint32_t)y1 << 16);
    if (SfTextBackdropPoly[0] == 0)
        EGSDisplayAddPoly(gTextCamera, SfTextBackdropPoly);
    SfTextBackdropPoly[3] = SfRadarPolyColor | 0x28000000;
    ((uint8_t *)SfTextBackdropPoly)[15] |= 2;
}
#endif


/* SF1 unit: demo_map_matches part 194 of 270 */
/* 0x80086830: TextUpdate (prototype and demo SIPHON.MAP name at the aligned position). Per-tick text-window update: refreshes each of the seven active text windows through TextAnimateWindowStrings (closing panels through TextFitWindowBackdrop when a window reports done), drops the backdrop polygon when no window remains, posts the text-idle message while the game is playing, and re-arms itself as a display interrupt for the next tick interval. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void TextUpdate(void)
{
    typedef struct SfTuWindow {
        uint32_t flags;
        uint8_t pad4[12];
        uint32_t panel;
    } SfTuWindow;
    extern uint32_t sfTuTick __asm__("gSystemTick");
    extern uint32_t sfTuLastTick __asm__("SfWord_80116130");
    extern uint32_t sfTuNext __asm__("SfWord_80116828");
    extern SfDisplayView *sfTuCamera __asm__("gTextCamera");
    extern SfTuWindow sfTuWindows[7] __asm__("sf_upstream_text_windows");
    extern uint32_t sfTuBackdrop[] __asm__("SfTextBackdropPoly");
    extern uint32_t TextAnimateWindowStrings(SfTuWindow *window);
    extern void TextFitWindowBackdrop(uint32_t panel);
    uint32_t next;
    uint32_t t;
    uint8_t i;
    SfTuWindow *w;

    next = -1;
    if (sfTuTick == 0 || sfTuLastTick != sfTuTick) {
        sfTuLastTick = sfTuTick;
        w = sfTuWindows;
        for (i = 0; i < 7; i++, w++) {
            if (w->flags != 0) {
                t = TextAnimateWindowStrings(w);
                if (t < next) {
                    next = t;
                }
            }
        }
        t = TextAnimateWindowStrings(0);
        if (t < next) {
            next = t;
        }
        if ((sfTuWindows[6].flags & 2) && sfTuWindows[6].panel != 0) {
            TextFitWindowBackdrop(sfTuWindows[6].panel);
        } else if (sfTuBackdrop[0] != 0) {
            EGSDisplayDeletePoly(sfTuCamera, sfTuBackdrop);
        }
        if ((uint8_t)SfSysStateIsPlaying_80016160() == 0) {
            if (next == 0) {
                SysPostMessage(31, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
                sfTuNext = sfTuTick + 1;
            } else if (next != sfTuNext) {
                if (next != (uint32_t)-1) {
                    EGSDisplayQueueInterrupt((uint32_t)TextUpdate, next - sfTuTick + 1, 0);
                }
                sfTuNext = next;
            }
        } else {
            sfTuNext++;
        }
    }
}
#endif


/* SF1 unit: claude_main_r14_forced part 2 of 2 */
/* 0x800869EC: TextAnimateWindowStrings (prototype text.c func_800857B8, a static with no MAP entry; called by TextUpdate). String animator of a text window (or of the marker list): keeps flag-0x10 strings alive (endTick < 0xFFFFFFFF, retail sltu $at form), scrolls the window's strings by the accumulated shift (window 6 scrolls down), places pointer-text labels (flag 2, TextPlaceObjectLabel / TextDeleteWindowLines), fades out and deletes expired strings (6 or 8 fade steps, shift by line height, unlinks the node, removes an empty window), else reveals (TextRevealString) or recolours (TextRecolorString) and returns the earliest end tick. Prototype constructs taken as-is: the reveal assignment inside the condition and the 24-bit colour compare through u32 views. FORCED (register_hint, 2 constructs): node and shift are pinned to s4/s5 with local register asm variables; the prototype reached the same allocation with a permuter FAKE dead use of node, which gives 259/278 on retail; natural best 262/278 (r13a02: node/shift registers swapped, every other word exact). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/text.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
uint32_t TextAnimateWindowStrings(void *window)
{
    typedef struct SfTwNode { struct SfTwString *data; uint8_t pad04[4]; struct SfTwNode *next; } SfTwNode;
    typedef struct SfTwChar { uint8_t pad00[6]; uint16_t y; uint8_t pad08[12]; uint8_t r, g, b; uint8_t pad17[21]; } SfTwChar;
    typedef struct SfTwString {
        SfTwChar *chars;
        uint32_t startTick;
        uint32_t endTick;
        uint16_t length;
        uint8_t pad0E[2];
        uint8_t r, g, b, lineHeight;
        uint8_t flags;
        uint8_t pad15;
        uint16_t speed;
        struct SfTwString *next;
    } SfTwString;
    typedef struct SfTwWindow { uint8_t pad00[7]; int8_t yAdjust; uint8_t pad08[8]; SfTwNode *strings; } SfTwWindow;
    extern uint32_t gSystemTick;
    extern SfTwWindow sf_upstream_text_windows_[7] __asm__("sf_upstream_text_windows");
    extern SfTwNode *textStrings_ __asm__("SfTextMarkerListAddr");
    extern int32_t TextPlaceObjectLabel(SfTwString *s, int32_t count);
    extern void TextDeleteWindowLines(int32_t count);
    extern void iTextDeleteString(void *string);
    extern int32_t iTextRemoveWindow(void *window);
    extern void TextFadeStringList(void *s);
    extern uint8_t TextRevealString(void *s);
    extern void TextRecolorString(void *s);
    SfTwWindow *w = window;
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    register SfTwNode *node __asm__("$19"); /* FORCED: register_hint (Italian, French, German and Spanish retail keep node in s3) */
#else
    register SfTwNode *node __asm__("$20"); /* FORCED: register_hint (retail keeps node in s4; prototype text.c used a permuter FAKE dead use of node instead) */
#endif
    SfTwNode *dead;
    SfTwString *s;
    SfTwChar *ch;
    SfTwChar *last;
    SfAddress display;
    uint32_t next;
    register int32_t shift __asm__("$21"); /* FORCED: register_hint (retail keeps shift in s5) */
    int32_t count;
    int32_t scale;
    int32_t lines;
    int32_t dt;
    int32_t k;
    int32_t i;
    int32_t speed;
    int32_t reveal;

    next = -1;
    count = 0;
    node = (w != NULL) ? w->strings : textStrings_;
    shift = 0;
    while (node != NULL) {
        s = node->data;
        if (s->flags & 0x10) {
            if (s->endTick < 0xFFFFFFFF) {
                s->endTick++;
            }
        } else {
            if (w != NULL && shift != 0) {
                for (; s != NULL; s = s->next) {
                    ch = s->chars;
                    for (i = 0; i < s->length; i++, ch++) {
                        if (w != &sf_upstream_text_windows_[6]) {
                            ch->y -= shift;
                        } else {
                            ch->y += shift;
                        }
                    }
                }
                s = node->data;
            }
            if (s->flags & 2) {
                if (count == 0) {
                    CameraGetDisplay(gCamera, &display);
                    EGSDisplaySetupTransformWorldToScreen((SfWorldCamera2 *)display);
                }
                if (TextPlaceObjectLabel(s, count)) {
                    count++;
                } else {
                    TextDeleteWindowLines(count);
                }
                next = 0;
            }
            if (s->endTick <= gSystemTick) {
                dt = gSystemTick - s->endTick;
                scale = 8;
                /* Italian, French, German and Spanish: every string uses 8-pixel lines. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_E)
                /* Japan and English: 6-pixel lines when the window's first word has bit 4 set. */
                if (w != NULL && (*(uint32_t *)w & 0x10)) {
                    scale = 6;
                }
#elif !(defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S))
                if (s->flags & 0x80) {
                    scale = 6;
                }
#endif
                lines = s->lineHeight;
                if (scale > 8) {
                    k = scale / 9 + 1;
                    if (8 - scale / k < dt) {
                        shift += k * lines;
                    }
                } else if (8 - scale < dt) {
                    shift += lines;
                }
                if (dt >= 8) {
                    iTextDeleteString(s);
                    dead = node;
                    node = node->next;
                    if (w != NULL) {
                        w->yAdjust -= scale * lines;
                        EGSListRemove((unsigned int *)&w->strings, (unsigned int)dead);
                        if (w->strings == NULL) {
                            iTextRemoveWindow(w);
                        }
                    } else {
                        EGSListRemove((unsigned int *)&textStrings_, (unsigned int)dead);
                    }
                    continue;
                }
                TextFadeStringList(s);
                next = 0;
            } else {
                for (; s != NULL; s = s->next) {
                    speed = (s->flags & 2) ? 1 : s->speed;
                    if (gSystemTick <= s->startTick + (reveal = (s->length << 12) / speed + 8)) {
                        if (TextRevealString(s)) {
                            next = 0;
                        }
                    } else {
                        last = &s->chars[s->length - 1];
                        if ((*(uint32_t *)&s->r & 0xFFFFFF) != (*(uint32_t *)&last->r & 0xFFFFFF)) {
                            TextRecolorString(s);
                            next = 0;
                        } else if (s->endTick < next) {
                            next = s->endTick;
                        }
                    }
                }
            }
        }
        node = node->next;
    }
    if (w != NULL) {
        w->yAdjust += shift;
        if (w->yAdjust < 0) {
            w->yAdjust = 0;
        }
        if (w->strings == NULL && w->yAdjust != 0) {
            w->yAdjust = 0;
        }
    }
    return next;
}
#endif

/* SF1 unit: claude_main_r1 part 17 of 29 */
/* 0x80086E44: TextSetStringIntensity (SIPHON.MAP name, already bound here). Sets the RGB intensity bytes of a text string by handle and refreshes the text state. Match-main round 2, reconstructed from the US retail executable. */
void TextSetStringIntensity(uint16_t id, uint8_t r, uint8_t g, uint8_t b)
{
    extern void TextExpirePersistentStrings(void);
    uint8_t *text = (uint8_t *)(uintptr_t)SfTextLookupStringHandle(id);

    if (text != 0) {
        text[16] = r;
        text[17] = g;
        text[18] = b;
        TextExpirePersistentStrings();
    }
}


/* SF1 unit: claude_main_r11_forced */
/* Claude match-main round 11 (2026-12-13): FORCED MAIN matches from US retail SCUS_942.40. Every routine here carries
   forcing constructs (flagged forced_match in config/ps1_matching.json, marked "FORCED:" in the body). */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80086EA0: TextReplaceString (prototype SIPHON.MAP name, text.c; the existing external binding becomes this definition). Swaps new text into a live string while keeping its position: looks the string up by handle (retail calls SfTextLookupStringHandle where the prototype indexes the table inline), returns 0xFFFF when it is missing, expired or has no characters; lays the characters out (space +4, tab +25, newline back to the first x one line down, %-escapes through TextGetButtonIconGlyph, glyphs through TextGetGlyphIndex), deletes surplus sprites, adds and colours missing ones (retail no longer re-stores y there), refreshes the string (TextAlignStringLines), stores the byte checksum and returns checksum << 8 | handle byte. FORCED (asm_barrier): one empty asm taking the spilled handle and the low checksum byte reproduces retail's order at the return (handle reload and shift before the serial byte store); best natural form 186/189 (the (uint16_t) return cast without the barrier). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/text.c, used with the author's permission) as orientation; Copilot draft round188-text-replace.c compared. PS1-only: the body builds only for PS1 matching; the host keeps its draft stand-in (moved to tools/host_compat/main_b_calls.c). */
#ifdef SF_PS1_MATCHING
int32_t TextReplaceString(uint16_t id, char *str)
{
    typedef struct SfTrChar {
        uint8_t pad00[4];
        int16_t x, y;
        uint8_t pad08[2];
        uint16_t h;
        uint8_t pad0C[8];
        uint8_t r, g, b;
        uint8_t pad17[5];
        int16_t scalex, scaley;
        uint8_t pad20[8];
        int32_t link;
    } SfTrChar;
    typedef struct SfTrString {
        SfTrChar *chars;
        uint32_t pad04;
        uint32_t endTick;
        uint16_t length;
        uint16_t pad0E;
        uint8_t r, g, b, pad13;
        uint8_t flags, serial;
    } SfTrString;
    extern uint32_t gSystemTick;
    extern uint8_t *gTextCamera;
    extern int32_t strlen(const char *);
    extern int32_t TextGetButtonIconGlyph(char *, SfTrChar *);
    extern uint8_t TextGetGlyphIndex(int32_t, SfTrChar *, int32_t);
    extern void TextAlignStringLines(SfTrString *);
    SfTrString *s;
    SfTrChar *ch;
    int32_t x;
    int32_t y;
    int32_t x0;
    int32_t len;
    int32_t i;
    int32_t n;
    int32_t sum;
    int32_t c;

    s = (SfTrString *)SfTextLookupStringHandle(id);
    n = 0;
    sum = 0;
    if (s == NULL || s->endTick <= gSystemTick || (ch = s->chars) == NULL) {
        return 0xFFFF;
    }
    x = ch->x;
    y = ch->y;
    len = strlen(str);
    x0 = x;
    for (i = 0; i < len; i++) {
        sum += str[i];
        switch (str[i]) {
            case ' ':
                x += 4;
                break;
            case '\t':
                x += 25;
                break;
            case '\n':
                x = x0;
                y += ch->h;
                break;
            default:
                c = str[i];
                ch->x = x;
                ch->y = y;
                if (c == '%') {
                    i++;
                    x += TextGetButtonIconGlyph(&str[i], ch);
                    if (str[i] == 'l' || str[i] == 'r' || str[i] == 's') {
                        i++;
                    }
                } else {
                    x += TextGetGlyphIndex(c, ch, s->flags >> 7);
                }
                n++;
                ch++;
                break;
        }
    }
    while (n < s->length) {
        EGSDisplayDeleteSprite((SfDisplayView *)gTextCamera, (SfDisplaySprite *)ch);
        s->length--;
        ch++;
    }
    while (s->length < n) {
        ch = &s->chars[s->length];
        if (ch->link == 0) {
            ch->link = EGSListAdd((uint32_t *)(gTextCamera + 0x90), (uint32_t)ch);
        }
        if (s->length != 0) {
            ch->r = ch[-1].r;
            ch->g = ch[-1].g;
            ch->b = ch[-1].b;
        } else {
            ch->r = s->r;
            ch->g = s->g;
            ch->b = s->b;
        }
        ch->scalex = 0x1000;
        ch->scaley = 0x1000;
        s->length++;
    }
    TextAlignStringLines(s);
    {
        int32_t t = sum & 0xFF;
        /* FORCED: empty asm barrier taking the spilled id and the low sum byte. Retail reloads id (lhu 16(sp)) and
           shifts the sum byte before the s->serial store; without the barrier gcc places the sb first (best natural
           form, the (uint16_t) return cast without the barrier: 186/189). The prototype (UnfilteredSyphon text.c)
           needs barriers at the same spot. */
        __asm__("" : : "r"(id), "r"(t));
        s->serial = sum;
        return (uint16_t)((t << 8) | (id & 0xFF));
    }
}
#endif

/* SF1 unit: claude_main_r1 part 26 of 29 */
/* 0x80087194: TextFadeStringList (retail inventory name). Fades every glyph colour of every text string in a list by a quarter. Match-main round 2, reconstructed from the US retail executable. */
void TextFadeStringList(uint8_t *list)
{
    typedef struct SfFadeGlyph {
        uint8_t pad00[20];
        uint8_t r;
        uint8_t g;
        uint8_t b;
        uint8_t pad17[21];
    } SfFadeGlyph;
    typedef struct SfFadeText {
        SfFadeGlyph *glyphs;
        uint8_t pad04[8];
        uint16_t count;
        uint8_t pad0e[10];
        struct SfFadeText *next;
    } SfFadeText;
    SfFadeText *text = (SfFadeText *)list;
    SfFadeGlyph *g;
    int32_t i;

    while (text != 0) {
        g = text->glyphs;
        for (i = text->count; i > 0; i--) {
            g->r -= g->r >> 2;
            g->g -= g->g >> 2;
            g->b -= g->b >> 2;
            g++;
        }
        text = text->next;
    }
}


/* SF1 unit: demo_map_matches part 143 of 270 */
/* 0x80087208: TextRevealString (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_80085F98 (text.c) is unnamed in the prototype SIPHON.MAP). Typewriter text reveal: advances the visible character count from the start tick and speed, plays the reveal blip (SysPlaySong 5 with channel 3 in system state 7, otherwise 4) once per tick, flashes the leading characters white and fades every shown character toward the string colour. Returns 1 while the string is still changing. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t TextRevealString(void *arg)
{
    typedef struct SfTextChar { uint8_t pad0[20]; uint8_t r, g, b; uint8_t pad23[21]; } SfTextChar;
    typedef struct SfTextStr {
        SfTextChar *chars;
        int32_t startTick;
        int32_t pad8;
        uint16_t length;
        uint16_t pad14;
        uint8_t r, g, b, pad19;
        uint8_t flags;
        uint8_t pad21;
        uint16_t speed;
    } SfTextStr;
    extern int32_t sfTxTick __asm__("gSystemTick");
    extern int32_t sfTxState __asm__("gSystemState");
    extern int32_t SfTextRevealSoundTick;
    extern void sfTxPlaySong(int32_t, int32_t, int32_t, int32_t) __asm__("SysPlaySong");
    SfTextStr *s = (SfTextStr *)arg;
    int32_t t;
    int32_t shown;
    int32_t lead;
    int32_t count;
    int32_t i;
    int32_t j;
    uint8_t dr;
    uint8_t dg;
    uint8_t db;
    SfTextChar *ch;

    t = sfTxTick;
    t -= s->startTick;
    if (!(s->flags & 2)) {
        t = t * s->speed;
        t = (t >= 0) ? t >> 12 : -(-t >> 12);
    }
    if (s->length < t) {
        shown = s->length;
    } else {
        if (s->length != 0 && sfTxTick != SfTextRevealSoundTick &&
            ((s->flags & 4) || sfTxState == 4)) {
            SfTextRevealSoundTick = sfTxTick;
            if (sfTxState == 7) {
                sfTxPlaySong(5, 3, 0, 0);
            } else {
                sfTxPlaySong(5, 4, 0, 0);
            }
        }
        shown = t;
    }
    lead = s->speed >> 12;
    if (shown + lead >= 0 && shown < s->length) {
        count = (s->flags & 2) ? 1 : lead;
        for (i = 0; i < count; i++) {
            j = shown + i;
            if (j >= s->length) {
                break;
            }
            if (j >= 0) {
                ch = &s->chars[j];
                ch->r = 0xFF;
                ch->g = 0xFF;
                ch->b = 0xFF;
            }
        }
    }
    ch = s->chars;
    for (i = 0; i < shown; i++, ch++) {
        dr = (s->r - ch->r) / 4;
        dg = (s->g - ch->g) / 4;
        db = (s->b - ch->b) / 4;
        if (dr) {
            ch->r += dr;
        } else if (ch->r < s->r) {
            ch->r++;
        } else if (ch->r > s->r) {
            ch->r--;
        }
        if (dg) {
            ch->g += dg;
        } else if (ch->g < s->g) {
            ch->g++;
        } else if (ch->g > s->g) {
            ch->g--;
        }
        if (db) {
            ch->b += db;
        } else if (ch->b < s->b) {
            ch->b++;
        } else if (ch->b > s->b) {
            ch->b--;
        }
    }
    ch--;
    if (shown != s->length || ch->r != s->r || ch->b != s->g || ch->g != s->b) {
        return 1;
    }
    return 0;
}
#endif


/* SF1 unit: claude_mainb_r13 */
/* Claude SF1 matcher B round 13 (2026-12-13): clean MAIN matches. Reconstructed from US retail SCUS_942.40, each started from
   its MrSapps/UnfilteredSyphon prototype counterpart where one exists. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations */
#endif

/* 0x80087528: TextRecolorString (prototype text.c func_800862B0, a static with no MAP entry; called by TextAnimateWindowStrings). String recolour: moves each character's colour 1/8 of the way towards the string's colour, at least one step per channel. The prototype body is taken as-is (dr = s->r; dr -= ch->r; dr /= 8 per channel); the string record is viewed through a block-scope struct #define over the parameter (borderline, same convention as earlier MAIN rows). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/text.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void TextRecolorString(void *arg)
{
    typedef struct SfTfCell { uint8_t pad00[20]; uint8_t r, g, b; uint8_t pad17[21]; } SfTfCell;
    typedef struct SfTfText { SfTfCell *cells; uint8_t pad04[8]; uint16_t count; uint8_t pad0E[2]; uint8_t r, g, b; } SfTfText;
    SfTfCell *cell;
    int32_t i;
    int32_t dr, dg, db;
#define text ((SfTfText *)arg)

    for (i = 0, cell = text->cells; i < text->count; i++, cell++) {
        dr = text->r;
        dr -= cell->r;
        dr /= 8;
        dg = text->g;
        dg -= cell->g;
        dg /= 8;
        db = text->b;
        db -= cell->b;
        db /= 8;
        if (dr != 0) {
            cell->r += dr;
        } else if (cell->r < text->r) {
            cell->r++;
        } else if (cell->r > text->r) {
            cell->r--;
        }
        if (dg != 0) {
            cell->g += dg;
        } else if (cell->g < text->g) {
            cell->g++;
        } else if (cell->g > text->g) {
            cell->g--;
        }
        if (db != 0) {
            cell->b += db;
        } else if (cell->b < text->b) {
            cell->b++;
        } else if (cell->b > text->b) {
            cell->b--;
        }
    }
#undef text
}
#endif

/* SF1 unit: claude_main_r3 part 19 of 35 */
/* 0x80087660: iTextDeleteString (prototype MAP name). Recursively deletes a text string chain: clears and deletes each sprite from gTextCamera, then clears the string record. Match-main round 3, reconstructed from the US retail executable. */
void iTextDeleteString(void *string)
{
    typedef struct SfTdSprite {
        uint8_t pad00[20];
        uint8_t a;
        uint8_t b;
        uint8_t c;
        uint8_t pad17[21];
    } SfTdSprite;
    typedef struct SfTdString {
        SfTdSprite *sprites;
        uint8_t pad04[8];
        uint16_t count;
        uint8_t pad0e[6];
        uint8_t flags;
        uint8_t pad15[3];
        void *next;
    } SfTdString;
    extern void *gTextCamera;
    SfTdString *s = (SfTdString *)string;
    int32_t n;
    SfTdSprite *sprite;

    if (s != 0) {
        n = s->count;
        sprite = s->sprites;
        if (s->next != 0)
            iTextDeleteString(s->next);
        for (; n > 0; n--) {
            sprite->c = 0;
            sprite->b = 0;
            sprite->a = 0;
            EGSDisplayDeleteSprite((SfDisplayView *)gTextCamera, (SfDisplaySprite *)sprite++);
        }
        s->sprites = 0;
        s->flags = 0;
        s->next = 0;
        s->count = 0;
    }
}


/* SF1 unit: demo_map_matches part 140 of 270 */
/* 0x800876F0: TextGetGlyphIndex (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_80086474 (text.c) is unnamed in the prototype SIPHON.MAP). Text glyph lookup: maps a character code to its glyph index for the normal or mini font, using the upper-case, lower-case, digit and punctuation glyph tables through two switch jump tables. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t TextGetGlyphIndex(uint8_t c, uint8_t *chPtr, uint8_t mini)
{
    typedef struct SfTextGlyphChar {
        uint8_t opaque00[8];
        int16_t w;
        int16_t h;
        uint8_t opaque0c[2];
        uint8_t u;
        uint8_t v;
    } SfTextGlyphChar;
    typedef uint8_t SfGlyph[3];
    extern SfGlyph SfTextGlyphsUpper[];
    extern SfGlyph SfTextGlyphsLower[];
    extern SfGlyph SfTextGlyphsDigits[];
    extern SfGlyph SfTextMiniGlyphsLetters[];
    extern SfGlyph SfTextMiniGlyphsDigits[];
    extern uint8_t SfTextPunctGlyphs[];
    SfTextGlyphChar *ch = (SfTextGlyphChar *)chPtr;
    uint8_t *glyph;
    uint8_t u;
    uint8_t v;
    uint8_t w;
    int32_t r;

    /* The mini-font punctuation follows the large-font entries; the
     * Japanese and English table has two more large-font entries (';' and the degree sign), so
     * the mini entries start 8 bytes later. */
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_E)
#define SF_TEXT_MINI_PUNCT 52
#else
#define SF_TEXT_MINI_PUNCT 44
#endif

#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    /* Italian, French, German and Spanish: one Latin-1 table for every size, with accented letters and extra punctuation. */
    {
        extern SfGlyph SfTextGlyphsAccented[];

        switch (c) {
        case 'a' ... 'z':
            glyph = SfTextGlyphsLower[c - 'a'];
            break;
        case 'A' ... 'Z':
            glyph = SfTextGlyphsUpper[c - 'A'];
            break;
        case '0' ... '9':
            glyph = SfTextGlyphsDigits[c - '0'];
            break;
        case ':':
            glyph = SfTextPunctGlyphs;
            break;
        case '?':
            glyph = SfTextPunctGlyphs + 12;
            break;
        case '!':
            glyph = SfTextPunctGlyphs + 16;
            break;
        case '.':
            glyph = SfTextPunctGlyphs + 8;
            break;
        case '/':
            glyph = SfTextPunctGlyphs + 4;
            break;
        case ',':
            glyph = SfTextPunctGlyphs + 28;
            break;
        case '\'':
            glyph = SfTextPunctGlyphs + 20;
            break;
        case '"':
            glyph = SfTextPunctGlyphs + 24;
            break;
        case '-':
            glyph = SfTextPunctGlyphs + 32;
            break;
        case '(':
            glyph = SfTextPunctGlyphs + 36;
            break;
        case ')':
            glyph = SfTextPunctGlyphs + 40;
            break;
        case ';':
            glyph = SfTextPunctGlyphs + 44;
            break;
        case 0xB0:
            glyph = SfTextPunctGlyphs + 48;
            break;
        case 0xDF ... 0xFC:
            glyph = SfTextGlyphsAccented[c - 0xDF];
            break;
        case 0xC8:
            glyph = SfTextPunctGlyphs + 52;
            break;
        case 0xC9:
            glyph = SfTextPunctGlyphs + 56;
            break;
        case 0xDC:
            glyph = SfTextPunctGlyphs + 60;
            break;
        case 0xBF:
            glyph = SfTextPunctGlyphs + 68;
            break;
        case 0xA1:
            glyph = SfTextPunctGlyphs + 64;
            break;
        default:
            glyph = 0;
            break;
        }
        ch->h = 8;
    }
#else
    if (mini) {
        switch (c) {
        case 'a' ... 'z':
            glyph = SfTextMiniGlyphsLetters[c - 'a'];
            break;
        case 'A' ... 'Z':
            glyph = SfTextMiniGlyphsLetters[c - 'A'];
            break;
        case '0' ... '9':
            glyph = SfTextMiniGlyphsDigits[c - '0'];
            break;
        case ':':
            glyph = SfTextPunctGlyphs + SF_TEXT_MINI_PUNCT;
            break;
        case '?':
            glyph = SfTextPunctGlyphs + SF_TEXT_MINI_PUNCT + 8;
            break;
        case '!':
            glyph = SfTextPunctGlyphs + SF_TEXT_MINI_PUNCT + 12;
            break;
        case '.':
            glyph = SfTextPunctGlyphs + SF_TEXT_MINI_PUNCT + 4;
            break;
        case ',':
            glyph = SfTextPunctGlyphs + SF_TEXT_MINI_PUNCT + 24;
            break;
        case '\'':
            glyph = SfTextPunctGlyphs + SF_TEXT_MINI_PUNCT + 16;
            break;
        case '"':
            glyph = SfTextPunctGlyphs + SF_TEXT_MINI_PUNCT + 20;
            break;
        case '-':
            glyph = SfTextPunctGlyphs + SF_TEXT_MINI_PUNCT + 28;
            break;
        default:
            glyph = 0;
            break;
        }
        ch->h = 6;
#undef SF_TEXT_MINI_PUNCT
    } else {
        switch (c) {
        case 'a' ... 'z':
            glyph = SfTextGlyphsLower[c - 'a'];
            break;
        case 'A' ... 'Z':
            glyph = SfTextGlyphsUpper[c - 'A'];
            break;
        case '0' ... '9':
            glyph = SfTextGlyphsDigits[c - '0'];
            break;
        case ':':
            glyph = SfTextPunctGlyphs;
            break;
        case '?':
            glyph = SfTextPunctGlyphs + 12;
            break;
        case '!':
            glyph = SfTextPunctGlyphs + 16;
            break;
        case '.':
            glyph = SfTextPunctGlyphs + 8;
            break;
        case '/':
            glyph = SfTextPunctGlyphs + 4;
            break;
        case ',':
            glyph = SfTextPunctGlyphs + 28;
            break;
        case '\'':
            glyph = SfTextPunctGlyphs + 20;
            break;
        case '"':
            glyph = SfTextPunctGlyphs + 24;
            break;
        case '-':
            glyph = SfTextPunctGlyphs + 32;
            break;
        case '(':
            glyph = SfTextPunctGlyphs + 36;
            break;
        case ')':
            glyph = SfTextPunctGlyphs + 40;
            break;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_E)
        /* This large font also maps ';' and the degree sign, as the
         * Latin-1 PAL table does. */
        case ';':
            glyph = SfTextPunctGlyphs + 44;
            break;
        case 0xB0:
            glyph = SfTextPunctGlyphs + 48;
            break;
#endif
        default:
            glyph = 0;
            break;
        }
        ch->h = 8;
    }
#endif
    if (glyph != 0) {
        u = glyph[0];
        v = glyph[1];
        w = glyph[2];
        ch->u = u;
        ch->w = w;
        ch->v = v;
        r = w;
        if (mini) {
            return r + 1;
        }
        return r + 2;
    }
    ch->w = 0;
    return 0;
}
#endif


/* SF1 unit: demo_map_matches part 119 of 270 */
/* 0x8008798C: TextGetButtonIconGlyph (authored name; counterpart is an unnamed static text helper in the prototype (UnfilteredSyphon text.c func_80086710)). Looks up a controller-button icon glyph for a text escape code ('c'/'o', 'sq'/'se'/'st', 'x', 't', 'l1'/'l2', 'r1'/'r2') in the SfTextIconGlyphs u/v/width triples, fills the character's width, height 8 and texture u/v, and returns the advance (width + 2), or 0 for an unknown code. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t TextGetButtonIconGlyph(uint8_t *str, uint8_t *chPtr)
{
    typedef struct SfTextIconChar {
        uint8_t opaque00[8];
        int16_t w;
        int16_t h;
        uint8_t opaque0c[2];
        uint8_t u;
        uint8_t v;
    } SfTextIconChar;
    extern uint8_t SfTextIconGlyphs[];
    SfTextIconChar *ch = (SfTextIconChar *)chPtr;
    uint8_t *glyph;
    uint8_t u;
    uint8_t v;
    uint8_t w;

    glyph = 0;
    switch (str[0]) {
    case 'c':
    case 'o':
        glyph = SfTextIconGlyphs + 15;
        break;
    case 's':
        switch (str[1]) {
        case 'q':
            glyph = SfTextIconGlyphs + 21;
            break;
        case 'e':
            glyph = SfTextIconGlyphs + 24;
            break;
        case 't':
            glyph = SfTextIconGlyphs + 33;
            break;
        }
        break;
    case 'x':
        glyph = SfTextIconGlyphs + 18;
        break;
    case 't':
        glyph = SfTextIconGlyphs + 12;
        break;
    case 'l':
        switch (str[1]) {
        case '1':
            glyph = SfTextIconGlyphs + 6;
            break;
        case '2':
            glyph = SfTextIconGlyphs;
            break;
        }
        break;
    case 'r':
        switch (str[1]) {
        case '1':
            glyph = SfTextIconGlyphs + 9;
            break;
        case '2':
            glyph = SfTextIconGlyphs + 3;
            break;
        }
        break;
    }
    if (glyph != 0) {
        w = glyph[2];
        u = glyph[0];
        v = glyph[1];
        ch->w = w;
        ch->h = 8;
        ch->u = u;
        ch->v = v;
        return w + 2;
    }
    return 0;
}
#endif


