/* SF1 unit: main_a_retail part 11 of 278 */
/* InterfaceSetAddLevelSpecificNPCCallback: retail 0x8003B020, 16 bytes; prototype 0x8003B758 (SIPHON.MAP). */
void * InterfaceSetAddLevelSpecificNPCCallback(void * callback)
{
    extern void * SfInterfaceAddLevelSpecificNPCCallback;
    void *previous = SfInterfaceAddLevelSpecificNPCCallback;
    SfInterfaceAddLevelSpecificNPCCallback = callback;
    return previous;
}


/* SF1 unit: counterpart_matches part 83 of 128 */
/* 0x8003B030: InterfaceForceOff (prototype and demo MAP name). Shortens every running interface fade timer (seven words at gMultiTextures+0x128, inside that MAP data span) to one tick, switches the interface mode to 0 and animates it twice, then parks the six radar line polygons off screen and snaps the four slide rows to their start positions. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void InterfaceForceOff(void)
{
    typedef struct SfIfaceLinePoly {
        uint32_t pad_0[4];
        uint32_t xy0;
        uint32_t xy1;
    } SfIfaceLinePoly;
    typedef struct SfIfaceSlideRow {
        int32_t from_a;
        int32_t to_a;
        int32_t from_b;
        int32_t to_b;
        uint8_t pad_10[20];
    } SfIfaceSlideRow;
    extern SfIfaceSlideRow SfInterfaceSlideRows[4];
#ifdef SF_PS1_MATCHING
    extern int32_t sfIfaceMulti[] __asm__("gMultiTextures");
#define SF_IFO_FADE (sfIfaceMulti + 74)
    extern SfIfaceLinePoly sfIfaceLinePolys[6] __asm__("SfRadarLinePolysC");
#define SF_IFO_POLYS sfIfaceLinePolys
#else
    extern long gMultiTextures[];
#define SF_IFO_FADE ((int32_t *)gMultiTextures + 74)
    extern uint32_t SfRadarLinePolysC[6][6];
#define SF_IFO_POLYS ((SfIfaceLinePoly *)SfRadarLinePolysC)
#endif
    extern int32_t InterfaceSetMode(int32_t mode);
    extern uint8_t InterfaceAnimate(void);
    int32_t i;
    uint32_t off;
    SfIfaceLinePoly *poly;

    for (i = 1; i < 8; i++) {
        if (SF_IFO_FADE[i - 1] > 0) {
            SF_IFO_FADE[i - 1] = 1;
        }
    }
    InterfaceSetMode(0);
    InterfaceAnimate();
    InterfaceAnimate();
    i = 0;
    off = 0x04000400;
    poly = SF_IFO_POLYS;
    for (; i < 6; i++) {
        (poly++)->xy1 = off;
        SF_IFO_POLYS[i].xy0 = off;
    }
    SfInterfaceSlideRows[1].from_a = SfInterfaceSlideRows[0].from_a;
    SfInterfaceSlideRows[1].from_b = SfInterfaceSlideRows[0].from_b;
    for (i = 0; i < 4; i++) {
        SfInterfaceSlideRows[i].to_a = SfInterfaceSlideRows[i].from_a;
        SfInterfaceSlideRows[i].to_b = SfInterfaceSlideRows[i].from_b;
    }
}

/* SF1 unit: main_a_retail part 57 of 278 */
/* InterfacePlaceQuad: retail 0x8003B138, 196 bytes; prototype 0x8003B848 (SIPHON.MAP). */
void InterfacePlaceQuad(uint8_t * poly, uint32_t position, int32_t width, int32_t height)
{
    extern void * gInterfaceWindow;
    int16_t *xy = (int16_t *)&position;
    if (*(int32_t *)poly == 0)
        EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(poly));
    *(uint32_t *)(poly + 16) = ((xy[0] - width) & 0xffff) | ((xy[1] - height) << 16);
    *(uint32_t *)(poly + 20) = ((xy[0] + width) & 0xffff) | ((xy[1] - height) << 16);
    *(uint32_t *)(poly + 24) = ((xy[0] - width) & 0xffff) | ((xy[1] + height) << 16);
    *(uint32_t *)(poly + 28) = ((xy[0] + width) & 0xffff) | ((xy[1] + height) << 16);
}


/* SF1 unit: main_a_retail part 129 of 278 */
/* InterfaceChasePointerOff: retail 0x8003FCD4, 80 bytes; prototype 0x800400D8 (SIPHON.MAP). */
void InterfaceChasePointerOff(void)
{
    extern void * gInterfaceWindow;
    typedef SfMainAChase Chase;
    extern Chase SfInterfaceChasePointer;
    uint32_t *tag = &SfInterfaceChasePointer.poly_tag;
    SfInterfaceChasePointer.x = 0;
    SfInterfaceChasePointer.y = 0;
    SfInterfaceChasePointer.z = 0;
    if (*tag != 0)
        EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)tag);
}

/* InterfaceAnimate: retail 0x8003B1FC, 168 bytes; prototype 0x8003B90C (SIPHON.MAP). */
uint8_t InterfaceAnimate(void)
{
    extern uint8_t SfInterfaceAnimating;
    extern int32_t SfInterfaceMode;
    extern int32_t gInterfaceCurrentMode[1];
    typedef int32_t (*Animator)(int32_t active);
    extern Animator SfInterfaceAnimators[7];
    extern void SfInterfaceUpdate(void);
    uint8_t busy = 0;
    int32_t i;
    if (SfInterfaceAnimating) {
        for (i = 1; i < 8; i++) {
            if (i == SfInterfaceMode)
                busy |= SfInterfaceAnimators[i - 1](1);
            else
                busy |= SfInterfaceAnimators[i - 1](0);
        }
        if (!busy) {
            SfInterfaceAnimating = 0;
            gInterfaceCurrentMode[0] = SfInterfaceMode;
        }
    }
    SfInterfaceUpdate();
    return busy;
}


/* SF1 unit: upstream_named_reuse part 30 of 30 */
sint32 InterfaceSetRadarWorldRadius(sint32 a1)
{
    FUNCTION_MARKER(0x8003B2A4u, "SCUS_942.40");
    sint32 divisor = (sint32)((uint32)a1 << 5);
    sint32 horizontal, vertical;
#ifndef SF_PS1_MATCHING
    if (!divisor)
        _break(7u, 0u);
#endif
    horizontal = 98304 / divisor;
    vertical = -81920 / divisor;
    *SF_DRAFT_PTR(sint16, SF_UPSTREAM_RADAR_HORIZONTAL_SCALE_ADDR) = (sint16)horizontal;
    *SF_DRAFT_PTR(sint16, SF_UPSTREAM_RADAR_VERTICAL_SCALE_ADDR) = (sint16)vertical;
    return vertical;
}

/* SF1 unit: claude_main_r18_forced part 13 of 14 */
#ifdef SF_PS1_MATCHING
/* 0x8003B320: Claude v57z4 and MrSapps/UnfilteredSyphon 8950f27
 * interface.c. FORCED: offset_arithmetic for the two icon strides,
 * shaping_local sprite/count and none, depth pointer expressions and
 * the 16-byte origin helper block (block_barrier). */
void InterfaceSetup(void)
{
    typedef struct SfIsSprite { uint32_t w0; uint32_t w4; uint16_t w; uint16_t h; uint32_t w12; uint32_t w16; uint8_t r; uint8_t g; uint8_t b; uint8_t w23; uint32_t w24; uint32_t w28; uint32_t w32; uint32_t mode; uint32_t flags; } SfIsSprite;
    typedef struct SfIsTag { uint32_t addr; uint8_t r; uint8_t g; uint8_t b; uint8_t code; } SfIsTag;
    typedef struct SfIsF4 { uint32_t link; int32_t depth; SfIsTag tag; int32_t xy[4]; uint32_t pad; } SfIsF4;
    typedef struct SfIsF3 { uint32_t link; int32_t depth; SfIsTag tag; int32_t xy[3]; } SfIsF3;
    typedef struct SfIsG3 { uint32_t link; int32_t depth; SfIsTag tag; int32_t xy0; int32_t c1; int32_t xy1; int32_t c2; int32_t xy2; } SfIsG3;
    typedef struct SfIsG4 { uint32_t link; int32_t depth; SfIsTag tag; int32_t xy0; int32_t c1; int32_t xy1; int32_t c2; int32_t xy2; int32_t c3; int32_t xy3; uint32_t pad; } SfIsG4;
    typedef struct SfIsLine { uint32_t link; int32_t depth; SfIsTag tag; int32_t xy[2]; } SfIsLine;
    typedef struct SfIsMulti { uint32_t w[3]; } SfIsMulti;
    typedef struct SfIsPoint { int16_t x; int16_t y; } SfIsPoint;
    extern const SfTransformVector4 SfInterfaceCameraOrigin;
    extern uint8_t SfInterfaceCameraView[];
    extern SfIsSprite SfInterfaceBackdrop;
    extern SfIsG3 SfInterfaceChasePolyB;
    extern uint8_t SfWeaponRoundsText[];
    extern char SfWeaponRoundsFormat[];
    extern char SfWeaponRoundsBlank[];
    extern uint8_t SfRadarTextSprites[];
    extern SfIsF4 SfInterfaceBoxPolys[];
    extern const int32_t SfInterfaceBoxColors[];
    extern const SfIsPoint SfMeterOrigins[];
    extern SfIsF4 SfSniperBarPolys[];
    extern SfIsF3 SfSniperArrowPolys[];
    extern SfIsMulti SfWeaponIconMultis[];
    extern SfTransformVector4 SfInterfaceChasePointer;
    extern SfTransformVector4 mBombPosition;
    extern SfIsF4 SfRadarFramePolys[];
    extern SfIsG3 SfRadarCenterPoly;
    extern SfIsLine SfRadarLinePolys[];
    extern SfIsF4 SfRadarBlipPolys[];
    extern SfIsLine SfRadarLinePolysB[];
    extern SfIsF4 SfRadarNpcBlipPolys[];
    extern int16_t SfRadarNpcIds[];
    extern SfIsG4 SfRadarNpcArrowPolys[];
    extern int32_t SfRadarNpcWords[];
    extern SfIsF4 SfRadarPlayerPoly;
    extern SfIsG3 SfInterfaceChasePoly;
    extern char SfCountdownText[];
    extern SfIsLine SfRadarLinePolysC[];
    extern SfIsLine SfTargetCursorPolys[];
    extern long gMultiTextures[];
    extern int16_t SfHealthMeterRect[];
    extern int16_t SfHealthMeterClut[];
    extern int32_t SfViralRadarOn;
    extern void *gInterfaceWindow;
    extern int32_t SfRadarLineColor;
    extern int32_t SfRadarPolyColor;
    extern int32_t SfTargetCursorActive;
    extern int32_t SfCountdownTimer;
    extern int32_t SfCountdownStep;
    extern int32_t SfWeaponShownWeapon;
    extern uint16_t SfWeaponRoundsStringId;
    extern uint16_t SfCountdownTextId;
    extern uint16_t SfRadarTextIds[3];
    extern uint8_t SfInterfaceAnimating;
    extern int32_t SfWeaponSelectHoldCount;
    extern void isGetResolution(uint16_t *w, uint16_t *h) __asm__("EGSDeviceGraphicsGetResolution");
    extern void isCameraCreate(int32_t a, const SfTransformVector4 *pos, int32_t b, void *view, int32_t c, int32_t d, int32_t e, void **out) __asm__("EGSCameraCreate");
    extern SfIsSprite *isSpriteGet(uint32_t id) __asm__("sf_ui_sprite_get");
    extern void isSuperSetXY(SfIsSprite *s, int32_t n, int32_t x, int32_t y) __asm__("SpriteSuperSetXY");
    extern void isMultiCreate(SfIsMulti *m, int32_t n, SfIsSprite *s) __asm__("sf_ui_multi_create");
    extern void isTransparency(SfIsSprite *s, int32_t mode) __asm__("EGSTextureSetSpriteTransparency");
    extern void isAddSprite(void *win, SfIsSprite *s) __asm__("EGSDisplayAddSprite");
    extern void isAddPoly(void *win, void *p) __asm__("EGSDisplayAddPoly");
    extern void isLineF(void *p, int32_t c, int32_t xy0, int32_t xy1) __asm__("EGSDisplayBuildLineF");
    extern void isPoly3F(void *p, int32_t c, int32_t xy0, int32_t xy1, int32_t xy2) __asm__("EGSDisplayBuildPoly3F");
    extern void isPoly4F(void *p, int32_t c, int32_t xy0, int32_t xy1, int32_t xy2, int32_t xy3) __asm__("EGSDisplayBuildPoly4F");
    extern void isPoly3G(void *p, int32_t c0, int32_t xy0, int32_t xy1, int32_t xy2, int32_t c1, int32_t c2) __asm__("EGSDisplayBuildPoly3G");
    extern void isPoly4G(void *p, int32_t c0, int32_t xy0, int32_t xy1, int32_t xy2, int32_t xy3, int32_t r, int32_t g, int32_t b) __asm__("EGSDisplayBuildPoly4G");
    extern void isSniperInit(void) __asm__("ObjectAimModeReset");
    extern void isSpriteInitTemporary(void) __asm__("SpriteInitTemporary");
    extern void isTextInit(void *sprites, int32_t n) __asm__("TextSpriteInitialize");
    extern uint16_t isTextAdd(char *fmt, void *sprites, int32_t x, int32_t y) __asm__("TextAddPersistentString");
    extern uint16_t isTextReplace(uint16_t id, char *text) __asm__("TextReplaceString");
    extern void isTextIntensity(uint16_t id, int32_t r, int32_t g, int32_t b) __asm__("TextSetStringIntensity");
    extern void isSetMode(int32_t mode) __asm__("InterfaceSetMode");
    extern void isRadarColors(int32_t poly, int32_t line, int32_t text) __asm__("InterfaceRadarSetColors");
    extern void isSetNpcCallback(void *cb) __asm__("InterfaceSetAddLevelSpecificNPCCallback");
    extern void isSetRadarRadius(int32_t r) __asm__("InterfaceSetRadarWorldRadius");
    extern void isPost(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) __asm__("SysPostMessage");
    extern void isLoadImage(int16_t *rect, int16_t *pixels) __asm__("LoadImage");
#define SF_IS_OFF 0x04000400
#define SF_IS_SEMI(t) ((t)->code |= 2)
    SfTransformVector4 pos;
    uint16_t w;
    uint16_t h;
    int32_t i, off, multi;
    int32_t j;
    int32_t n;
    SfIsSprite *spr;

    pos = SfInterfaceCameraOrigin;
    SfViralRadarOn = 0;
    SfInterfaceChasePointer.x = 0;
    SfInterfaceChasePointer.y = 0;
    SfInterfaceChasePointer.z = 0;
    mBombPosition.x = 0;
    mBombPosition.y = 0;
    mBombPosition.z = 0;
    isGetResolution(&w, &h);
    isCameraCreate(0, &pos, 1, SfInterfaceCameraView, 3, 3, 300, &gInterfaceWindow);
    ((uint16_t *)gInterfaceWindow)[3] |= 1;
    for (i = 1, multi = sizeof(SfIsMulti), off = sizeof(SfUiDescription); i < 23;
         multi += sizeof(SfIsMulti), i++, off += sizeof(SfUiDescription)) {
        const SfUiDescription *def;
        int32_t k;

        def = (const SfUiDescription *)((uint8_t *)sf_ui_descriptions + off);
        spr = isSpriteGet(def->sprite_id);
        n = def->count;
        isSuperSetXY(spr, n, 400, 400);
        isMultiCreate((SfIsMulti *)((uint8_t *)SfWeaponIconMultis + multi), n, spr);
        k = 0;
        if (n != 0) {
            SfIsSprite *s = spr;
            int32_t c = n;
            do {
                s[k].mode = 0;
                s[k].flags = 0;
            } while (++k < c);
        }
    }
    {
        SfIsSprite *bg = &SfInterfaceBackdrop;

        *bg = *isSpriteGet(0);
        bg->mode = 7;
        isTransparency(bg, 1);
        isAddSprite(gInterfaceWindow, bg);
        bg->h = 1;
        bg->w = 1;
    }
    for (i = 0; i < 2; i++) {
        isPoly4F(&SfRadarFramePolys[i], 0x503028, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF);
        (&SfRadarFramePolys[i])->depth = 3;
        SF_IS_SEMI(&SfRadarFramePolys[i].tag);
        SfRadarFramePolys[i].link = 0;
    }
    isPoly3G(&SfRadarCenterPoly, 0, SF_RADAR_CENTER_XY, SF_IS_OFF, SF_IS_OFF, 0x503028, 0x503028);
    SfRadarCenterPoly.depth = 4;
    SfRadarCenterPoly.link = 0;
    SF_IS_SEMI(&SfRadarCenterPoly.tag);
    for (i = 0; i < 5; i++) {
        isLineF(&SfRadarLinePolys[i], 0xE77E6B, SF_IS_OFF, SF_IS_OFF);
        (&SfRadarLinePolys[i])->depth = 2;
        SF_IS_SEMI(&SfRadarLinePolys[i].tag);
        SfRadarLinePolys[i].link = 0;
    }
    for (i = 0; i < 2; i++) {
        isPoly4F(&SfRadarBlipPolys[i], 0xE77E6B, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF);
        SfRadarBlipPolys[i].link = 0;
        SF_IS_SEMI(&SfRadarBlipPolys[i].tag);
    }
    SfRadarLineColor = 0xE77E6B;
    SfRadarPolyColor = 0x503028;
    for (i = 0; i < 4; i++) {
        isLineF(&SfRadarLinePolysB[i], 0xE77E6B, SF_IS_OFF, SF_IS_OFF);
        (&SfRadarLinePolysB[i])->depth = 2;
        SF_IS_SEMI(&SfRadarLinePolysB[i].tag);
        SfRadarLinePolysB[i].link = 0;
    }
    for (i = 0; i < 6; i++) {
        isPoly4F(&SfRadarNpcBlipPolys[i], 0, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF);
        SfRadarNpcBlipPolys[i].link = 0;
        SfRadarNpcIds[i] = -1;
        isPoly4G(&SfRadarNpcArrowPolys[i], 0x400040, 0, 0, 0, 0, 255, 255, 255);
        (&SfRadarNpcArrowPolys[i])->depth = 3;
        SF_IS_SEMI(&SfRadarNpcArrowPolys[i].tag);
        SfRadarNpcArrowPolys[i].link = 0;
        SfRadarNpcWords[i] = 0;
    }
    isPoly4F(&SfRadarPlayerPoly, 0xFFFFFF, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF, SF_IS_OFF);
    SfRadarPlayerPoly.depth = 1;
    SfRadarPlayerPoly.link = 0;
    isPoly3G(&SfInterfaceChasePoly, 0xFEC4C4, SfRdRadarOrigin(), 0, 0, 0x75583E, 0x75583E);

    SfInterfaceChasePoly.link = 0;
    isPoly3G(&SfInterfaceChasePolyB, 0xFEC4C4, 0, 0, 0, 0x75583E, 0x75583E);
    SfInterfaceChasePolyB.link = 0;
    SfTargetCursorActive = 0;
    isSniperInit();
    isSpriteInitTemporary();
    SfCountdownTimer = 0x7FFFFFFF;
    SfCountdownStep = 0x7FFFFFFF;
    SfWeaponShownWeapon = 0;
    isTextInit(SfWeaponRoundsText, 6);
    SfWeaponRoundsStringId = isTextAdd(SfWeaponRoundsFormat, SfWeaponRoundsText, 400, 400);
    SfWeaponRoundsStringId = isTextReplace(SfWeaponRoundsStringId, SfWeaponRoundsBlank);
    isTextIntensity(SfWeaponRoundsStringId, 208, 208, 208);
    SfCountdownTextId = 0xFFFF;
    isTextInit(SfCountdownText, SF_COUNTDOWN_SPRITES);
    isTextInit(SfRadarTextSprites, SF_RADAR_TEXT_SPRITES);
    SfRadarTextIds[0] = 0xFFFF;
    SfRadarTextIds[1] = 0xFFFF;
    SfRadarTextIds[2] = 0xFFFF;
    for (i = 0; i < 4; i++) {
        const SfIsPoint *pt = &SfMeterOrigins[i];
        int32_t top = (uint16_t)pt->x | ((uint32_t)pt->y << 16);
        int32_t bottom = (uint16_t)pt->x | ((uint32_t)(pt->y + 4) << 16);

        isPoly4F(&SfInterfaceBoxPolys[i], SfInterfaceBoxColors[i], top, top, bottom, bottom);
        SF_IS_SEMI(&SfInterfaceBoxPolys[i].tag);
        (&SfInterfaceBoxPolys[i])->depth = 1;
        SfInterfaceBoxPolys[i].link = 0;
        isAddPoly(gInterfaceWindow, &SfInterfaceBoxPolys[i]);
        if (i > 0) {
            for (j = 0; j < 2; j++) {
                int32_t k = (i - 1) * 2 + j;
                SfIsLine *line = &SfRadarLinePolysC[k];

                isLineF(line, 0xE77E6B, SF_IS_OFF, SF_IS_OFF);
                /* Retail clears the outer index, not the line just built. */
                SfRadarLinePolysC[i].link = 0;
                isAddPoly(gInterfaceWindow, line);
                SF_IS_SEMI(&SfRadarLinePolysC[k].tag);
                line->depth = 0;
            }
        }
    }
    for (i = 0; i < 36; i++) {
        isLineF(&SfTargetCursorPolys[i], 0x106010, SF_IS_OFF, SF_IS_OFF);
        SF_IS_SEMI(&SfTargetCursorPolys[i].tag);
        SfTargetCursorPolys[i].link = 0;
    }
    for (i = 0; i < 26; i++) {
        isPoly4F(&SfSniperBarPolys[i], 0x40FF40, 0, 0, 0, 0);
        SfSniperBarPolys[i].link = 0;
    }
    for (i = 0; i < 2; i++) {
        isPoly3F(&SfSniperArrowPolys[i], 0x106010, 0, 0, 0);
        SfSniperArrowPolys[i].link = 0;
    }
    for (i = 45; i < 59; i++) {
        SfIsSprite *spr = isSpriteGet(i);

        isTransparency(isSpriteGet(i), 1);
        spr->b = 64;
        spr->g = 64;
        spr->r = 64;
        spr->flags = 0;
    }
    sf_ui_direction_first = 0;
    sf_ui_direction_second = (SfUiDirectionSprite *)isSpriteGet(51);
    isSetMode(0);
    SfInterfaceAnimating = 1;
    {
        int32_t none = -1;
        for (i = 7; i >= 0; i--) {
            gMultiTextures[i + 73] = none;
        }
    }
    isRadarColors(0x503028, 0xE77E6B, 0xD0D0D0);
    SfWeaponSelectHoldCount = -5;
    isSetNpcCallback(0);
    isSetRadarRadius(60);
    isPost(14, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
    isLoadImage(SfHealthMeterRect, SfHealthMeterClut);
#undef SF_IS_OFF
#undef SF_IS_SEMI
}
#endif


/* SF1 unit: demo_map_matches part 95 of 270 */
/* 0x8003BD80: InterfaceCycleRadarArrows (authored name; counterpart unnamed in both MAPs). Cycles the six radar NPC arrow primitives on gSystemTick modulo 6: adds the current slot's arrow to the interface window when its radar word is at least 3686 and it is not yet listed, and deletes listed arrows other than the current and previous slots. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void InterfaceCycleRadarArrows(void)
{
    extern uint32_t gSystemTick; extern void *gInterfaceWindow; extern int32_t SfRadarNpcWords[]; extern uint32_t SfRadarNpcArrowPolys[6][12]; extern int32_t EGSDisplayDeletePoly(SfDisplayView *view, uint32_t *poly);
    uint32_t *poly;
    int32_t slot;
    int32_t prev;
    int32_t i;

    slot = gSystemTick % 6;
    prev = 5;
    if (slot != 0)
        prev = slot - 1;
    for (i = 0, poly = SfRadarNpcArrowPolys[0]; i < 6; poly += 12, i++) {
        if (slot == i && SfRadarNpcWords[i] >= 3686) {
            if (poly[0] == 0)
                EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, poly);
        } else if (i != prev && poly[0] != 0) {
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, poly);
        }
    }
}
#endif


/* SF1 unit: claude_main_r7_forced part 7 of 10 */
/* 0x8003BE84: InterfaceUpdateRadarBlipColor (counterpart of the prototype interface.c func_8003C4F8, unnamed in SIPHON.MAP). Radar NPC blip colour: stores the slot's threat level, maps it to red/yellow/green (negative = 0xFA6464), steps the blip colour toward it by at most 10 per channel (the prototype's inline iStepColor over the two colours' addresses) and, when the slot holds the player's current target in target mode, blends the player marker colour toward 0x503028 with rcos(gSystemTick). FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void InterfaceUpdateRadarBlipColor(int32_t slot, int32_t level)
{
    typedef struct SfRbPoly {
        uint8_t tag[12];
        uint32_t color;
        uint8_t xy[20];
    } SfRbPoly;
    typedef union SfRbColor {
        int32_t w;
        uint8_t c[4];
    } SfRbColor;
    typedef struct SfRbTarget {
        int16_t targetId;
    } SfRbTarget;
    typedef struct SfRbGobj {
        uint8_t pad00[20];
        SfRbTarget *target;
    } SfRbGobj;
    extern int32_t SfRadarNpcWords[];
    extern SfRbPoly SfRadarNpcBlipPolys[];
    extern int16_t SfRadarNpcIds[];
    extern SfRbPoly SfRadarPlayerPoly;
    extern uint8_t SfByte_80116B7C;
    extern SfRbGobj *sfRbPlayer __asm__("gObjPlayer");
    extern uint32_t gSystemTick;
    extern int rcos(int a);
    SfRbPoly *blip;
    int32_t k;
    SfRbColor cur;
    SfRbColor want;
    int32_t c;

    SfRadarNpcWords[slot] = level;
    blip = &SfRadarNpcBlipPolys[slot];
    if (level < 0) {
        level = 0xFA6464;
    } else if (level < 0x553) {
        level *= 0x300;
        k = level >> 12;
        if (level < 0) {
            k = -(-level >> 12);
        }
        level = (k & 0xFF) | 0xFF00;
    } else if (level < 0xAA7) {
        level = (level - 0x553) * 0x300;
        k = level >> 12;
        if (level < 0) {
            k = -(-level >> 12);
        }
        level = ((~k & 0xFF) << 8) | 0xFF;
    } else {
        level = 0xFF;
    }
    cur.w = blip->color;
    want.w = level;
    {
        SfRbColor *pc = &cur;
        SfRbColor *pw = &want;

        for (c = 0; c < 3; c++) {
            if (pw->c[c] < pc->c[c]) {
                pw->c[c] = (pw->c[c] < pc->c[c] - 10) ? pc->c[c] - 10 : pw->c[c];
            } else {
                int32_t v = pw->c[c];

                if (pc->c[c] + 10 < v) {
                    v = pc->c[c] + 10;
                }
                pw->c[c] = v;
            }
        }
    }
    level = want.w;
    blip->color = level | 0x28000000;
    if (sfRbPlayer->target->targetId == SfRadarNpcIds[slot] && SfByte_80116B7C) {
        /* FORCED: unused is never referenced; it only gives the 48-byte frame retail reserves (cur/want at sp+16/20,
           8 dead bytes at sp+24..31, mix at sp+32), as the unused array of the prototype func_8003C4F8 does. Without
           it the frame is 40 bytes (best natural result 131/139 words, only the mix offset and frame differ). */
        uint8_t unused[8];
        uint8_t mix[4];
        uint8_t *m = mix;
        int32_t t;
        int32_t i;

        cur.w = level;
        want.w = 0x503028;
        t = (rcos(gSystemTick << 8) + 0x1000) >> 5;
        m[3] = 0;
        for (i = 0; i < 3; i++) {
            m[i] = (t * cur.c[i] + (0x100 - t) * want.c[i]) >> 8;
        }
        SfRadarPlayerPoly.color = *(int32_t *)mix | 0x28000000;
    }
}
#endif


/* SF1 unit: claude_main_r12_forced */
/* Claude match-main round 12 (2026-12-13): FORCED MAIN routines (see each row's forced_match and the FORCED: comments), each
   started from its MrSapps/UnfilteredSyphon prototype counterpart. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8003E2D4: InterfacePlaceRadarHeading (prototype interface.c func_8003E894, a static with no MAP entry). Radar heading marks: rotates the player's flat facing by the radar matrix (ApplyMatrixLV), builds the player arrow (SfInterfaceChasePoly) from it through the radar centre offset, and places up to two compass letter quads (SfRadarBlipPolys) from the heading table SfCompassRects, parking the unused one. Same as the prototype. FORCED (shaping_local): FORCED: the radar point helper SfRdRadarXY (main_a_inline.h) keeps the prototype's never-referenced 8-byte leftover block, which only reserves retail's frame bytes; best natural 253/259 (frame only). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/interface.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void InterfacePlaceRadarHeading(SfRdMatrix *m)
{
    extern SfRdGobj *sfPlayer_ __asm__("gObjPlayer");
    extern SfRdPolyG3 sfChasePoly_ __asm__("SfInterfaceChasePoly");
    extern SfRdRect sfCompass_[][2] __asm__("SfCompassRects");
    extern SfRdPoly4 sfBlips_[] __asm__("SfRadarBlipPolys");
    extern void sfNormal_(SfRdVec *, SfRdVec *) __asm__("GTEMath_VectorNormal");
    extern void sfApplyLV_(SfRdMatrix *, SfRdVec *, SfRdVec *) __asm__("ApplyMatrixLV");
    extern int32_t sfAtan2_(int32_t, int32_t) __asm__("ratan2");
    SfRdVec dir;
    int32_t sx;
    int32_t sz;
    int32_t tipX;
    int32_t tipY;
    int32_t sideX;
    int32_t sideY;
    int32_t xy0;
    int32_t xy1;
    int32_t xy2;
    int32_t angle;
    SfRdRect *r;
    SfRdPoly4 *poly;
    int32_t i;

    dir.vx = sfPlayer_->anim->frame->m[0][2];
    dir.vy = sfPlayer_->anim->frame->m[1][2];
    dir.vz = sfPlayer_->anim->frame->m[2][2];
    dir.vy = 0;
    sfNormal_(&dir, &dir);
    sfApplyLV_(m, &dir, &dir);
    sx = 1;
    if (dir.vx < 0) {
        sx = -1;
    }
    sz = 1;
    if (dir.vz < 0) {
        sz = -1;
    }
    tipX = (SF_RD_FIX12(dir.vx * 24) - sx) / 8;
    tipY = (SF_RD_FIX12(-dir.vz * 20) - sz) / 8;
    sideY = (SF_RD_FIX12(dir.vx * 20) - sx) / 6;
    sideX = (SF_RD_FIX12(-dir.vz * 24) - sz) / 6;
    xy0 = SfRdRadarXY((tipX & 0xFFFF) | (tipY << 16));
    xy1 = SfRdRadarXY(((sideX - tipX) & 0xFFFF) | ((-sideY - tipY) << 16));
    xy2 = SfRdRadarXY(((-sideX - tipX) & 0xFFFF) | ((sideY - tipY) << 16));
    sfChasePoly_.xy0 = xy0;
    sfChasePoly_.xy1 = xy1;
    sfChasePoly_.xy2 = xy2;
    dir.vx = m->m[0][2];
    dir.vy = m->m[1][2];
    dir.vz = m->m[2][2];
    angle = sfAtan2_(dir.vz, dir.vx);
    angle += 0x100;
    if (angle < 0) {
        angle += 0x1000;
    }
    angle = SF_RD_FIX12(angle * 8);
    r = sfCompass_[angle];
    poly = sfBlips_;
    for (i = 0; i < 2; i++, r++, poly++) {
        if (r->x == 0) {
            break;
        }
        poly->xy[0] = (r->x & 0xFFFF) | ((r->y & 0xFFFF) << 16);
        poly->xy[1] = ((r->x + r->w) & 0xFFFF) | ((r->y & 0xFFFF) << 16);
        poly->xy[2] = (r->x & 0xFFFF) | (((r->y + r->h) & 0xFFFF) << 16);
        poly->xy[3] = ((r->x + r->w) & 0xFFFF) | (((r->y + r->h) & 0xFFFF) << 16);
    }
    for (; i < 2; i++, poly++) {
        poly->xy[0] = poly->xy[1] = poly->xy[2] = poly->xy[3] = 0x04000400;
    }
}
#endif

/* 0x800410D0: InterfaceModeRadarAnimate (prototype interface.c func_8004146C, a static with no MAP entry). Radar zoom animation step: hides the target cursor when the mode shows no radar; steps the zoom level (InterfaceStepAnimLevel) and at its ends removes/adds the radar and its gauge lines; then lays out the radar frame quads, centre arrow and grid lines for the level, the gauge lines from the meter origins and the weapon icons and rounds/countdown text. Same as the prototype. FORCED (shaping_local): FORCED: the radar point helper SfRdRadarXY (main_a_inline.h) keeps the prototype's never-referenced 8-byte leftover block; best natural 458/472 (frame only). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/interface.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
uint8_t InterfaceModeRadarAnimate(uint8_t active)
{
    extern int32_t sfMode_ __asm__("SfInterfaceMode");
    extern const uint8_t sfModeShown_[] __asm__("SfInterfaceModeShown");
    extern int32_t sfSteps_[] __asm__("SfInterfaceModeSteps");
    extern uint8_t sfRadarOn_ __asm__("sf_lower_radar_enabled_byte");
    extern void *sfWindow_ __asm__("gInterfaceWindow");
    extern SfRdLine sfLinesB_[] __asm__("SfRadarLinePolysB");
    extern SfRdPoly4 sfFrame_[] __asm__("SfRadarFramePolys");
    extern SfRdPolyG3 sfCenter_ __asm__("SfRadarCenterPoly");
    extern SfRdLine sfLines_[] __asm__("SfRadarLinePolys");
    extern const SfRdPoint sfOrigins_[] __asm__("SfMeterOrigins");
    extern SfRdMulti sfIcons_[] __asm__("SfWeaponIconMultis");
    extern uint16_t sfRoundsText_ __asm__("SfWeaponRoundsStringId");
    extern uint16_t sfCountdownText_ __asm__("SfCountdownTextId");
    extern void iDeleteTargetCursor(void);
    extern void iInterfaceRadarRemove(void);
    extern void iInterfaceRadarAdd(void);
    extern uint8_t InterfaceStepAnimLevel(uint8_t active, int32_t *level);
    extern void InterfaceInitLinePolys(SfRdLine *lines, int32_t n, int32_t color, int32_t semi);
    extern void sfDeletePoly_(void *window, void *poly) __asm__("EGSDisplayDeletePoly");
    extern void sfSetMultiXY_(SfRdMulti *multi, int32_t x, int32_t y) __asm__("SpriteSetMultiXY");
    extern void sfMoveString_(uint16_t id, int32_t x, int32_t y) __asm__("TextMoveString");
    int32_t *level;
    int32_t lvl;
    int32_t w;
    int32_t h;
    int32_t i;
    int32_t len;
    int32_t x;
    int32_t y;
    SfRdLine *line;

    if (sfModeShown_[sfMode_] == 0 && !active) {
        iDeleteTargetCursor();
        return 0;
    }
    level = &sfSteps_[1];
    if (!InterfaceStepAnimLevel(active, level)) {
        return 0;
    }
    lvl = *level;
    if (!active) {
        if (lvl < 0) {
            if (sfRadarOn_) {
                iInterfaceRadarRemove();
            }
            for (i = 0; i < 4; i++) {
                line = &sfLinesB_[i];
                if (line->link) {
                    sfDeletePoly_(sfWindow_, line);
                }
            }
            return 0;
        }
        iDeleteTargetCursor();
    } else if (lvl == 0) {
        if (sfRadarOn_) {
            iInterfaceRadarAdd();
        }
        InterfaceInitLinePolys(sfLinesB_, 4, 0xE77E6B, 1);
    }

    w = lvl * 2;
    h = lvl * 20 / 12;
    sfFrame_[0].xy[0] = SfRdRadarXY(SF_RD_XY(-w, -h));
    sfFrame_[0].xy[1] = SfRdRadarXY(SF_RD_XY(w, -h));
    sfFrame_[0].xy[2] = SfRdRadarXY(SF_RD_XY(-w, h));
    sfFrame_[0].xy[3] = SfRdRadarXY(SF_RD_XY(w, h));
    sfCenter_.xy1 = SfRdRadarXY(SF_RD_XY(-w, -h));
    sfCenter_.xy2 = SfRdRadarXY(SF_RD_XY(w, -h));
    line = sfLines_;
    line->xy0 = SfRdRadarXY(SF_RD_XY(-w, 0));
    line->xy1 = SfRdRadarXY(SF_RD_XY(w - 1, 0));

    w = lvl * 18 / 12 * lvl / 12;
    h = lvl * 15 / 12 * lvl / 12;
    sfFrame_[1].xy[0] = SfRdRadarXY(SF_RD_XY(-w, -h));
    sfFrame_[1].xy[1] = SfRdRadarXY(SF_RD_XY(w, -h));
    sfFrame_[1].xy[2] = SfRdRadarXY(SF_RD_XY(-w, h));
    sfFrame_[1].xy[3] = SfRdRadarXY(SF_RD_XY(w, h));

    h -= 7;
    if (h < 0) {
        h = 0;
    }
    w = h ? 9 : 0;
    for (i = 1; i < 5; i++) {
        line[i].xy0 = SfRdRadarXY(SF_RD_XY((i & 1) ? w : -w, (i & 1) ? h : -h));
        line[i].xy1 = SfRdRadarXY(SF_RD_XY((i & 2) ? w : -w, (i & 2) ? -h : h));
    }

    line = sfLinesB_;
    line->xy0 = SF_RD_XY(-182, -94 - SF_HUD_VERTICAL_OFFSET);
    line->xy1 = SF_RD_XY(-182, lvl * 30 / 12 - 94 - SF_HUD_VERTICAL_OFFSET);
    for (i = 1; i < 4; i++) {
        len = sfOrigins_[i].vx;
        len += 178;
        len = len * lvl / 12 * 4 - len * 3;
        if (len > 0) {
            line[i].xy0 = SF_RD_XY(-181, sfOrigins_[i].vy);
            line[i].xy1 = SF_RD_XY(len - 182, sfOrigins_[i].vy);
        } else {
            line[i].xy0 = line[i].xy1 = 0x04000400;
        }
    }

    x = 404;
    x -= SfRdLevelScale(271, lvl);
    y = 91 + SF_HUD_VERTICAL_OFFSET;
    for (i = 0; i < 23; i++) {
        sfSetMultiXY_(&sfIcons_[i], x, y);
    }
    sfMoveString_(sfRoundsText_, x - 15, y + 3);
    if (sfCountdownText_ != 0xFFFF) {
        sfMoveString_(sfCountdownText_, -153, 130 + SF_HUD_VERTICAL_OFFSET - lvl * 80 / 12);
    }
    return 1;
}
#endif

/* 0x8003C0B0: InterfacePlaceRadarBlip (prototype interface.c func_8003C724, a static with no MAP entry). Places an NPC's radar blip: clamps the radar position to the current zoom extent, sets the four corners of the NPC box (eight when the NPC is the player's target in target mode, the extra four on the target box) through the radar centre offset, and for an NPC whose word is at least 0xE66 builds the direction arrow from the bearing +-0xAA clipped to the radar edge. Same as the prototype; the corner switch uses the retail jump table at 0x80011CD8 (rodata slot). FORCED (shaping_local): FORCED: the radar point helper SfRdRadarXY (main_a_inline.h) keeps the prototype's never-referenced 8-byte leftover block; best natural 337/410. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/interface.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void InterfacePlaceRadarBlip(int32_t slot, SfRdVec *pos)
{
    extern int32_t sfSteps_[] __asm__("SfInterfaceModeSteps");
    extern SfRdPGobj *sfPlayer_ __asm__("gObjPlayer");
    extern int16_t sfNpcIds_[] __asm__("SfRadarNpcIds");
    extern uint8_t sfTargetMode_ __asm__("SfByte_80116B7C");
    extern SfRdPoly4 sfNpcBoxes_[] __asm__("SfRadarNpcBlipPolys");
    extern SfRdPoly4 sfTargetBox_ __asm__("SfRadarPlayerPoly");
    extern int32_t sfNpcWords_[] __asm__("SfRadarNpcWords");
    extern SfRdPoly30 sfArrows_[] __asm__("SfRadarNpcArrowPolys");
    extern int32_t sfAtan2_(int32_t, int32_t) __asm__("ratan2");
    extern int32_t sfSin_(int32_t) __asm__("rsin");
    extern int32_t sfCos_(int32_t) __asm__("rcos");
    int32_t w;
    int32_t h;
    int32_t x;
    int32_t y;
    int32_t n;
    int32_t i;
    int32_t d;
    int32_t cx;
    int32_t cy;
    int32_t xy;

    if (sfSteps_[1] >= 12) {
        w = 24;
        h = 20;
    } else {
        w = sfSteps_[1] * 2;
        h = sfSteps_[1] * 20 / 12;
    }
    x = pos->vx;
    y = pos->vy;
    if (x > w) {
        x = w;
    } else if (x < -w) {
        x = -w;
    }
    if (y > h) {
        y = h;
    } else if (y < -h) {
        y = -h;
    }
    n = 4;
    if (sfPlayer_->target->targetId == sfNpcIds_[slot] && sfTargetMode_) {
        n = 8;
    }
    for (i = 0; i < n; i++) {
        d = 1;
        if (i >= 4) {
            d = 2;
        }
        if (i & 1) {
            cx = x + d;
            if (w < cx) {
                cx = w;
            }
        } else {
            cx = x - d < -w ? -w : x - d;
        }
        if (i & 2) {
            cy = y + d;
            if (h < cy) {
                cy = h;
            }
        } else {
            cy = y - d < -h ? -h : y - d;
        }
        xy = SfRdRadarXY(SF_RD_XY(cx, cy));
        switch (i) {
        case 0:
            sfNpcBoxes_[slot].xy[0] = xy;
            break;
        case 1:
            sfNpcBoxes_[slot].xy[1] = xy;
            break;
        case 2:
            sfNpcBoxes_[slot].xy[2] = xy;
            break;
        case 3:
            sfNpcBoxes_[slot].xy[3] = xy;
            break;
        case 4:
            sfTargetBox_.xy[0] = xy;
            break;
        case 5:
            sfTargetBox_.xy[1] = xy;
            break;
        case 6:
            sfTargetBox_.xy[2] = xy;
            break;
        case 7:
            sfTargetBox_.xy[3] = xy;
            break;
        }
    }
    if (sfNpcWords_[slot] >= 0xE66) {
        SfRdPoint p[3];
        int32_t angle;
        int32_t a;
        int32_t s;
        int32_t c;

        angle = sfAtan2_(y, x);
        sfArrows_[slot].xy0 = SfRdRadarXY(0);
        for (i = 0; i < 2; i++) {
            if (i != 0) {
                a = angle - 0xAA;
            } else {
                a = angle + 0xAA;
            }
            s = sfSin_(a);
            c = sfCos_(a);
            if (s == 0) {
                p[i].vy = 0;
                p[i].vx = c > 0 ? 24 : -24;
            } else if (c == 0) {
                p[i].vx = 0;
                p[i].vy = s > 0 ? 20 : -20;
            } else {
                if (__builtin_abs(0x18000 / c) < __builtin_abs(0x14000 / s)) {
                    p[i].vy = SF_RD_FIX12(s * 31);
                    if (c > 0) {
                        p[i].vx = 24;
                    } else {
                        p[i].vx = -24;
                    }
                } else {
                    p[i].vx = SF_RD_FIX12(c * 31);
                    p[i].vy = s > 0 ? 20 : -20;
                }
            }
        }
        if (p[0].vx == p[1].vx || p[0].vy == p[1].vy) {
            p[2].vx = (p[0].vx + p[1].vx) / 2;
            p[2].vy = (p[0].vy + p[1].vy) / 2;
        } else {
            int32_t a0 = p[0].vx;
            int32_t a1 = p[1].vx;

            p[2].vx = (a0 >= 0 ? a0 : -a0) < (a1 >= 0 ? a1 : -a1) ? p[1].vx : p[0].vx;
            if (__builtin_abs(p[0].vy) < __builtin_abs(p[1].vy)) {
                p[2].vy = p[1].vy;
            } else {
                p[2].vy = p[0].vy;
            }
        }
        sfArrows_[slot].xy1 = SfRdRadarXY(SF_RD_XY(p[0].vx, p[0].vy));
        sfArrows_[slot].xy2 = SfRdRadarXY(SF_RD_XY(p[1].vx, p[1].vy));
        sfArrows_[slot].xy3 = SfRdRadarXY(SF_RD_XY(p[2].vx, p[2].vy));
    }
}
#endif

/* SF1 unit: main_a_retail part 234 of 278 */
/* iInterfaceRadarRemove: retail 0x8003C718, 428 bytes; prototype 0x8003CD8C (SIPHON.MAP). */
void iInterfaceRadarRemove(void)
{
    extern void * gInterfaceWindow;
    extern SfMainAChase SfInterfaceChasePointer;
    extern uint32_t SfRadarFramePolys[2][9];
    extern uint32_t SfRadarBlipPolys[2][9];
    extern uint32_t SfRadarCenterPoly[9];
    extern uint32_t SfRadarLinePolys[5][6];
    extern uint32_t SfRadarNpcBlipPolys[6][9];
    extern uint32_t SfRadarNpcArrowPolys[6][12];
    extern uint32_t SfRadarPlayerPoly[9];
    extern SfBombPoly mBombPoly;
    extern uint32_t SfInterfaceChasePoly[9];
    int32_t i;
    EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfRadarFramePolys[0]));
    EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfRadarFramePolys[1]));
    EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfRadarCenterPoly));
    for (i = 0; i < 5; i++)
        EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfRadarLinePolys[i]));
    i = 0;
    {
        uint32_t *arrow = SfRadarNpcArrowPolys[0];
        uint32_t *blip = SfRadarNpcBlipPolys[0];
        for (; i < 6; i++, blip += 9) {
            if (*blip != 0)
                EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(blip));
            if (*arrow != 0)
                EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(arrow));
            arrow += 12;
        }
    }
    i = 0;
    {
        uint32_t *poly = SfRadarBlipPolys[0];
        for (; i < 2; i++, poly += 9) {
            if (*poly != 0)
                EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(poly));
        }
    }
    if (SfRadarPlayerPoly[0] != 0)
        EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfRadarPlayerPoly));
    EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(SfInterfaceChasePoly));
    if (SfInterfaceChasePointer.poly_tag != 0)
        EGSDisplayDeletePoly((void *)(gInterfaceWindow), (void *)(&SfInterfaceChasePointer.poly_tag));
    mBombPoly.xy[0] = 0x04000400;
    mBombPoly.xy[1] = 0x04000400;
    mBombPoly.xy[2] = 0x04000400;
    mBombPoly.xy[3] = 0x04000400;
}


/* SF1 unit: game_control_callers part 4 of 4 */
uint32_t InterfaceRadarTurnOff(void)
{
    uint32_t result = SF_RADAR_ENABLED;
    if (result != 0u) {
        SF_RADAR_ENABLED = 0u;
        result = sf_lower_radar_remove_request();
    }
    return result;
}

uint32_t InterfaceRadarTurnOn(void)
{
    uint32_t result = SF_RADAR_ENABLED;
    if (result == 0u) {
        SF_RADAR_ENABLED = 1u;
        result = sf_lower_radar_add_request();
    }
    return result;
}

/* SF1 unit: main_a_retail part 222 of 278 */
/* iInterfaceRadarAdd: retail 0x8003C8F0, 328 bytes; prototype 0x8003CF64 (SIPHON.MAP). */
void iInterfaceRadarAdd(void)
{
    extern void * gInterfaceWindow;
    extern SfMainAChase SfInterfaceChasePointer;
    extern uint32_t SfRadarFramePolys[2][9];
    extern uint32_t SfRadarBlipPolys[2][9];
    extern uint32_t SfRadarCenterPoly[9];
    extern uint32_t SfRadarLinePolys[5][6];
    int32_t i;
    EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(SfRadarFramePolys[0]));
    EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(SfRadarFramePolys[1]));
    EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(SfRadarCenterPoly));
    for (i = 0; i < 5; i++)
        EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(SfRadarLinePolys[i]));
    {
        uint32_t *poly = (uint32_t *)((uint8_t *)&SfInterfaceChasePointer + 16);
        if (*poly == 0)
            EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(poly));
    }
    i = 0;
    {
        uint32_t *poly = SfRadarBlipPolys[0];
        for (; i < 2; i++, poly += 9) {
            if (*poly == 0)
                EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(poly));
        }
    }
    if ((SfInterfaceChasePointer.x != 0 || SfInterfaceChasePointer.y != 0 || SfInterfaceChasePointer.z != 0)
            && SfInterfaceChasePointer.poly_tag == 0)
        EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(&SfInterfaceChasePointer.poly_tag));
}


/* SF1 unit: main_a_retail part 205 of 278 */
/* InterfaceDeleteBomb: retail 0x8003CE88, 72 bytes; prototype 0x8003D4F4 (SIPHON.MAP). */
void InterfaceDeleteBomb(void)
{
    extern SfBombPoly mBombPoly;
    extern SfBombPosition mBombPosition;
    mBombPoly.xy[0] = mBombPoly.xy[1] = mBombPoly.xy[2] = mBombPoly.xy[3] = 0x04000400;
    mBombPosition.x = 0;
    mBombPosition.y = 0;
    mBombPosition.z = 0;
}

/* InterfaceRadarIsOn: retail 0x8003CA68, 12 bytes; prototype 0x8003D0DC (SIPHON.MAP). */
uint8_t InterfaceRadarIsOn(void)
{
    extern uint8_t sf_lower_radar_enabled_byte;
    return sf_lower_radar_enabled_byte;
}


/* SF1 unit: counterpart_matches part 48 of 128 */
#undef SF_LOS_SORTED

/* 0x8003CA74: Authored name (the SIPHON.MAP slot here is misaligned). Sets the radar
   polygon, line and text colours and keeps the primitives semi-transparent. */
void InterfaceRadarSetColors(int32_t poly_color, int32_t line_color, int32_t text_color)
{
    extern uint32_t SfRadarFramePolys[2][9];
    extern uint32_t SfRadarBlipPolys[2][9];
    extern uint32_t SfRadarCenterPoly[9];
    extern uint32_t SfRadarLinePolys[5][6];
    extern uint32_t SfRadarLinePolysB[4][6];
    extern uint32_t SfRadarLinePolysC[6][6];
    extern int32_t SfRadarPolyColor;
    extern int32_t SfRadarLineColor;
    extern uint16_t SfRadarTextIds[3];
    extern uint16_t SfWeaponRoundsStringId;
    extern int32_t SfCountdownState;
    extern uint8_t SfCountdownColorB[3];
    extern void TextSetStringIntensity(uint16_t id, uint8_t r, uint8_t g, uint8_t b);
    typedef struct { uint32_t tag; uint8_t r, g, b, code; } SfRadarPrimTag;
    int32_t i;
    uint8_t r;
    uint8_t g;
    uint8_t b;

    poly_color &= 0xFFFFFF;
    SfRadarPolyColor = poly_color;
    for (i = 0; i < 2; i++) {
        SfRadarFramePolys[i][3] = poly_color | 0x28000000;
        ((SfRadarPrimTag *)&SfRadarFramePolys[i][2])->code |= 2;
    }
    line_color &= 0xFFFFFF;
    SfRadarCenterPoly[3] = 0x30000000;
    SfRadarCenterPoly[5] = poly_color;
    SfRadarCenterPoly[7] = poly_color;
    SfRadarLineColor = line_color;
    ((uint8_t *)&SfRadarCenterPoly[3])[3] |= 2;
    for (i = 0; i < 5; i++) {
        SfRadarLinePolys[i][3] = line_color | 0x40000000;
        ((SfRadarPrimTag *)&SfRadarLinePolys[i][2])->code |= 2;
    }
    for (i = 0; i < 4; i++) {
        SfRadarLinePolysB[i][3] = line_color | 0x40000000;
        ((SfRadarPrimTag *)&SfRadarLinePolysB[i][2])->code |= 2;
    }
    for (i = 0; i < 6; i++) {
        SfRadarLinePolysC[i][3] = line_color | 0x40000000;
        ((SfRadarPrimTag *)&SfRadarLinePolysC[i][2])->code |= 2;
    }
    for (i = 0; i < 2; i++) {
        SfRadarBlipPolys[i][3] = line_color | 0x28000000;
        ((SfRadarPrimTag *)&SfRadarBlipPolys[i][2])->code |= 2;
    }
#ifdef SF_PS1_MATCHING
    *(int32_t *)SfCountdownColorB = text_color;
#else
    SfCountdownColorB[0] = ((uint8_t *)&text_color)[0];
    SfCountdownColorB[1] = ((uint8_t *)&text_color)[1];
    SfCountdownColorB[2] = ((uint8_t *)&text_color)[2];
#endif
    r = ((uint8_t *)&text_color)[0];
    g = ((uint8_t *)&text_color)[1];
    b = ((uint8_t *)&text_color)[2];
    if (SfRadarTextIds[0] != 0xFFFF)
        TextSetStringIntensity(SfRadarTextIds[0], r, g, b);
    if (SfRadarTextIds[1] != 0xFFFF)
        TextSetStringIntensity(SfRadarTextIds[1], r, g, b);
    if (SfRadarTextIds[2] != 0xFFFF)
        TextSetStringIntensity(SfRadarTextIds[2], r, g, b);
    TextSetStringIntensity(SfWeaponRoundsStringId, r, g, b);
    SfCountdownState = 5;
}


/* SF1 unit: main_a_retail part 158 of 278 */
/* InterfaceRemoveNPC: retail 0x8003CCD8, 120 bytes; prototype 0x8003D344 (SIPHON.MAP). */
void InterfaceRemoveNPC(int32_t index)
{
    extern int16_t SfRadarNpcIds[];
    extern int32_t SfRadarNpcWords[];
    int8_t *npc = *(int8_t **)(*(uint8_t **)((uint8_t *)&gameObjectsInfo[index] + 52) + 28);
    if (npc != 0) {
        int32_t slot = npc[77];
        if (SfRadarNpcIds[slot] != -1)
            SfRadarNpcIds[slot] = -1;
        SfRadarNpcWords[slot] = 0;
    }
}


/* SF1 unit: main_a_retail part 72 of 278 */
/* InterfaceViralRadarInit: retail 0x8003CD50, 124 bytes; prototype 0x8003D3BC (SIPHON.MAP). */
void InterfaceViralRadarInit(void)
{
    extern void * gInterfaceWindow;
    extern int32_t SfViralRadarOn;
    extern SfBombPoly mBombPoly;
    SfBombPoly *poly = &mBombPoly;
    EGSDisplayBuildPoly4F((uint32_t)(uintptr_t)poly, 0, 0x04000400, 0x04000400, 0x04000400, 0x04000400);
    poly->tag = 0;
    mBombPoly.code = 2;
    EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(poly));
    SfViralRadarOn = 1;
}


/* SF1 unit: main_a_retail part 33 of 278 */
/* InterfaceAddBomb: retail 0x8003CDCC, 188 bytes; prototype 0x8003D438 (SIPHON.MAP). */
void InterfaceAddBomb(int32_t index)
{
    extern uint32_t gameObjectsInfoWords[];
    typedef struct Matrix { int32_t opaque_00[5]; int32_t x, y, z; } Matrix;
    typedef struct Frame { uint8_t opaque_00[12]; Matrix *matrix; } Frame;
    typedef struct Gobj { uint8_t opaque_00[8]; Frame *frame; } Gobj;
    extern SfBombPosition mBombPosition;
    Gobj *gobj = *(Gobj **)((uint8_t *)(uintptr_t)gameObjectsInfoWords[0] + index * 76 + 52);
    mBombPosition.x = gobj->frame->matrix->x;
    mBombPosition.y = gobj->frame->matrix->y;
    mBombPosition.z = gobj->frame->matrix->z;
    mBombPosition.y = -mBombPosition.y;
    if (mBombPosition.x == 0 && mBombPosition.y == 0 && mBombPosition.z == 0)
        mBombPosition.y = 1;
    mBombPosition.index = index;
}


/* SF1 unit: claude_main_r7_forced part 5 of 10 */
/* 0x8003CED0: InterfacePlaceRadarBomb (counterpart of the prototype interface.c func_8003D53C, unnamed in SIPHON.MAP). Places the radar bomb marker: inside the radar range (|x| < 24, |y| < 20) it pulses the colour with gSystemTick, offsets the point to the radar centre (-153, 80) and places mBombPoly through InterfacePlaceQuad with the point passed as one packed word; otherwise it parks the quad off screen. FORCED (shaping_local): see the comment in the body. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in, if any. */
#ifdef SF_PS1_MATCHING
void InterfacePlaceRadarBomb(int32_t *pos)
{
    typedef union SfBpPoint {
        struct {
            int16_t vx, vy;
        } p;
        int32_t w;
    } SfBpPoint;
    typedef struct SfBpPoly {
        uint8_t tag[12];
        union {
            uint32_t word;
            uint8_t c[4];
        } color;
        uint32_t xy[4];
    } SfBpPoly;
    extern SfBpPoly mBombPoly;
    extern uint32_t gSystemTick;
    extern void sfPlaceQuad(SfBpPoly *poly, SfBpPoint pos, int32_t w, int32_t h) __asm__("InterfacePlaceQuad");
#define SF_BP_ABS(x) ({ int32_t _v = (x); if (_v < 0) _v = -_v; _v; })
#define SF_BP_ADD(a, b) ((a)->p.vx += (b)->p.vx, (a)->p.vy += (b)->p.vy)
    SfBpPoint pt;
    SfBpPoint center;
    uint32_t f;
    int32_t c;
    int32_t col;

    if (pos != 0) {
        if (SF_BP_ABS(pos[0]) < 24 && SF_BP_ABS(pos[1]) < 20) {
            center.w = SF_RADAR_CENTER_XY;
            f = ~gSystemTick & 7;
            c = f << 5;
            col = ((c | 0x1F) << 16) | ((c & 0xFF) << 8) | (c & 0xFF);
            mBombPoly.color.word = col | 0x28000000;
            pt.w = (uint16_t)pos[0] | ((uint16_t)pos[1] << 16);
            SF_BP_ADD(&pt, &center);
            {
                /* FORCED: unused is never referenced; it only gives the 40-byte frame retail reserves (pt/center at
                   sp+16/20, 8 dead bytes at sp+24..31), as the leftover block of the prototype func_8003D53C does.
                   Without it the frame is 32 bytes (best natural result 72/76 words, only the frame differs). */
                uint8_t unused[8];
            }
            sfPlaceQuad(&mBombPoly, pt, f >> 1, f >> 1);
            mBombPoly.color.c[3] |= 2;
            return;
        }
    }
    mBombPoly.xy[0] = 0x04000400;
    mBombPoly.xy[1] = 0x04000400;
    mBombPoly.xy[2] = 0x04000400;
#undef SF_BP_ABS
#undef SF_BP_ADD
}
#endif


/* SF1 unit: demo_map_matches part 93 of 270 */
/* 0x8003D000: InterfaceAddNPC (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Records an NPC's object index in the radar slot table by the NPC's radar slot byte, then for each of the two level-specific NPCs whose id matches and whose marker text is set adds a 60-tick text marker and calls the optional level-specific add callback. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void InterfaceAddNPC(int32_t index)
{
    extern char *gLevelSpecificNpcName; extern char *gLevelSpecificNpc2Name; extern int16_t gLevelSpecificNpcID; extern int16_t gLevelSpecificNpcID2; extern int16_t SfRadarNpcIds[]; extern void (*SfInterfaceAddLevelSpecificNPCCallback)(int16_t id); extern uint16_t TextAddMarker(uint16_t marker, char *str, int32_t ticks, void *sprites);
    uint8_t *npc;

    npc = *(uint8_t **)((uint8_t *)(uintptr_t)SF_CAS_OBJECT_STATE(index) + 28);
    SfRadarNpcIds[(int8_t)npc[77]] = index;
    if (gLevelSpecificNpcName != 0 && index == gLevelSpecificNpcID) {
        TextAddMarker(index, gLevelSpecificNpcName, 60, 0);
        if (SfInterfaceAddLevelSpecificNPCCallback != 0)
            SfInterfaceAddLevelSpecificNPCCallback((int16_t)index);
    }
    if (gLevelSpecificNpc2Name != 0 && index == gLevelSpecificNpcID2) {
        TextAddMarker(index, gLevelSpecificNpc2Name, 60, 0);
        if (SfInterfaceAddLevelSpecificNPCCallback != 0)
            SfInterfaceAddLevelSpecificNPCCallback((int16_t)index);
    }
}
#endif


/* SF1 unit: claude_main_r18_forced part 11 of 14 */
#ifdef SF_PS1_MATCHING
/* 0x8003D100: radar blips. Claude v55k and MrSapps/UnfilteredSyphon
 * 8950f27 interface.c:func_8003D76C. FORCED: block_barrier and four matrix
 * self-copies in SfRdRadarScale, shaping_local translation self-copies
 * and box snapshot, duplicate_alias packed delta view in SfRdXYAdd. */
void InterfaceRadarUpdate(void)
{
    typedef struct { int32_t x, y, z; } Move;
    typedef struct { int16_t id; uint8_t pad2[210]; int32_t threat; } Target;
    typedef struct { uint8_t pad0[82]; uint8_t mode; } Control;
    typedef struct {
        int16_t pad0, id;
        uint8_t pad4[8];
        Move *move;
        uint8_t pad16[4];
        Target *target;
        uint8_t pad24[4];
        Control *ctl;
    } Obj;
    typedef struct {
        int32_t def;
        uint8_t pad4[32];
        uint32_t flags;
        uint8_t pad40[12];
        Obj *runtime;
        uint8_t pad56[20];
    } Info;
    typedef struct { int16_t type; uint8_t pad2[18]; } Model;
    extern SfRdMatrix ***sfRdCamera __asm__("gCamera");
    extern Info *sfRdInfos __asm__("gameObjectsInfo");
    extern Model *sfRdModels __asm__("gameObjectsModelInfo");
    extern Obj *sfRdPlayer __asm__("gObjPlayer");
    extern int32_t sfRdPlayerOffset __asm__("gPlayerOffset");
    extern int32_t sfRdWindow __asm__("gInterfaceWindow");
    extern SfRdPoly4 sfRdBlips[] __asm__("SfRadarNpcBlipPolys");
    extern int16_t sfRdIds[] __asm__("SfRadarNpcIds");
    extern int32_t sfRdLevels[] __asm__("SfRadarNpcWords");
    extern SfRdPoly4 sfRdPlayerPoly __asm__("SfRadarPlayerPoly");
    extern SfRdVec sfRdBomb __asm__("mBombPosition");
    extern int32_t sfRdViral __asm__("SfViralRadarOn");
    extern uint8_t SfByte_80116976;
    extern uint8_t SfByte_80116B7C;
    extern int32_t SfWord_8011668C;
    extern void sfRdMatrixNormal(SfRdMat *a, SfRdMat *b) __asm__("MatrixNormal_0");
    extern void sfRdTranspose(SfRdMat *a, SfRdMat *b) __asm__("TransposeMatrix");
    extern void sfRdMul(SfRdMat *a, SfRdMat *b, SfRdMat *c) __asm__("MulMatrix0");
    extern void sfRdApply(SfRdMat *m, SfRdVec *a, SfRdVec *b) __asm__("ApplyMatrixLV");
    extern void sfRdAddPoly(int32_t w, SfRdPoly4 *p) __asm__("EGSDisplayAddPoly");
    extern void sfRdDeletePoly(int32_t w, SfRdPoly4 *p) __asm__("EGSDisplayDeletePoly");
    extern void InterfacePlaceRadarHeading(SfRdMat *m);
    extern void InterfacePlaceRadarBlip(int32_t i, SfRdVec *pos);
    extern void InterfaceUpdateRadarBlipColor(int32_t i, int32_t level);
    extern void InterfacePlaceRadarBomb(SfRdVec *pos);
    extern void InterfaceCycleRadarArrows(void);
    SfRdVec pos;
    SfRdMat m, scale;
    SfRdPoly4 *box;
    int32_t i, id, type, level;
    Obj *obj;
    SfRdPoly4 *base;

    SfRdRadarScale(&scale);
    m.rows.r[0].x = (**sfRdCamera)->m[0][0];
    m.rows.r[0].y = -(**sfRdCamera)->m[0][1];
    m.rows.r[0].z = (**sfRdCamera)->m[0][2];
    m.rows.r[1].x = -(**sfRdCamera)->m[1][0];
    m.rows.r[1].y = (**sfRdCamera)->m[1][1];
    m.rows.r[1].z = -(**sfRdCamera)->m[1][2];
    m.rows.r[2].x = (**sfRdCamera)->m[2][0];
    m.rows.r[2].y = -(**sfRdCamera)->m[2][1];
    m.rows.r[2].z = (**sfRdCamera)->m[2][2];
    m.t.x = (**sfRdCamera)->t[0];
    m.t.y = 0u - (**sfRdCamera)->t[1];
    m.t.z = (**sfRdCamera)->t[2];
    m.rows.r[2].y = 0;
    m.rows.r[1].z = 0;
    m.rows.r[1].x = 0;
    m.rows.r[0].y = 0;
    m.rows.r[1].y = 0x1000;
    sfRdMatrixNormal(&m, &m);
    sfRdTranspose(&m, &m);
    m.t.x = m.t.x;
    m.t.y = m.t.y;
    m.t.z = m.t.z;
    InterfacePlaceRadarHeading(&m);
    sfRdMul(&scale, &m, &m);
    base = sfRdBlips;
    for (i = 0; i < 6; i++) {
        box = &base[i];
        id = sfRdIds[i];
        if (id == -1) {
            SfRdPoly4 *p = box;

            if (box->link != 0) {
                if (box->color != 0x28503028) {
                    SfRdFadeBox(p);
                } else {
                    sfRdDeletePoly(sfRdWindow, box);
                }
            }
            continue;
        }
        obj = sfRdInfos[id].runtime;
        type = id == 666 ? 666 : sfRdModels[sfRdInfos[id].def].type;
        if ((type == 53 && !SfByte_80116976) || type == 76 || type == 92 ||
            (type == 101 && *(uint8_t *)&sfRdInfos[obj->id].flags == 0 &&
             (sfRdInfos[obj->id].flags & 0x3000) != 0x1000 && (sfRdInfos[obj->id].flags & 0x3000) != 0x2000)) {
            level = -1;
        } else {
            level = obj->target->threat & ~0xC000;
            if ((uint32_t)level > 0x1000) {
                level = (level > 0x1000) << 12;
            }
            if (obj->ctl->mode == 9 && level < 2744) {
                level = 2744;
            }
            if (obj->target->id != sfRdPlayerOffset) {
                level = 0;
            }
        }
        pos.vx = obj->move->x - (uint32_t)sfRdPlayer->move->x;
        pos.vy = obj->move->y - (uint32_t)sfRdPlayer->move->y;
        pos.vz = obj->move->z - (uint32_t)sfRdPlayer->move->z;
        sfRdApply(&m, &pos, &pos);
        InterfacePlaceRadarBlip(i, &pos);
        if (type == 53 || type == 101) {
            InterfaceUpdateRadarBlipColor(i, -1);
            sfRdLevels[i] = level;
        } else {
            InterfaceUpdateRadarBlipColor(i, level);
        }
        SfWord_8011668C = EGSMathFIXMul(SfWord_8011668C, 0x1000 - level);
        if (box->link == 0) {
            sfRdAddPoly(sfRdWindow, box);
            box->color = 0x28FFFFFF;
            box->xy[0] = SfRdXYAdd(box->xy[0], 0xFFFEFFFE);
            box->xy[1] = SfRdXYAdd(box->xy[1], 0xFFFE0002);
            box->xy[2] = SfRdXYAdd(box->xy[2], 0x0002FFFE);
            box->xy[3] = SfRdXYAdd(box->xy[3], 0x00020002);
        }
    }
    if (SfByte_80116B7C && sfRdPlayer->target->id >= 0) {
        if (sfRdPlayerPoly.link == 0) {
            sfRdAddPoly(sfRdWindow, &sfRdPlayerPoly);
        }
    } else if (sfRdPlayerPoly.link != 0) {
        sfRdDeletePoly(sfRdWindow, &sfRdPlayerPoly);
    }
    if (sfRdViral != 0) {
        if (sfRdBomb.vx != 0 || sfRdBomb.vy != 0 || sfRdBomb.vz != 0) {
            pos.vx = sfRdBomb.vx - (uint32_t)sfRdPlayer->move->x;
            pos.vy = sfRdBomb.vy - (uint32_t)sfRdPlayer->move->y;
            pos.vz = sfRdBomb.vz - (uint32_t)sfRdPlayer->move->z;
            sfRdApply(&m, &pos, &pos);
            InterfacePlaceRadarBomb(&pos);
        } else {
            InterfacePlaceRadarBomb(0);
        }
    }
    InterfaceCycleRadarArrows();
}
#endif


/* SF1 unit: demo_map_matches part 131 of 270 */
/* 0x8003F2F0: InterfaceGetTargetCursorAnchor (authored name; the prototype counterpart func_8003F8A0 (interface.c) is unnamed in the prototype SIPHON.MAP). Computes the target-cursor anchor for the object held in the player's record (runtime pointer at record offset 52): in states 1 and 2 it blends animation frames 0 and 13 3:1 with y negated, otherwise it copies the object's move position. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void InterfaceGetTargetCursorAnchor(void *output)
{
    typedef struct SfFrame { uint8_t unknown_00[20]; int32_t vx, vy, vz; } SfFrame;
    typedef struct SfAnim { uint8_t unknown_00[24]; SfFrame **frames; } SfAnim;
    typedef struct SfObj { uint8_t unknown_00[8]; SfAnim *anim; SfGteVector *move; uint8_t unknown_10[18]; uint8_t state; } SfObj;
    SfObj *obj = *(SfObj **)&gameObjectsInfo[**(int16_t **)(gObjPlayer + 20)].opaque24[16];
    SfGteVector a;
    SfGteVector b;

    if (obj->state == 1 || obj->state == 2) {
        a.vx = obj->anim->frames[0]->vx;
        a.vy = obj->anim->frames[0]->vy;
        a.vz = obj->anim->frames[0]->vz;
        a.vy = -a.vy;
        b.vx = obj->anim->frames[13]->vx;
        b.vy = obj->anim->frames[13]->vy;
        b.vz = obj->anim->frames[13]->vz;
        b.vy = -b.vy;
        ((SfGteVector *)output)->vx = (a.vx * 3 + b.vx) >> 2;
        ((SfGteVector *)output)->vy = (a.vy * 3 + b.vy) >> 2;
        ((SfGteVector *)output)->vz = (a.vz * 3 + b.vz) >> 2;
    } else {
        *(SfGteVector *)output = *obj->move;
    }
}
#endif

/* 0x8003D99C: InterfaceAnimateRadarLine (authored name; the prototype counterpart func_8003DF74 (interface.c) is unnamed in the prototype SIPHON.MAP). Grows or shrinks one radar line polygon pair (SfRadarLinePolysC) toward its target width from the point table at 0x80011B7C, resetting both lines to 0x04000400 when done. Returns 1 once the line has finished. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t InterfaceAnimateRadarLine(int32_t index, uint8_t grow)
{
    typedef struct SfIfacePoint { int16_t x; int16_t y; } SfIfacePoint;
    typedef struct SfIfaceLinePoly { uint32_t pad_0[4]; uint32_t xy0; uint32_t xy1; } SfIfaceLinePoly;
    extern const SfIfacePoint SfData_80011B7C[];
    extern SfIfaceLinePoly SfRadarLinePolysC[];
    const SfIfacePoint *point = &SfData_80011B7C[index];
    int32_t width;
    int32_t next;
    int32_t done;
    int32_t x;

    index *= 2;
    if (grow || SfRadarLinePolysC[index].xy0 != SfRadarLinePolysC[index].xy1) {
        width = (int16_t)SfRadarLinePolysC[index].xy1 - (int16_t)SfRadarLinePolysC[index].xy0;
        if (grow) {
            if (SfRadarLinePolysC[index].xy0 == SfRadarLinePolysC[index].xy1) {
                x = (point->x - 3) & 0xFFFF;
                SfRadarLinePolysC[index + 1].xy0 = x | (point->y << 16);
                SfRadarLinePolysC[index + 1].xy1 = x | ((point->y + 4) << 16);
                SfRadarLinePolysC[index].xy0 = x | ((point->y + 5) << 16);
            }
            next = width + 8;
            if (next > 52) {
                width = 53;
                done = 1;
            } else {
                width = next;
                done = 0;
            }
        } else {
            width -= 8;
            if (width < 0) {
                width = 0;
            }
            done = 0;
        }
        {
            int32_t px = point->x;
            SfRadarLinePolysC[index].xy1 = (uint16_t)(px + (width - 3)) | ((point->y + 5) << 16);
        }
        return done;
    }
    {
        SfIfaceLinePoly *p = SfRadarLinePolysC;
        int32_t line = index + 1;
        p[line].xy1 = 0x04000400;
        p[line].xy0 = 0x04000400;
        p[index].xy1 = 0x04000400;
        SfRadarLinePolysC[index].xy0 = 0x04000400;
        return 1;
    }
}
#endif


/* SF1 unit: demo_map_matches part 146 of 270 */
/* 0x8003E984: InterfaceLayoutLargeTargetCursor (placeholder name kept because src/xport host drafts reference it; the prototype counterpart func_8003EF48 (interface.c) is unnamed in the prototype SIPHON.MAP). Target cursor line layout: ages the trailing cursor lines (or clears the middle trail when not fresh), then sizes the reticle from the camera height over the target depth and the cursor scale and lays out the twelve crosshair and bracket lines around the screen point, setting their depth from the target depth clamped to at least 1. Hides the lines when the target is behind the view. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void InterfaceLayoutLargeTargetCursor(int32_t *scr, int32_t fresh)
{
    typedef struct SfTcLine { int32_t link; int32_t depth; uint32_t tag; int32_t color; int32_t xy0; int32_t xy1; } SfTcLine;
    typedef struct SfTcView { int32_t pad0; uint16_t h; } SfTcView;
    extern SfTcLine sfTcLines[36] __asm__("SfTargetCursorPolys");
    extern int32_t sfTcScale __asm__("SfTargetCursorActive");
    extern SfTcView **sfTcCamera __asm__("gCamera");
#define SF_TC_XY(x, y) ((uint16_t)(x) | ((uint16_t)(y) << 16))
    SfTcLine *lines = sfTcLines;
    int32_t i;
    int32_t size;
    int32_t len;
    int32_t half;
    int32_t prod;
    int32_t w;
    int32_t t;
    int32_t depth;

    for (i = 35; i >= 20; i--) {
        lines[i].xy0 = lines[i - 8].xy0;
        lines[i].xy1 = lines[i - 8].xy1;
        lines[i].depth = lines[i - 8].depth + 4;
    }
    if (fresh) {
        for (i = 20; i >= 12; i--) {
            lines[i].xy0 = lines[i - 8].xy0;
            lines[i].xy1 = lines[i - 8].xy1;
            lines[i].depth = lines[i - 8].depth + 4;
        }
    } else {
        for (i = 20; i >= 12; i--) {
            lines[i].xy1 = 0x04000400;
            lines[i].xy0 = 0x04000400;
        }
    }
    if (scr[2] > 0) {
        w = (*sfTcCamera)->h * 60 / scr[2];
        size = 4;
        if (w >= 4) {
            size = w;
        }
        w = size * sfTcScale / 4;
        half = w / 2;
        prod = w * sfTcScale;
        len = w;
        w = prod / 4;
        t = w / 3;
        lines[0].xy0 = SF_TC_XY(scr[0] - w * 2, scr[1]);
        lines[0].xy1 = SF_TC_XY(scr[0] - w, scr[1]);
        lines[1].xy0 = SF_TC_XY(scr[0] + w, scr[1]);
        lines[1].xy1 = SF_TC_XY(scr[0] + w * 2, scr[1]);
        lines[2].xy0 = SF_TC_XY(scr[0], scr[1] - len);
        lines[2].xy1 = SF_TC_XY(scr[0], scr[1] - half);
        lines[3].xy0 = SF_TC_XY(scr[0], scr[1] + half);
        lines[3].xy1 = SF_TC_XY(scr[0], scr[1] + len);
        lines[4].xy0 = SF_TC_XY(scr[0] - t, scr[1] - half);
        lines[4].xy1 = SF_TC_XY(scr[0] + t, scr[1] - half);
        lines[5].xy0 = SF_TC_XY(scr[0] - t, scr[1] + half);
        lines[5].xy1 = SF_TC_XY(scr[0] + t, scr[1] + half);
        lines[6].xy0 = SF_TC_XY(scr[0] - w, scr[1] - half);
        lines[6].xy1 = SF_TC_XY(scr[0] - w, scr[1] + half);
        lines[7].xy0 = SF_TC_XY(scr[0] + w, scr[1] - half);
        lines[7].xy1 = SF_TC_XY(scr[0] + w, scr[1] + half);
        lines[8].xy0 = SF_TC_XY(scr[0] - w, scr[1] - half);
        lines[8].xy1 = SF_TC_XY(scr[0] - (w - t), scr[1] - half);
        lines[9].xy0 = SF_TC_XY(scr[0] - w, scr[1] + half);
        lines[9].xy1 = SF_TC_XY(scr[0] - (w - t), scr[1] + half);
        lines[10].xy0 = SF_TC_XY(scr[0] + w, scr[1] - half);
        lines[10].xy1 = SF_TC_XY(scr[0] + (w - t), scr[1] - half);
        lines[11].xy0 = SF_TC_XY(scr[0] + w, scr[1] + half);
        lines[11].xy1 = SF_TC_XY(scr[0] + (w - t), scr[1] + half);
        depth = (scr[2] >> 3) - 10;
        if (depth <= 0) {
            depth = 1;
        }
        for (i = 11; i >= 0; i--) {
            lines[i].depth = depth;
        }
        return;
    }
    for (i = 0; i < 12; i++) {
        lines[i].xy1 = 0x04000400;
        lines[i].xy0 = 0x04000400;
    }
#undef SF_TC_XY
}
#endif

/* 0x8003DB64: HUD meters. Adapted from game_batch11.c and the permitted
 * MrSapps/UnfilteredSyphon 76bbd94 InterfaceMetersUpdate and iBlendColor.
 * FORCED: three empty pointer constraints on the armor edges, shared target
 * and edge pointer, duplicated clamp-arm setup and carry locals. sfBlendHud
 * also uses two shaping slots and an empty output-pointer constraint.
 * Each 36-byte polygon starts four words before its first coordinate. */
#ifdef SF_PS1_MATCHING
void InterfaceMetersUpdate(void)
{
    SfRdColor from, to;
    typedef struct { uint8_t reserved[6]; int16_t armor, health; } Vital;
    typedef struct { int16_t id; uint8_t reserved[86]; int16_t chance; } Target;
    typedef struct { uint8_t reserved[20]; Target *target; Vital *vital; } Player;
    extern int32_t SfInterfaceMode, SfWord_8011668C;
    extern uint32_t gSystemTick;
    extern uint8_t *gObjPlayer;
    extern uint8_t SfByte_80116B7C;
    extern uint16_t SfRadarTextIds[3];
    extern uint8_t SfCountdownColorB[3];
    extern SfRdPointW SfInterfaceSlideRows[32];
    extern const uint8_t SfInterfaceModeShown[];
    extern const uint32_t SfInterfaceBoxColors[4];
    extern long gHealthMsg[3], gArmorMsg[3], gTargetMsg, D_80116280;
    extern uint8_t SfRadarTextSprites[SF_RADAR_TEXT_SPRITES * 44];
    extern int32_t rcos(int32_t);
    extern uint16_t TextAddPersistentString(char *, void *, int16_t, int16_t);
    extern int32_t TextReplaceString(uint16_t, char *);
    extern void TextRemoveString(uint16_t);
    extern void TextSetStringIntensity(uint16_t, uint8_t, uint8_t, uint8_t);
    extern int32_t InterfaceAnimateRadarLine(int32_t, uint8_t);
    char *text = 0;
    int32_t health, armor, armorShown, healthShown, level;
    uint16_t str;
    int32_t step, targetShown, shown;
    SfRdPointW *edge, *adjacent;
    SfRdPointW *base;

#define SET_TINT(id) TextSetStringIntensity((id), SfCountdownColorB[0], \
    SfCountdownColorB[1], SfCountdownColorB[2])
#define PULSE_WEIGHT ((rcos(gSystemTick << 8) + 4096) >> 5)
#define DANGER_COST ((int32_t)(50u * (uint32_t)SfWord_8011668C))

    if (!SfInterfaceModeShown[SfInterfaceMode] && gObjPlayer) {
        Vital *vital = ((Player *)gObjPlayer)->vital;
        int32_t armorPoints = vital->armor;
        int32_t healthPoints = vital->health;
        armor = armorPoints / 12;
        health = healthPoints / 3;
        if (armor == 0) {
            uint32_t tint;
            from.w = 255;
            to.w = 0;
            tint = sfBlendHud(&from, &to, PULSE_WEIGHT);
            text = (char *)(uintptr_t)gHealthMsg[0];
            SfInterfaceSlideRows[8].w = tint | 0x28000000u;
        } else {
            SfInterfaceSlideRows[8].w = SfInterfaceBoxColors[1] | 0x28000000u;
            text = (char *)(uintptr_t)gArmorMsg[0];
            ((uint8_t *)&SfInterfaceSlideRows[8].w)[3] |= 2;
        }
    } else {
        health = 0;
        armor = 0;
    }
    armorShown = SfInterfaceSlideRows[1].p.vx - SfInterfaceSlideRows[0].p.vx;
    healthShown = SfInterfaceSlideRows[10].p.vx - SfInterfaceSlideRows[0].p.vx;
    if (text) {
        str = SfRadarTextIds[0];
        if (str != 0xffff) {
            if (armorShown > 0 && !armor) {
                SfRadarTextIds[0] = TextReplaceString(str, text);
            } else if (armorShown == 0 && armor > 0) {
                SfRadarTextIds[0] = TextReplaceString(SfRadarTextIds[0], text);
            }
        } else {
            SfRadarTextIds[0] = TextAddPersistentString(text, SfRadarTextSprites, -172, -102 - SF_HUD_VERTICAL_OFFSET);
            if (SfRadarTextIds[0] != str)
                SET_TINT(SfRadarTextIds[0]);
        }
    } else if (SfRadarTextIds[0] != 0xffff) {
        TextRemoveString(SfRadarTextIds[0]);
        SfRadarTextIds[0] = 0xffff;
    }
    InterfaceAnimateRadarLine(0, SfInterfaceModeShown[SfInterfaceMode] == 0);
    if (armor != armorShown) {
        int32_t carry;
        step = armor < armorShown - 5 ? armorShown - 5 : armor;
        step = step < armorShown + 5 ? step : armorShown + 5;
        {
            int16_t top, bottom;
            base = SfInterfaceSlideRows;
            __asm__("" : "=r"(base) : "0"(base));
            edge = &base[1];
            adjacent = &base[9];
            __asm__("" : "=r"(adjacent) : "0"(adjacent));
            __asm__("" : "=r"(edge) : "0"(edge));
            carry = step;
            top = base[0].p.vx + carry;
            bottom = base[2].p.vx + carry;
            base[9].p.vx = top;
            base[1].p.vx = top;
            adjacent[2].p.vx = bottom;
            edge[2].p.vx = bottom;
        }
        if (health >= carry)
            carry = health;
        health = carry;
    } else {
        int32_t carry = armor;
        if (health >= carry)
            carry = health;
        health = carry;
    }
    if (health != healthShown) {
        int16_t top, bottom;
        health = health < healthShown - 5 ? healthShown - 5 : health;
        if (healthShown + 5 < health) {
            health = healthShown + 5;
            base = SfInterfaceSlideRows;
            edge = &base[10];
        } else {
            base = SfInterfaceSlideRows;
            edge = &base[10];
        }
        top = base[0].p.vx + health;
        bottom = base[2].p.vx + health;
        base[10].p.vx = top;
        edge[2].p.vx = bottom;
    }

    level = -1;
    if (!SfInterfaceModeShown[SfInterfaceMode] && gObjPlayer) {
        base = (SfRdPointW *)((Player *)gObjPlayer)->target;
        if (((Target *)base)->id >= 0 && SfByte_80116B7C) {
            level = ((Target *)base)->chance;
            if (level > 100)
                level = 100;
            level /= 2;
        }
    }
    SfInterfaceSlideRows[17].w = SfInterfaceBoxColors[2] | 0x28000000u;
    ((uint8_t *)&SfInterfaceSlideRows[17].w)[3] |= 2;
    targetShown = SfInterfaceSlideRows[19].p.vx - SfInterfaceSlideRows[18].p.vx;
    str = SfRadarTextIds[1];
    if (str == 0xffff) {
        if (level >= 0) {
            uint16_t id = TextAddPersistentString((char *)(uintptr_t)gTargetMsg, &SfRadarTextSprites[SF_RADAR_TARGET_OFFSET * 44], -172, -72 - SF_HUD_VERTICAL_OFFSET);
            SfRadarTextIds[1] = id;
            if (id != 0xffff)
                SET_TINT(id);
        }
    } else if (level < 0) {
        TextRemoveString(str);
        SfRadarTextIds[1] = 0xffff;
    }
    InterfaceAnimateRadarLine(1, level != -1);
    if (level < 0)
        level = 0;
    if (level != targetShown) {
        int16_t top, bottom;
        level = level < targetShown - 5 ? targetShown - 5 : level;
        if (targetShown + 5 < level) {
            level = targetShown + 5;
            base = &SfInterfaceSlideRows[18];
            edge = &base[1];
        } else {
            base = &SfInterfaceSlideRows[18];
            edge = &base[1];
        }
        top = base[0].p.vx + level;
        bottom = base[2].p.vx + level;
        base[1].p.vx = top;
        edge[2].p.vx = bottom;
    }

    level = 0;
    if (!SfInterfaceModeShown[SfInterfaceMode]) {
        if (DANGER_COST >= 0)
            level = 50 - (DANGER_COST >> 12);
        else
            level = 50 + ((int32_t)(0u - (uint32_t)DANGER_COST) >> 12);
        if (level >= 3) {
            if (level > 50)
                level = 50;
        } else {
            level = 0;
        }
    }
    if (level >= 49) {
        uint32_t tint;
        from.w = 0;
        to.w = 255;
        tint = sfBlendHud(&from, &to, PULSE_WEIGHT);
        SfInterfaceSlideRows[26].w = tint | 0x28000000u;
    } else {
        SfInterfaceSlideRows[26].w = SfInterfaceBoxColors[3] | 0x28000000u;
        ((uint8_t *)&SfInterfaceSlideRows[26].w)[3] |= 2;
    }
    str = SfRadarTextIds[2];
    shown = SfInterfaceSlideRows[28].p.vx - SfInterfaceSlideRows[27].p.vx;
    if (str == 0xffff) {
        if (level > 0) {
            uint16_t id = TextAddPersistentString((char *)(uintptr_t)D_80116280, &SfRadarTextSprites[SF_RADAR_DANGER_OFFSET * 44], -172, -87 - SF_HUD_VERTICAL_OFFSET);
            SfRadarTextIds[2] = id;
            if (id != 0xffff)
                SET_TINT(id);
        }
    } else if (!level) {
        TextRemoveString(str);
        SfRadarTextIds[2] = 0xffff;
    }
    InterfaceAnimateRadarLine(2, level);
    if (level != shown) {
        int16_t top, bottom;
        level = level < shown - 5 ? shown - 5 : level;
        if (shown + 5 < level) {
            level = shown + 5;
            base = &SfInterfaceSlideRows[27];
            edge = &base[1];
        } else {
            base = &SfInterfaceSlideRows[27];
            edge = &base[1];
        }
        top = base[0].p.vx + level;
        bottom = base[2].p.vx + level;
        base[1].p.vx = top;
        edge[2].p.vx = bottom;
    }
    SfWord_8011668C = 4096;
#undef DANGER_COST
#undef PULSE_WEIGHT
#undef SET_TINT
}
#endif


/* SF1 unit: demo_map_matches part 190 of 270 */
/* 0x8003E6E0: InterfaceCreateTargetCursor (authored name; counterpart unnamed in both MAPs). Builds the target-cursor line polygons once (returns 0 if already built): adds the 36 (large) or 30 (small) line primitives to the camera display list, colours the four line groups green (0x40FF40, 0x1EC01E, 0x19A019, 0x148014) through InterfaceInitLinePolys and records the cursor size (1 or 2) in the halfword at 0x801169EE. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t InterfaceCreateTargetCursor(uint8_t big)
{
    typedef struct SfTcAddLine { uint32_t tag; uint32_t rest[5]; } SfTcAddLine;
    extern SfTcAddLine sfTcAddLines[36] __asm__("SfTargetCursorPolys");
    extern void **sfTcAddCamera __asm__("gCamera");
    extern int16_t SfHalf_801169EE;
    extern uint8_t *InterfaceInitLinePolys(uint8_t *lines, int32_t count, uint32_t color, int32_t semi);
    void *cam = *sfTcAddCamera;
    SfTcAddLine *line;
    int32_t i;

    if (sfTcAddLines[0].tag != 0) {
        return 0;
    }
    if (big) {
        for (i = 0, line = sfTcAddLines; i < 36; i++, line++) {
            if (line->tag == 0) {
                EGSDisplayAddPoly(cam, (uint32_t *)line);
            }
        }
        InterfaceInitLinePolys((uint8_t *)&sfTcAddLines[0], 12, 0x40FF40, 0);
        InterfaceInitLinePolys((uint8_t *)&sfTcAddLines[12], 8, 0x1EC01E, 0);
        InterfaceInitLinePolys((uint8_t *)&sfTcAddLines[20], 8, 0x19A019, 0);
        InterfaceInitLinePolys((uint8_t *)&sfTcAddLines[28], 8, 0x148014, 0);
        SfHalf_801169EE = 1;
    } else {
        for (i = 0, line = sfTcAddLines; i < 30; i++, line++) {
            if (line->tag == 0) {
                EGSDisplayAddPoly(cam, (uint32_t *)line);
            }
        }
        InterfaceInitLinePolys((uint8_t *)&sfTcAddLines[0], 12, 0x40FF40, 0);
        InterfaceInitLinePolys((uint8_t *)&sfTcAddLines[12], 6, 0x1EC01E, 0);
        InterfaceInitLinePolys((uint8_t *)&sfTcAddLines[18], 6, 0x19A019, 0);
        InterfaceInitLinePolys((uint8_t *)&sfTcAddLines[24], 6, 0x148014, 0);
        SfHalf_801169EE = 2;
    }
    return 1;
}
#endif


/* SF1 unit: main_a_retail part 208 of 278 */
/* iDeleteTargetCursor: retail 0x8003E87C, 140 bytes; prototype 0x8003EE40 (SIPHON.MAP). */
void iDeleteTargetCursor(void)
{
    extern int16_t mTargetCursorPosition[4];
    extern uint32_t SfTargetCursorPolys[];
    extern int32_t SfTargetCursorActive;
    SfDisplayView *view = *(SfDisplayView **)gCamera;
    int32_t i;
    uint32_t *poly;
    if (mTargetCursorPosition[3] != 0) {
        for (i = 0, poly = SfTargetCursorPolys; i < 36; i++, poly += 6) {
            if (*poly != 0)
                EGSDisplayDeletePoly(view, poly);
        }
        mTargetCursorPosition[3] = 0;
    }
    SfTargetCursorActive = 0;
}

/* iAnimateDirectionSprites: retail 0x80040F04, 216 bytes; prototype 0x800412A0 (SIPHON.MAP). */
void iAnimateDirectionSprites(int32_t frame)
{
    int32_t step = 180 - frame * 15;
    int32_t i;
    SfUiDirectionSprite *sprite;
    for (i = 0; i < 5; i++) {
        sprite = &sf_ui_direction_first[i];
        EGSTextureSetSpriteTransparency((SfSprite *)sprite, 1);
        if (sprite->field.y > -256)
            sprite->field.y = (int16_t)(sprite->field.y + step);
    }
    for (i = 0; i < 8; i++) {
        sprite = &sf_ui_direction_second[i];
        EGSTextureSetSpriteTransparency((SfSprite *)sprite, 1);
        if (sprite->field.x > -256)
            sprite->field.x = (int16_t)(sprite->field.x - step);
    }
}


/* SF1 unit: claude_main_r2 part 3 of 8 */
/* 0x8003E908: InterfaceAdjustTargetCursorCount (retail inventory name). Adjusts the target-cursor counter by delta (deleting the cursor when it drops to zero, capping growth at 4) and returns it. Match-main round 2, reconstructed from the US retail executable. */
int32_t InterfaceAdjustTargetCursorCount(int32_t delta)
{
    extern int32_t SfTargetCursorActive;
    extern void iDeleteTargetCursor(void);

    if (delta < 0) {
        if (SfTargetCursorActive == 0)
            return 0;
        SfTargetCursorActive += delta;
        if (SfTargetCursorActive <= 0)
            iDeleteTargetCursor();
    } else if (SfTargetCursorActive < 4) {
        SfTargetCursorActive += delta;
        if (SfTargetCursorActive > 4)
            SfTargetCursorActive = 4;
    }
    return SfTargetCursorActive;
}


/* SF1 unit: demo_map_matches part 264 of 270 */
/* 0x800426A0: mode 3 (night vision). Based on game_batch7.c and the
 * permitted MrSapps/UnfilteredSyphon 76bbd94 InterfaceModeNightvisionAnimate.
 * The frame shares its drawing lists with the scope; wait for them to clear
 * before starting a new transition. */
#ifdef SF_PS1_MATCHING
uint8_t InterfaceModeNightvisionAnimate(uint8_t active)
{
    typedef struct {
        uint32_t attribute;
        int16_t x, y;
        uint16_t w, h, tpage;
        uint8_t u, v;
        int16_t cx, cy;
        uint8_t r, g, b;
        int16_t mx, my;
        int16_t scalex, scaley;
        int32_t rotate, unk24, link;
    } IfaceSprite;
    typedef union {
        struct { uint32_t addr, color; } words;
        struct { uint32_t addr; uint8_t r, g, b, code; } bytes;
    } Packet;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy0, xy1;
    } IfaceLine;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy[4];
        uint32_t pad;
    } IfacePoly4;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy0, xy1, xy2;
    } IfacePolyF3;
    extern void InterfaceRadarSetColors(int32_t, int32_t, int32_t);
    extern void iDestroyDirectionSprites(void);
    extern void iAnimateDirectionSprites(int32_t);
    extern long gMultiTextures[];
    extern int32_t SfCountdownState, SfInterfaceMode;
    extern long D_80115F44;
    extern SfDisplayView *gInterfaceWindow;
    extern IfaceLine SfTargetCursorPolys[], SfRadarLinePolysC[];
    extern IfacePoly4 SfSniperBarPolys[];
    extern IfacePolyF3 SfSniperArrowPolys[];
    extern uint8_t InterfaceStepAnimLevel(uint8_t, long *);
    extern void InterfaceInitLinePolys(IfaceLine *, int32_t, int32_t, int32_t);
#define SF_IR_SEMI(t) ((t)->bytes.code |= 2)
#define XY16(x, y) ((uint16_t)(x) | ((uint32_t)(uint16_t)(y) << 16))
#define XY32(x, y) (((x) & 65535) | ((uint32_t)(y) << 16))
    IfaceSprite *spr = (IfaceSprite *)sf_ui_sprite_get(0x2E);
    long *level;
    int32_t lvl, i, y, h;
    IfaceLine *line;
    IfacePoly4 *p;

    if (gMultiTextures[76] < 0) {
        if (D_80115F44 != 0)
            return SfInterfaceMode == 3;
        {
            IfacePolyF3 *f3;
            for (i = 0, f3 = SfSniperArrowPolys; i < 2; i++, f3++) {
                if (f3->link != 0)
                    return SfInterfaceMode == 3;
            }
        }
        {
            IfaceLine *l;
            for (i = 0, l = SfTargetCursorPolys; i < 18; i++, l++) {
                if (l->link != 0)
                    return SfInterfaceMode == 3;
            }
        }
        {
            IfacePoly4 *q;
            for (i = 0, q = SfSniperBarPolys; i < 16; i++, q++) {
                if (q->link != 0)
                    return SfInterfaceMode == 3;
            }
        }
    }
    level = &gMultiTextures[76];
    if (!InterfaceStepAnimLevel(active, level))
        return 0;
    lvl = *level;
    if (lvl < 0 && !active) {
        iDestroyDirectionSprites();
        for (i = 0; i < 2; i++)
            EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfSniperArrowPolys[i]);
        for (i = 0; i < 18; i++)
            EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfTargetCursorPolys[i]);
        for (i = 0; i < 16; i++)
            EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfSniperBarPolys[i]);
        for (i = 0; i < 5; i++)
            sf_texture_delete_sprite((uint32_t)gInterfaceWindow, (SfMultiRecord44 *)&spr[i]);
        EGSDisplayInfraredOff((SfInfraredPacket *)gCamera->display);
        InterfaceRadarSetColors(0x503028, 0xE77E6B, 0xD0D0D0);
        SfCountdownState = 5;
        for (i = 0x19; i < 0x1C; i++) {
            IfaceSprite *s = (IfaceSprite *)sf_ui_sprite_get(i);
            s->b = 0x80;
            s->g = 0x80;
            s->r = 0x80;
        }
        for (i = 0; i < 4; i++) {
            SfRadarLinePolysC[i].tag.words.color = 0x40E77E6B;
            SF_IR_SEMI(&SfRadarLinePolysC[i].tag);
        }
        return 0;
    }
    if (active && lvl == 0) {
        iSetupDirectionSprites(SfInterfaceMode);
        spr[1].mx = -1;
        spr[0].mx = spr[0].w;
        spr[2].mx = spr[2].w + ((spr[3].w >> 1) - 1);
        spr[3].mx = (spr[3].w >> 1) - 1;
        spr[4].mx = 1 - (spr[3].w >> 1);
        for (i = 0; i < 5; i++) {
            spr[i].b = 0x20;
            spr[i].g = 0x20;
            spr[i].r = 0x20;
            spr[i].y = 0;
            spr[i].x = 0;
            spr[i].link = (int32_t)sf_multi_list_add(&gInterfaceWindow->sprites_90, (SfMultiRecord44 *)&spr[i]);
        }
        for (i = 0; i < 16; i++) {
            SfSniperBarPolys[i].tag.words.color = 0x28106010;
            SF_IR_SEMI(&SfSniperBarPolys[i].tag);
            EGSDisplayAddPoly(gInterfaceWindow, (uint32_t *)&SfSniperBarPolys[i]);
        }
        InterfaceInitLinePolys(SfTargetCursorPolys, 18, 0x106010, 1);
        for (i = 0; i < 2; i++) {
            SF_IR_SEMI(&SfSniperArrowPolys[i].tag);
            EGSDisplayAddPoly(gInterfaceWindow, (uint32_t *)&SfSniperArrowPolys[i]);
        }
        EGSDisplayInfraredOn((SfInfraredPacket *)gCamera->display, 0);
        InterfaceRadarSetColors(0x285030, 0x40FF40, 0x20D020);
        SfCountdownState = 5;
        for (i = 0x19; i < 0x1C; i++) {
            IfaceSprite *s = (IfaceSprite *)sf_ui_sprite_get(i);
            s->b = 0x20;
            s->r = 0x20;
            s->g = 0xA0;
        }
    }

    spr[2].scaley = spr[3].scaley = spr[4].scaley = spr[0].scalex = spr[1].scalex =
        ((int32_t)((uint32_t)lvl << 12)) / 12;

    /* The two halves of the frame occupy four quads each. */
    for (i = 0; i < 2; i++) {
        int32_t x0, x1, x2, dx, tx, y2, ty, ty2;
        y = i ? lvl * 50 / 12 : -(lvl * 50) / 12;
        y2 = i ? y + 2 : y - 2;
        x0 = i ? 140 : -140;
        x1 = i ? 137 : -137;
        x2 = i ? 155 : -155;
        dx = i ? -1 : 1;
        tx = i ? 2 : -2;
        ty = i ? lvl * 31 / 12 : -(lvl * 31) / 12;
        ty2 = i ? lvl * 50 / 12 : -(lvl * 50) / 12;
        p = &SfSniperBarPolys[i * 4];
        p[0].xy[0] = XY32(i ? -1 : 1, y);
        p[0].xy[1] = p[1].xy[3] = XY32(x0, y);
        p[0].xy[2] = XY32(i ? -1 : 1, y2);
        p[0].xy[3] = XY32(x0, y2);
        p[1].xy[0] = XY32(x1, -y);
        p[1].xy[1] = XY32(x0, -y);
        p[1].xy[2] = XY32(x1, y);
        p[2].xy[0] = XY32(x1, -y2);
        p[2].xy[1] = XY32(x2, -y2);
        p[2].xy[2] = XY32(x1, -y);
        p[2].xy[3] = XY32(x2, -y);
        p[3].xy[0] = XY32(tx, ty);
        p[3].xy[1] = XY32(dx, ty);
        p[3].xy[2] = XY32(tx, ty2);
        p[3].xy[3] = XY32(dx, ty2);
    }

    for (i = 0; i < 9; i++) {
        int32_t step = lvl * 10;
        line = &SfTargetCursorPolys[i];
        line->xy0 = XY16(139 - lvl * ((i & 1) ? 5 : 8) / 12, (i - 4) * step / 12);
        line->xy1 = XY16(lvl / 3 + 139, (i - 4) * step / 12);
    }
    for (i = 0; i < 9; i++) {
        IfaceLine *l = &SfTargetCursorPolys[9 + i];
        l->xy0 = XY16((i + 1) * -140 / 10, lvl * -55 / 12);
        l->xy1 = XY16((i + 1) * -140 / 10, (i & 1) ? -(lvl * 48) / 12 : -(lvl * 46) / 12);
    }
    {
        int32_t zy = 52;
        for (i = 0; i < 8; i++) {
            p = &SfSniperBarPolys[8 + i];
            h = i * 2 + 4;
            zy -= h + 2;
            p->xy[0] = XY32(-149, zy);
            p->xy[1] = XY32(-144, zy);
            h = h * lvl / 12;
            p->xy[2] = XY32(-149, zy + h);
            p->xy[3] = XY32(-144, zy + h);
        }
    }
    SfSniperArrowPolys[0].xy0 = XY32(140 - lvl / 4, 0);
    SfSniperArrowPolys[0].xy1 = XY32(140 - lvl, 3);
    SfSniperArrowPolys[0].xy2 = XY32(140 - lvl, -3);
    SfSniperArrowPolys[1].xy0 = XY32(-70, -(lvl * 50) / 12);
    SfSniperArrowPolys[1].xy1 = XY32(-66, lvl * -43 / 12);
    SfSniperArrowPolys[1].xy2 = XY32(-74, lvl * -43 / 12);
    iAnimateDirectionSprites(lvl);
    return 1;
#undef XY32
#undef XY16
#undef SF_IR_SEMI
}
#endif

/* Small target cursor. Adapted from the permitted MrSapps/UnfilteredSyphon
 * 76bbd94 InterfaceTargetCursorDrawSmall and the project's cursor draft.
 * Retail takes a model-size bias and clamps all twelve foreground depths. */
#ifdef SF_PS1_MATCHING
void InterfaceLayoutSmallTargetCursor(SfTcVec *scr, int32_t fresh, int32_t bias)
{
    typedef struct { int32_t link, depth; uint32_t tag, color, xy0, xy1; } CursorLine;
    typedef struct { int32_t pad0; uint16_t projection; } CursorView;
    extern CursorLine SfTargetCursorPolys[36];
    extern int32_t SfTargetCursorActive;
#define SF_TC_XY(x, y) ((uint16_t)(x) | ((uint32_t)(uint16_t)(y) << 16))
    CursorLine *lines = SfTargetCursorPolys;
    int32_t i, size, len, span, extent, half, tick, depth;

    for (i = 29; i >= 18; i--) {
        lines[i].xy0 = lines[i - 6].xy0;
        lines[i].xy1 = lines[i - 6].xy1;
        lines[i].depth = lines[i - 6].depth + 4;
    }
    if (fresh) {
        for (i = 17; i >= 12; i--) {
            lines[i].xy0 = lines[i - 8].xy0;
            lines[i].xy1 = lines[i - 8].xy1;
            lines[i].depth = lines[i - 8].depth + 4;
        }
    } else {
        for (i = 17; i >= 12; i--) {
            lines[i].xy1 = 0x04000400;
            lines[i].xy0 = 0x04000400;
        }
    }
    if (scr->vz > 0) {
        extent = ((CursorView *)(uintptr_t)gCamera->display)->projection * 30 / scr->vz;
        size = 4;
        if (extent >= 4) {
            size = extent;
        }
        len = size * SfTargetCursorActive / 4;
        span = len * 2;
        extent = len * SfTargetCursorActive / 4;
        lines[0].xy0 = SF_TC_XY(scr->vx - span, scr->vy);
        lines[0].xy1 = SF_TC_XY(scr->vx - len, scr->vy);
        lines[1].xy0 = SF_TC_XY(scr->vx + len, scr->vy);
        lines[1].xy1 = SF_TC_XY(scr->vx + span, scr->vy);
        half = extent / 2;
        lines[2].xy0 = SF_TC_XY(scr->vx, scr->vy - extent);
        lines[2].xy1 = SF_TC_XY(scr->vx, scr->vy - half);
        lines[3].xy0 = SF_TC_XY(scr->vx, scr->vy + half);
        lines[3].xy1 = SF_TC_XY(scr->vx, scr->vy + extent);
        lines[4].xy0 = SF_TC_XY(scr->vx - len, scr->vy - half);
        lines[4].xy1 = SF_TC_XY(scr->vx + len, scr->vy - half);
        lines[5].xy0 = SF_TC_XY(scr->vx - len, scr->vy + half);
        lines[5].xy1 = SF_TC_XY(scr->vx + len, scr->vy + half);
        extent = half / 2;
        lines[6].xy0 = SF_TC_XY(scr->vx - len, scr->vy - half);
        lines[6].xy1 = SF_TC_XY(scr->vx - len, scr->vy - extent);
        lines[7].xy0 = SF_TC_XY(scr->vx - len, scr->vy + half);
        lines[7].xy1 = SF_TC_XY(scr->vx - len, scr->vy + extent);
        lines[8].xy0 = SF_TC_XY(scr->vx + len, scr->vy - half);
        lines[8].xy1 = SF_TC_XY(scr->vx + len, scr->vy - extent);
        lines[9].xy0 = SF_TC_XY(scr->vx + len, scr->vy + half);
        lines[9].xy1 = SF_TC_XY(scr->vx + len, scr->vy + extent);
        tick = len / 8;
        extent = half / 6;
        lines[10].xy0 = SF_TC_XY(scr->vx, scr->vy - extent);
        lines[10].xy1 = SF_TC_XY(scr->vx, scr->vy + extent);
        lines[11].xy0 = SF_TC_XY(scr->vx - tick, scr->vy);
        lines[11].xy1 = SF_TC_XY(scr->vx + tick, scr->vy);
        depth = (scr->vz >> 3) + bias - 18;
        if (depth < 0) {
            depth = 0;
        }
        for (i = 11; i >= 0; i--) {
            lines[i].depth = depth;
        }
        return;
    }
    for (i = 0; i < 12; i++) {
        lines[i].xy1 = 0x04000400;
        lines[i].xy0 = 0x04000400;
    }
#undef SF_TC_XY
}
#endif

/* 0x80041830: mode 2 (scope). Adapted from game_batch4.c and the permitted
 * MrSapps/UnfilteredSyphon 76bbd94 InterfaceModeScopeAnimate. The two rulers
 * share the cursor line array with the crosshairs and the text connector. */
#ifdef SF_PS1_MATCHING
uint8_t InterfaceModeScopeAnimate(uint8_t active)
{
    typedef struct {
        uint32_t attribute;
        int16_t x, y;
        uint16_t w, h, tpage;
        uint8_t u, v;
        int16_t cx, cy;
        uint8_t r, g, b;
        int16_t mx, my;
        int16_t scalex, scaley;
        int32_t rotate, unk24, link;
    } IfaceSprite;
    typedef union {
        struct { uint32_t addr, color; } words;
        struct { uint32_t addr; uint8_t r, g, b, code; } bytes;
    } Packet;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy0, xy1;
    } IfaceLine;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy[4];
        uint32_t pad;
    } IfacePoly4;
    typedef struct {
        uint32_t link;
        int32_t depth;
        Packet tag;
        uint32_t xy0, xy1, xy2;
    } IfacePolyF3;
    extern long gMultiTextures[];
    extern int32_t SfInterfaceMode;
    extern long D_80115F44;
    extern SfDisplayView *gInterfaceWindow;
    extern IfaceLine SfTargetCursorPolys[];
    extern IfacePoly4 SfSniperBarPolys[];
    extern IfacePolyF3 SfSniperArrowPolys[];
    extern uint8_t InterfaceStepAnimLevel(uint8_t, long *);
    extern uint8_t *InterfaceInitLinePolys(uint8_t *, int32_t, uint32_t, int32_t);
    extern void iAnimateDirectionSprites(int32_t);
    extern void iDestroyDirectionSprites(void);
    extern uint8_t gSpareTextWindow;
    extern int16_t gSniperView[4];
    extern char *SfData_8010DE90[];
    extern int32_t TextRemoveWindowNow(uint32_t);
    extern uint8_t TextAddWindow(int16_t, int16_t, int16_t, int16_t);
    extern void TextSetWindowMini(uint32_t, uint32_t);
    extern uint16_t TextAddString(uint8_t, char *, int32_t, void *);
    extern int rand(void);
#define XY32(x, y) (((x) & 65535) | ((uint32_t)(y) << 16))
    long *level;
    int32_t lvl, scale;
    int32_t i, cx, cy, w, h;
    IfaceSprite *spr;
    IfaceLine *line;

    if (gMultiTextures[75] < 0 && (D_80115F44 != 0 || SfTargetCursorPolys[0].link != 0)) {
        return SfInterfaceMode == 2;
    }
    level = &gMultiTextures[75];
    if (!InterfaceStepAnimLevel(active, level)) {
        return 0;
    }
    lvl = *level;
    if (!active) {
        if (gSpareTextWindow != 0xFF) {
            TextRemoveWindowNow(gSpareTextWindow);
            gSpareTextWindow = 0xFF;
        }
        if (lvl < 0) {
            iDestroyDirectionSprites();
            for (i = 0; i < 2; i++) {
                EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfSniperArrowPolys[i]);
            }
            sf_texture_delete_sprite((uint32_t)gInterfaceWindow, (SfMultiRecord44 *)sf_ui_sprite_get(0x2D));
            for (i = 0; i < 26; i++) {
                EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfTargetCursorPolys[i]);
            }
            for (i = 0; i < 14; i++) {
                EGSDisplayDeletePoly(gInterfaceWindow, (uint32_t *)&SfSniperBarPolys[i]);
            }
            return 0;
        }
    } else {
        if (gSpareTextWindow == 0xFF) {
            gSpareTextWindow = TextAddWindow(
                (int16_t)(sf_ui_direction_view.x + sf_ui_direction_view.width + 11), -2, 100, 100);
            TextSetWindowMini(gSpareTextWindow, 1);
            TextSetWindowColor(gSpareTextWindow, 0x10, 0x60, 0x10);
            /* PAL shows no scope help lines. */
#if !(defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S))
            TextAddString(gSpareTextWindow, SfData_8010DE90[4], 30, 0);
            TextAddString(gSpareTextWindow, SfData_8010DE90[5], 20, 0);
            TextAddString(gSpareTextWindow, SfData_8010DE90[6], 20, 0);
            TextAddString(gSpareTextWindow, SfData_8010DE90[7], 25, 0);
#endif
        }
        if (lvl == 0) {
            IfaceSprite *setup = (IfaceSprite *)sf_ui_sprite_get(0x2D);
            setup->y = 0;
            setup->x = 0;
            setup->link = (int32_t)sf_multi_list_add(&gInterfaceWindow->sprites_90, (SfMultiRecord44 *)setup);
            InterfaceInitLinePolys((uint8_t *)SfTargetCursorPolys, 26, 0x40FF40, 1);
            for (i = 0; i < 14; i++) {
                Packet *tag = &SfSniperBarPolys[i].tag;
                SfSniperBarPolys[i].tag.words.color = 0x2840FF40;
                if (i >= 8) {
                    tag->bytes.code |= 2;
                } else {
                    tag->bytes.code &= ~2;
                }
                EGSDisplayAddPoly(gInterfaceWindow, (uint32_t *)&SfSniperBarPolys[i]);
            }
            for (i = 0; i < 2; i++) {
                EGSDisplayAddPoly(gInterfaceWindow, (uint32_t *)&SfSniperArrowPolys[i]);
            }
            iSetupDirectionSprites(SfInterfaceMode);
        }
    }

    spr = (IfaceSprite *)sf_ui_sprite_get(0x2D);
    scale = (int32_t)((uint32_t)lvl << 12) / 12;
    cx = sf_ui_direction_view.x * lvl / 12;
    cy = sf_ui_direction_view.y * lvl / 12;
    w = sf_ui_direction_view.width * lvl / 12;
    h = sf_ui_direction_view.height * lvl / 12;
    spr->scalex = scale;
    gSniperView[0] = sf_multi_origin.x + cx;
    gSniperView[1] = sf_multi_origin.y + cy;
    if (w != 0 || h != 0) {
        gSniperView[2] = w + 1;
        gSniperView[3] = h + 1;
    } else {
        gSniperView[2] = 0;
        gSniperView[3] = 0;
    }

    /* Two quads form each corner bracket. */
    for (i = 0; i < 4; i++) {
        int32_t x, y, x2, y2, x3, y3;
        IfacePoly4 *p;

        if (i & 1) {
            x = cx;
        } else {
            x = cx + w + 1;
        }
        if (i & 2) {
            y = cy;
        } else {
            y = cy + h + 1;
        }
        x2 = (i & 1) ? x + 20 : x - 20;
        y2 = (i & 2) ? y + 15 : y - 15;
        x3 = (i & 1) ? x + 3 : x - 3;
        y3 = (i & 2) ? y + 2 : y - 2;
        if (i & 1) {
            x2 = x2 > 0 ? 0 : x2;
            x3 = x3 > 0 ? 0 : x3;
        } else {
            if (x2 < 0) {
                x2 = 0;
            }
            if (x3 < 0) {
                x3 = 0;
            }
        }
        if (i & 2) {
            y2 = y2 > 0 ? 0 : y2;
            y3 = y3 > 0 ? 0 : y3;
        } else {
            if (y2 < 0) {
                y2 = 0;
            }
            if (y3 < 0) {
                y3 = 0;
            }
        }
        p = SfSniperBarPolys;
        p += i * 2;
        p[0].xy[0] = p[1].xy[0] = XY32(x, y);
        p[0].xy[1] = p[1].xy[2] = XY32(x3, y3);
        p[0].xy[2] = XY32(x, y2);
        p[0].xy[3] = XY32(x3, y2);
        p[1].xy[1] = XY32(x2, y);
        p[1].xy[3] = XY32(x2, y3);
    }

    {
        int32_t top = sf_ui_direction_view.y + sf_ui_direction_view.height;
        int32_t m = sf_ui_direction_view.x;

        SfSniperBarPolys[8].xy[0] = XY32(cx, top + 15);
        SfSniperBarPolys[8].xy[1] = XY32(cx + w + 1, top + 15);
        SfSniperBarPolys[8].xy[2] = XY32(cx, top + 16);
        SfSniperBarPolys[8].xy[3] = XY32(cx + w + 1, top + 16);
        SfSniperBarPolys[9].xy[0] = XY32(cx, top + 9);
        SfSniperBarPolys[9].xy[1] = XY32(cx + 2, top + 9);
        SfSniperBarPolys[9].xy[2] = XY32(cx, top + 15);
        SfSniperBarPolys[9].xy[3] = XY32(cx + 2, top + 15);
        SfSniperBarPolys[10].xy[0] = XY32(cx + w - 1, top + 9);
        SfSniperBarPolys[10].xy[1] = XY32(cx + w + 1, top + 9);
        SfSniperBarPolys[10].xy[2] = XY32(cx + w - 1, top + 15);
        SfSniperBarPolys[10].xy[3] = XY32(cx + w + 1, top + 15);
        SfSniperBarPolys[11].xy[0] = XY32(m - 19, cy);
        SfSniperBarPolys[11].xy[1] = XY32(m - 17, cy);
        SfSniperBarPolys[11].xy[2] = XY32(m - 19, cy + h + 1);
        SfSniperBarPolys[11].xy[3] = XY32(m - 17, cy + h + 1);
        SfSniperBarPolys[12].xy[0] = XY32(m - 17, cy);
        SfSniperBarPolys[12].xy[1] = XY32(m - 10, cy);
        SfSniperBarPolys[12].xy[2] = XY32(m - 17, cy + 1);
        SfSniperBarPolys[12].xy[3] = XY32(m - 10, cy + 1);
        SfSniperBarPolys[13].xy[0] = XY32(m - 17, cy + h);
        SfSniperBarPolys[13].xy[1] = XY32(m - 10, cy + h);
        SfSniperBarPolys[13].xy[2] = XY32(m - 17, cy + h + 1);
        SfSniperBarPolys[13].xy[3] = XY32(m - 10, cy + h + 1);
    }

    /* Each pair of crosshairs jitters until the corresponding span opens. */
    if (w > 100) {
        SfTargetCursorPolys[0].xy0 = XY32(cx + 40, cy);
        SfTargetCursorPolys[0].xy1 = XY32(cx + w - 40, cy);
        SfTargetCursorPolys[1].xy0 = XY32(cx + 40, cy + h);
        SfTargetCursorPolys[1].xy1 = XY32(cx + w - 40, cy + h);
    } else {
        int32_t r;

        r = rand() % (h + 1) - h / 2;
        SfTargetCursorPolys[0].xy0 = XY32(cx, r);
        SfTargetCursorPolys[0].xy1 = XY32(cx + w, r);
        r = rand() % (h + 1) - h / 2;
        SfTargetCursorPolys[1].xy0 = XY32(cx, r);
        SfTargetCursorPolys[1].xy1 = XY32(cx + w, r);
    }
    if (h > 70) {
        SfTargetCursorPolys[2].xy0 = XY32(cx, cy + 30);
        SfTargetCursorPolys[2].xy1 = XY32(cx, cy + h - 30);
        SfTargetCursorPolys[3].xy0 = XY32(cx + w, cy + 30);
        SfTargetCursorPolys[3].xy1 = XY32(cx + w, cy + h - 30);
    } else {
        int32_t r;

        r = rand() % (h + 1) - h / 2;
        SfTargetCursorPolys[2].xy0 = XY32(cx, r);
        SfTargetCursorPolys[2].xy1 = XY32(cx + w, r);
        r = rand() % (h + 1) - h / 2;
        SfTargetCursorPolys[3].xy0 = XY32(cx, r);
        SfTargetCursorPolys[3].xy1 = XY32(cx + w, r);
    }

    /* Each ruler has nine ticks centered on index 4. */
    {
        int32_t left = sf_ui_direction_view.x;

        for (i = 0; i < 9; i++) {
            int32_t d;

            line = &SfTargetCursorPolys[4 + i];
            line->xy0 = XY32(left - 18 + lvl * ((i & 1) ? 5 : 7) / 12, (i - 4) * h / 10);
            d = lvl / 3 + 18;
            line->xy1 = XY32(left - d, (i - 4) * h / 10);
        }
    }
    {
        int32_t baseTop = sf_ui_direction_view.y;
        int32_t height = sf_ui_direction_view.height;

        for (i = 0; i < 9; i++) {
            int32_t top = baseTop + height;
            IfaceLine *tick = &SfTargetCursorPolys[13 + i];
            int16_t x = (i - 4) * w / 10;

            tick->xy0 = XY32(x, (uint16_t)(top + (lvl / 4 + 15)));
            tick->xy1 = XY32(x, (uint16_t)(top + 15 - ((i & 1) ? lvl / 3 : lvl / 2)));
        }
    }
    {
        int32_t top = sf_ui_direction_view.y + sf_ui_direction_view.height;
        int32_t ax, ay, u, t;

        SfSniperArrowPolys[0].xy0 = XY32(sf_ui_direction_view.x - 17, 0);
        SfSniperArrowPolys[1].xy0 = (uint32_t)(top + 15) << 16;
        u = lvl * 9 / 12 - 17;
        ax = sf_ui_direction_view.x + u;
        SfSniperArrowPolys[0].xy1 = XY32(ax, 3);
        SfSniperArrowPolys[0].xy2 = XY32(ax, -3);
        t = lvl * 7 / 12 - 15;
        ay = top - t;
        SfSniperArrowPolys[1].xy1 = XY32(4, ay);
        SfSniperArrowPolys[1].xy2 = XY32(-4, ay);
    }

    iAnimateDirectionSprites(lvl);

    /* Draw the connector to the spare-text window one segment at a time. */
    switch (lvl) {
    case 0:
        SfTargetCursorPolys[22].xy0 = 0;
        break;
    case 3:
        SfTargetCursorPolys[23].xy0 = SfTargetCursorPolys[23].xy1 = 0x04000400;
        /* fallthrough */
    case 1:
    case 2:
        SfTargetCursorPolys[22].xy1 = (uint32_t)((sf_ui_direction_view.y - 20) * lvl / 4) << 16;
        break;
    case 4:
        SfTargetCursorPolys[22].xy1 = (uint32_t)(sf_ui_direction_view.y - 20) << 16;
        SfTargetCursorPolys[23].xy0 = SfTargetCursorPolys[23].xy1 = SfTargetCursorPolys[22].xy1 | 1;
        break;
    case 6:
        SfTargetCursorPolys[24].xy0 = SfTargetCursorPolys[24].xy1 = 0x04000400;
        /* fallthrough */
    case 5:
        SfTargetCursorPolys[23].xy1 = XY32((lvl - 4) * 25, sf_ui_direction_view.y - 20);
        break;
    case 7:
        SfTargetCursorPolys[23].xy1 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 16, sf_ui_direction_view.y - 20);
        SfTargetCursorPolys[24].xy0 = SfTargetCursorPolys[24].xy1 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 16, sf_ui_direction_view.y - 19);
        break;
    case 8:
        SfTargetCursorPolys[25].xy0 = SfTargetCursorPolys[25].xy1 = 0x04000400;
        SfTargetCursorPolys[24].xy1 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 16, (sf_ui_direction_view.y - 20) / 2);
        break;
    case 9:
        SfTargetCursorPolys[24].xy1 = SfTargetCursorPolys[25].xy0 = SfTargetCursorPolys[25].xy1 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 16, -6);
        break;
    case 10:
        SfTargetCursorPolys[25].xy0 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 11, -5);
        SfTargetCursorPolys[25].xy1 =
            XY32(sf_ui_direction_view.x + sf_ui_direction_view.width + 41, -5);
        break;
    }
    SfTargetCursorPolys[22].xy0 = XY32(0, cy - 1);
    return 1;
#undef XY32
}
#endif


/* SF1 unit: claude_main_r12 part 2 of 7 */
/* FORCED: shaping_local (publisher classification, round 8) - the per-component store goes through the AUTHORED static inline
   SfTcClampAxis (include/sf/main_a_inline.h), which has no evidence in the original program; it only reproduces retail's
   cursor reloads (plain stores: 67/97). The row is counted as forced C, not clean. */
/* 0x8003F4B0: InterfaceClampTargetCursorPoint (prototype interface.c func_8003FA60, a static with no MAP entry; called by the target cursor update). Keeps a target cursor point within 320 units of the cursor position: when SquareRoot0 of the offset is larger it scales each component back to 320 along the same direction. Same as the prototype. FORCED (shaping_local, see the note above); the per-component store is a small authored static inline helper (SfTcClampAxis, include/sf/main_a_inline.h), as the stores through a pointer parameter give the retail order (plain member stores let gcc interleave the cursor reloads: 67/97). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/interface.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void InterfaceClampTargetCursorPoint(SfTcVec *pos)
{
    extern int16_t sfCursorX_ __asm__("mTargetCursorPosition");
    extern int16_t sfCursorY_ __asm__("SfHalf_801169EA");
    extern int16_t sfCursorZ_ __asm__("SfHalf_801169EC");
    extern int32_t sfSqrt_(int32_t) __asm__("SquareRoot0");
    int32_t dx = pos->vx - sfCursorX_;
    int32_t dy = pos->vy - sfCursorY_;
    int32_t dz = pos->vz - sfCursorZ_;
    int32_t dist = sfSqrt_(dx * dx + dy * dy + dz * dz);

    if (dist > 320) {
        SfTcClampAxis(&pos->vx, sfCursorX_, dx, dist);
        SfTcClampAxis(&pos->vy, sfCursorY_, dy, dist);
        SfTcClampAxis(&pos->vz, sfCursorZ_, dz, dist);
    }
}
#endif


/* SF1 unit: claude_main_r13 part 1 of 3 */
/* Claude match-main round 13 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40, each started from its
   MrSapps/UnfilteredSyphon prototype counterpart. Kept in its own translation unit so block-scope views do not collide with
   the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8003F634: InterfaceUpdateTargetCursor (prototype interface.c func_8003FBE4, a static with no MAP entry; called by InterfaceUpdate). Target cursor update: targeting comes from the player's target id (target mode only); retail adds the sniper-cursor condition (sniper mode 1 and the player not in CAS state 8, or in state 8 with CAS flag 0x200000 and holding neither weapon 19 nor 20, using the prototype cobj.c HMDLOS_WEAPON form of the weapon lookup with the player's own weapon from gCurrentWeapon). While a cursor is wanted and the player lives it creates/switches the cursor (InterfaceCreateTargetCursor / iDeleteTargetCursor), aims it at the target (InterfaceGetTargetCursorAnchor) or at SniperGetTarget (retail: one call that also returns the sniper target id), clamps it (InterfaceClampTargetCursorPoint) and marks it fresh when it moved more than 16 units; otherwise it fades it (InterfaceAdjustTargetCursorCount(-1)) and keeps the last position. Then projects the point and lays the cursor out (InterfaceLayoutLargeTargetCursor for mode 1; mode 2 = retail InterfaceLayoutSmallTargetCursor with a size from sub_800D0028 of the sniper target's model, 0 without one) and recolours the twelve cursor lines with a random flicker. The recolour loop is the prototype's byte-offset loop (i = 0x108 down to 0 by 0x18 over the colour words, taken as-is). Clean C. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/interface.c, used with the author's permission) as orientation. PS1-only: host builds keep their xport definition. */
#ifdef SF_PS1_MATCHING
void InterfaceUpdateTargetCursor(void)
{
    typedef struct SfTuCas { uint32_t flags; uint8_t pad04[4]; uint8_t active; } SfTuCas;
    typedef struct SfTuTarget { int16_t targetId; } SfTuTarget;
    typedef struct SfTuHealth { uint8_t pad00[8]; int16_t health; } SfTuHealth;
    typedef struct SfTuAnim { uint8_t pad00[8]; uint8_t *hmd; } SfTuAnim;
    typedef struct SfTuGobj { uint8_t pad00[2]; int16_t id; uint8_t pad04[12]; SfTuCas *cas; SfTuTarget *target; SfTuHealth *healthInfo; } SfTuGobj;
    typedef struct SfTuInfo { uint8_t pad00[0x24]; union { uint8_t weapon; uint32_t flags; } w24; uint8_t pad28[12]; SfTuAnim *runtime; uint8_t pad38[20]; } SfTuInfo;
    extern SfTuInfo *sfTuInfo_ __asm__("gameObjectsInfo");
    extern SfTuGobj *sfTuPlayer_ __asm__("gObjPlayer");
    extern int32_t sfTuPlayerOffset_ __asm__("gPlayerOffset");
    extern int32_t sfTuCurrentWeapon_ __asm__("gCurrentWeapon");

    /* Weapon an object carries (prototype cobj.c HMDLOS_WEAPON) */
    #define SF_TU_NPC_WEAPON(id)                                                              \
        (sfTuInfo_[id].w24.weapon != 0                                                          \
             ? sfTuInfo_[id].w24.weapon                                                         \
             : ((sfTuInfo_[id].w24.flags & 0x3000) != 0x1000 ? ((sfTuInfo_[id].w24.flags & 0x3000) == 0x2000 ? 20 : 0) : 19))
    #define SF_TU_PLAYER_WEAPON() \
        (sfTuPlayer_->id != sfTuPlayerOffset_ ? SF_TU_NPC_WEAPON(sfTuPlayer_->id) : sfTuCurrentWeapon_)
    typedef struct SfTuLine { int32_t link; int32_t depth; uint32_t tag; int32_t color; int32_t xy0; int32_t xy1; } SfTuLine;
    extern uint8_t sfTuTargetMode_ __asm__("SfByte_80116B7C");
    extern int32_t sfTuSniperMode_ __asm__("gSniperMode");
    extern int16_t sfTuCursorMode_ __asm__("SfHalf_801169EE");
    extern int16_t sfTuCursorX_ __asm__("mTargetCursorPosition");
    extern int16_t sfTuCursorY_ __asm__("SfHalf_801169EA");
    extern int16_t sfTuCursorZ_ __asm__("SfHalf_801169EC");
    extern int32_t sfTuCursorScale_ __asm__("SfTargetCursorActive");
    extern void **sfTuCamera_ __asm__("gCamera");
    extern SfTuLine sfTuLines_[36] __asm__("SfTargetCursorPolys");
    extern void InterfaceCreateTargetCursor(int32_t targeting);
    extern void iDeleteTargetCursor(void);
    extern int32_t InterfaceAdjustTargetCursorCount(int32_t step);
    extern void InterfaceGetTargetCursorAnchor(SfTcVec *pos);
    extern SfTcVec *sfTuSniperTarget_(int32_t *id) __asm__("SniperGetTarget");
    extern void sfTuToScreen_(SfTcVec *in, void *display, SfTcVec *out) __asm__("EGSDisplayTransformWorldPointToScreen");
    extern void InterfaceLayoutLargeTargetCursor(SfTcVec *pos, int32_t fresh);
    extern void InterfaceClampTargetCursorPoint(SfTcVec *pos);
    extern void InterfaceLayoutSmallTargetCursor(SfTcVec *pos, int32_t fresh, int32_t size);
    SfTcVec pos;
    SfTcVec *aim;
    int32_t targeting = 0;
    int32_t sniper;
    int32_t fresh;
    int32_t targetId;
    int32_t r;
    int32_t c;
    int32_t i;

    if (sfTuTargetMode_) {
        targeting = (uint32_t)~sfTuPlayer_->target->targetId >> 31;
    }
    sniper = 0;
    if (sfTuSniperMode_ == 1 &&
        (sfTuPlayer_->cas->active != 8 ||
         ((sfTuPlayer_->cas->flags & 0x200000) && SF_TU_PLAYER_WEAPON() != 19 && SF_TU_PLAYER_WEAPON() != 20))) {
        sniper = 1;
    }
    fresh = 0;
    targetId = -1;
    if ((targeting || sniper) && sfTuPlayer_->healthInfo->health > 0) {
        if ((targeting || sniper) && sfTuCursorMode_ == 0) {
            InterfaceCreateTargetCursor(targeting);
        } else if (targeting) {
            if (sfTuCursorMode_ == 2) {
                iDeleteTargetCursor();
                InterfaceCreateTargetCursor(1);
            }
        } else if (sfTuCursorMode_ == 1) {
            iDeleteTargetCursor();
            InterfaceCreateTargetCursor(0);
        }
        if (sfTuCursorMode_) {
            InterfaceAdjustTargetCursorCount(1);
            if (targeting) {
                InterfaceGetTargetCursorAnchor(&pos);
            } else {
                aim = sfTuSniperTarget_(&targetId);
                pos.vx = aim->vx;
                pos.vy = aim->vy;
                pos.vz = aim->vz;
            }
            if (targeting && sfTuCursorScale_ >= 4) {
                InterfaceClampTargetCursorPoint(&pos);
            }
            if ((uint32_t)(pos.vx - sfTuCursorX_ + 16) < 33 && (uint32_t)(pos.vy - sfTuCursorY_ + 16) < 33 &&
                (uint32_t)(pos.vz - sfTuCursorZ_ + 16) < 33) {
                if (sfTuCursorScale_ < 4) {
                    fresh = 1;
                }
            } else {
                sfTuCursorX_ = pos.vx;
                sfTuCursorY_ = pos.vy;
                sfTuCursorZ_ = pos.vz;
                fresh = 1;
            }
        }
    } else {
        if (!InterfaceAdjustTargetCursorCount(-1)) {
            return;
        }
        fresh = 1;
        pos.vx = sfTuCursorX_;
        pos.vy = sfTuCursorY_;
        pos.vz = sfTuCursorZ_;
    }
    sfTuToScreen_(&pos, *sfTuCamera_, &pos);
    pos.vy = -pos.vy;
    if (sfTuCursorMode_) {
        if (sfTuCursorMode_ == 1) {
            InterfaceLayoutLargeTargetCursor(&pos, fresh);
        } else {
            InterfaceLayoutSmallTargetCursor(&pos, fresh, targetId < 0 ? 0 : (int16_t)sub_800D0028(sfTuInfo_[targetId].runtime->hmd));
        }
        r = rand() & 0x1F;
        c = ((r + 0x21) << 16) | ((r | 0xE0) << 8) | (r + 0x21) | 0x40000000;
        for (i = 0x108; i >= 0; i -= 0x18) {
            *(int32_t *)((uint8_t *)&sfTuLines_[0].color + i) = c;
        }
    }
#undef SF_TU_PLAYER_WEAPON
#undef SF_TU_NPC_WEAPON
}
#endif


/* SF1 unit: demo_map_matches part 164 of 270 */
/* US 0x8003FB0C. Dispatch slot 14 corresponds to InterfaceUpdate at
 * 0x8003FF00 in the November MAP. See MrSapps/UnfilteredSyphon 8950f27,
 * src/main/interface.c. Retail drops the prototype's extra interface
 * check before drawing the radar. The mode can change during the update. */
#ifdef SF_PS1_MATCHING
void InterfaceUpdate(void)
{
    extern uint8_t gInEOLState __asm__("SfByte_801168D8");
    extern uint8_t sf_lower_radar_enabled_byte;
    extern int32_t SfInterfaceMode;
    extern uint32_t SfRadarFramePolys[2][9];
    extern uint8_t SfInterfaceAnimating;
    extern void NPCLosCheck(void);
    extern void NPCAim(void);
    extern void SniperUpdate(void);
    extern void InterfaceUpdateTargetCursor(void);
    extern void InterfaceRadarUpdate(void);
    extern void WeaponUpdate(void);
    extern uint8_t InterfaceAnimate(void);
    extern void InterfaceUpdateScopeFlicker(void);
    extern void iInterfaceDoSniffer(void);
    extern void InterfaceAddRandomSnifferText(void);
    extern void InterfaceMetersUpdate(void);
    extern void SysPostMessage(int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t, int32_t);

    if (!gInEOLState) {
        NPCLosCheck();
        NPCAim();
    }
    SniperUpdate();
    if (SfInterfaceMode == 1) {
        SF_SPAD_CALL0(InterfaceUpdateTargetCursor);
    }
    if (sf_lower_radar_enabled_byte && SfRadarFramePolys[0][0])
        InterfaceRadarUpdate();
    WeaponUpdate();
    if (SfInterfaceAnimating) {
        InterfaceAnimate();
    } else {
        switch (SfInterfaceMode) {
        case 0:
        case 1:
        case 4:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
        case 2:
        case 3:
            InterfaceUpdateScopeFlicker();
            break;
        case 5:
            iInterfaceDoSniffer();
            InterfaceAddRandomSnifferText();
            break;
        }
        InterfaceMetersUpdate();
    }
    SysPostMessage(14, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
}
#endif

/* 0x80044870: InterfaceUpdateScopeFlicker (prototype counterpart func_800454B8 (interface.c), unnamed in both MAPs). Interface idle flicker: while the interface mode is 2 or 3, a 1-in-16 random roll sets the flicker counter at 0x80116670 to a random value 0..5, otherwise the counter counts down to zero. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void InterfaceUpdateScopeFlicker(void)
{
    extern int rand(void);
    extern int32_t SfInterfaceMode;
    extern int32_t SfWord_80116670;

    if (SfInterfaceMode != 2) {
        if (SfInterfaceMode != 3)
            return;
    }
    if ((rand() & 0xF) == 15) {
        SfWord_80116670 = rand() % 6;
    } else if (SfWord_80116670 > 0) {
        SfWord_80116670--;
    }
}
#endif


/* SF1 unit: main_a_retail part 91 of 278 */
/* InterfaceSetChasePointerTarget: retail 0x8003FC44, 144 bytes; prototype 0x80040048 (SIPHON.MAP). */
void InterfaceSetChasePointerTarget(int32_t * target)
{
    extern void * gInterfaceWindow;
    typedef SfMainAChase Chase;
    extern Chase SfInterfaceChasePointer;
    {
        Chase *chase = &SfInterfaceChasePointer;
        chase->x = target[0];
        chase->y = target[1];
        chase->z = target[2];
    }
    if (SfInterfaceChasePointer.x == 0 && SfInterfaceChasePointer.y == 0 && SfInterfaceChasePointer.z == 0)
        SfInterfaceChasePointer.y = 1;
    if (SfInterfaceChasePointer.poly_tag == 0 && SF_RADAR_ENABLED)
        EGSDisplayAddPoly((void *)(gInterfaceWindow), (void *)(&SfInterfaceChasePointer.poly_tag));
}


/* SF1 unit: main_a_retail part 113 of 278 */
/* InterfaceHealthMeterTexture: retail 0x8003FD24, 172 bytes; prototype 0x80040128 (SIPHON.MAP). */
void InterfaceHealthMeterTexture(uint8_t * texture)
{
    extern int16_t SfHealthMeterRect[4];
    extern int16_t SfHealthMeterClut[256];
#ifdef SF_PS1_MATCHING
    extern void *memcpy(void *dest, const void *source, size_t size);
#define SF_METER_COPY memcpy
#else
#define SF_METER_COPY(dest, source, size) do { \
        volatile uint8_t *d_ = (volatile uint8_t *)(dest); \
        const uint8_t *s_ = (const uint8_t *)(source); \
        size_t n_ = (size); \
        while (n_--) \
            *d_++ = *s_++; \
    } while (0)
#endif
    int16_t *clut;
    int32_t i;
    SfHealthMeterRect[0] = *(int16_t *)(texture + 28);
    SfHealthMeterRect[1] = *(int16_t *)(texture + 30);
    SfHealthMeterRect[2] = *(int16_t *)(texture + 32);
    SfHealthMeterRect[3] = *(int16_t *)(texture + 34);
    SF_METER_COPY(SfHealthMeterClut, *(void **)(texture + 36), (size_t)(SfHealthMeterRect[2] * 2));
    clut = SfHealthMeterClut;
    for (i = 0; i < 256; i++, clut++) {
        if (*clut & 0x7FFF)
            *clut = (int16_t)(*clut | 0x8000);
    }
    SfHealthMeterClut[205] = (int16_t)(SfHealthMeterClut[205] & 0x7FFF);
#undef SF_METER_COPY
}


/* SF1 unit: counterpart_matches part 62 of 128 */
/* 0x8003FDD0: InterfaceWeaponDisplayUpdate (prototype MAP name). Rebuilds the weapon rounds string for the current weapon. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void InterfaceWeaponDisplayUpdate(void)
{
    extern uint16_t SfWeaponRoundsStringId;
    extern int32_t gCurrentWeapon[];
    extern uint16_t WeaponMakeRoundsString(uint16_t previous, int32_t weapon);

    SfWeaponRoundsStringId = WeaponMakeRoundsString(SfWeaponRoundsStringId, gCurrentWeapon[0]);
}


/* SF1 unit: main_a_retail part 48 of 278 */
/* InterfaceCountdownPause: retail 0x8003FE00, 88 bytes; prototype 0x8004020C (SIPHON.MAP). */
void InterfaceCountdownPause(int32_t paused)
{
    extern uint16_t SfCountdownTextId;
    extern int32_t SfCountdownPaused;
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    if ((SfCountdownPaused = paused == 0) != 0 && SfCountdownTextId != 0xffff)
        SysPostMessage(15, 4, 0xfffe, 0xfffe, 0, 0, 0, 0);
}


/* SF1 unit: main_a_retail part 244 of 278 */
/* InterfaceCountdownDisplay: retail 0x8003FE58, 560 bytes; prototype 0x80040264 (SIPHON.MAP). */
void InterfaceCountdownDisplay(void)
{
    extern int32_t SfCountdownTimer;
    extern uint16_t SfCountdownTextId;
    extern int32_t SfCountdownState;
    extern int32_t SfInterfaceMode;
    extern int32_t SfCountdownBlink;
    extern uint8_t SfCountdownColorA[3];
    extern uint8_t SfCountdownColorB[3];
    extern int32_t TextReplaceString(uint16_t id, char *text);
    extern void TextSetStringIntensity(uint16_t id, uint8_t r, uint8_t g, uint8_t b);
    char text[9];
    int32_t minutes;
    int32_t seconds;
    int32_t ticks;

    if (SfCountdownTimer > 0) {
        minutes = SfCountdownTimer / 1200;
        seconds = SfCountdownTimer % 1200;
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
        ticks = seconds % 20 / 2; /* PAL: 50 Hz ticks */
#else
        ticks = seconds % 20 / 3;
#endif
        seconds = seconds / 20;
        if (ticks == 0 && seconds == 0) {
            SfCountdownBlink = 0;
        } else {
            int32_t blink = SfCountdownBlink;
            SfCountdownBlink = blink - 7;
            if (SfCountdownBlink < 0)
                SfCountdownBlink = blink + 3;
        }
    } else {
        SfCountdownBlink = 0;
        minutes = 0;
        seconds = 0;
        ticks = 0;
    }
#if defined(SF_VERSION_NTSC_J) || defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    {
        /* PAL: the separators and terminator come from the countdown format string. */
        extern char *gCountdownFmt[];
        extern char *strcpy(char *dst, const char *src);

        strcpy(text, gCountdownFmt[0]);
        text[0] = (char)(minutes / 10 + '0');
        text[1] = (char)(minutes % 10 + '0');
        text[3] = (char)(seconds / 10 + '0');
        text[4] = (char)(seconds % 10 + '0');
        text[6] = (char)(ticks + '0');
        text[7] = (char)(SfCountdownBlink + '0');
    }
#else
    text[0] = (char)(minutes / 10 + '0');
    text[1] = (char)(minutes % 10 + '0');
    text[2] = ':';
    text[3] = (char)(seconds / 10 + '0');
    text[4] = (char)(seconds % 10 + '0');
    text[5] = ':';
    text[6] = (char)(ticks + '0');
    text[7] = (char)(SfCountdownBlink + '0');
    text[8] = 0;
#endif
    SfCountdownTextId = (uint16_t)TextReplaceString(SfCountdownTextId, text);
    if (minutes > 0) {
        if (SfCountdownState != 2) {
            SfCountdownState = 2;
            if (SfInterfaceMode == 1)
                TextSetStringIntensity(SfCountdownTextId, (uint8_t)(SfCountdownColorA[0] + 20), (uint8_t)(SfCountdownColorA[1] + 30), (uint8_t)(SfCountdownColorA[2] + 40));
            else
                TextSetStringIntensity(SfCountdownTextId, SfCountdownColorB[0], SfCountdownColorB[1], SfCountdownColorB[2]);
        }
    } else if (SfCountdownState != 1) {
        SfCountdownState = 1;
        TextSetStringIntensity(SfCountdownTextId, 192, 80, 96);
    }
}


/* SF1 unit: main_a_retail part 213 of 278 */
/* InterfaceCountdownUpdate: retail 0x80040088, 160 bytes; prototype 0x80040494 (SIPHON.MAP). */
void InterfaceCountdownUpdate(void)
{
    extern int32_t SfCountdownPaused;
    extern int32_t SfCountdownStep;
    extern int32_t SfCountdownTimer;
    extern int32_t SfCountdownCallback;
    extern uint16_t SfCountdownTextId;
    extern void InterfaceCountdownDisplay(void);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    if (SfCountdownPaused == 0)
        return;
    if (SfCountdownStep > SfCountdownTimer) {
        ((void (*)(void))(uintptr_t)SfCountdownCallback)();
        SfCountdownStep = SfCountdownTimer = 0x7FFFFFFF;
    } else {
        SfCountdownTimer = SfCountdownTimer - 1;
        if (SfCountdownTextId != 0xFFFF) {
            InterfaceCountdownDisplay();
            SysPostMessage(15, 4, 0xFFFE, 0xFFFE, 0, 0, 0, 0);
        }
    }
}

/* SfInterfaceCountdownStartCallback: retail 0x80040128, 44 bytes; AUTHORED name. */
void SfInterfaceCountdownStartCallback(void)
{
    extern int32_t SfCountdownStartA;
    extern int32_t SfCountdownStartB;
    extern int32_t SfCountdownStartC;
    extern void InterfaceStartCountdown(int16_t a, int16_t b, int32_t c);
    InterfaceStartCountdown((int16_t)SfCountdownStartA, (int16_t)SfCountdownStartB, SfCountdownStartC);
}


/* SF1 unit: main_a_retail part 62 of 278 */
/* InterfaceStartCountdownAfterGameCam: retail 0x80040154, 76 bytes; prototype 0x80040560 (SIPHON.MAP). */
void InterfaceStartCountdownAfterGameCam(int16_t a, int16_t b, int32_t c)
{
    extern int32_t SfCountdownStartA;
    extern int32_t SfCountdownStartB;
    extern int32_t SfCountdownStartC;
    extern void SysExeTickQueueTimer(void *callback, int32_t ticks, int32_t argument);
    extern void GameCamCheckScriptCamDoneCallback(void *callback);
    extern void SfInterfaceCountdownStartCallback(void);
    SfCountdownStartA = a;
    SfCountdownStartB = b;
    SfCountdownStartC = c;
    SysExeTickQueueTimer((void *)(uintptr_t)GameCamCheckScriptCamDoneCallback, 20, (int32_t)(uintptr_t)SfInterfaceCountdownStartCallback);
}


/* SF1 unit: main_a_retail part 74 of 278 */
/* InterfaceStartCountdown: retail 0x800401A0, 172 bytes; prototype 0x800405AC (SIPHON.MAP). */
void InterfaceStartCountdown(int16_t seconds, int16_t step, int32_t callback)
{
    extern uint16_t SfCountdownTextId;
    extern int32_t SfCountdownTimer;
    extern int32_t SfCountdownStep;
    extern int32_t SfCountdownCallback;
    extern int32_t SfCountdownState;
    extern char SfCountdownText[];
    extern char *gCountdownFmt[];
    extern int32_t TextAddPersistentString(void *font, void *text, int32_t y, int32_t x);
    extern void TextSetStringJustification(int32_t id, int32_t justification);
    extern void SysPostMessage(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h);
    extern void InterfaceCountdownDisplay(void);
    SfCountdownCallback = callback;
    SfCountdownTimer = seconds * 20;
    SfCountdownStep = step * 20;
    SfCountdownTextId = (uint16_t)TextAddPersistentString(gCountdownFmt[0], SfCountdownText, -153, 50 + SF_HUD_VERTICAL_OFFSET);
    TextSetStringJustification(SfCountdownTextId, 0);
    SysPostMessage(15, 4, 0xfffe, 0xfffe, 0, 0, 0, 0);
    InterfaceCountdownDisplay();
    SfCountdownState = 5;
}


/* SF1 unit: main_a_retail part 44 of 278 */
/* InterfaceCountdownAbort: retail 0x8004024C, 48 bytes; prototype 0x80040658 (SIPHON.MAP). */
void InterfaceCountdownAbort(void)
{
    extern uint16_t SfCountdownTextId;
    extern int32_t SfCountdownTimer;
    extern void TextRemoveString(int32_t id);
    TextRemoveString(SfCountdownTextId);
    SfCountdownTextId = 0xffff;
    SfCountdownTimer = 0;
}


/* SF1 unit: main_a_retail part 141 of 278 */
/* InterfaceCountdownReset: retail 0x8004027C, 12 bytes; prototype 0x80040688 (SIPHON.MAP). */
void InterfaceCountdownReset(int32_t time)
{
    extern int32_t SfCountdownTimer;
    SfCountdownTimer = time;
}

/* InterfaceCountdownGet: retail 0x80040288, 12 bytes; prototype 0x80040694 (SIPHON.MAP). */
int16_t InterfaceCountdownGet(void)
{
    extern int32_t SfCountdownTimer;
#ifdef SF_PS1_MATCHING
    return *(int16_t *)&SfCountdownTimer; /* the original reads the low halfword */
#else
    return (int16_t)SfCountdownTimer;
#endif
}


/* SF1 unit: claude_main_r3 part 20 of 35 */
/* 0x80040294: InterfaceRefreshWeaponIcon (retail inventory name). Hides the shown weapon icon, makes the current weapon the shown one, shows its icon and updates the weapon display. Match-main round 3, reconstructed from the US retail executable. */
void InterfaceRefreshWeaponIcon(void)
{
    extern int32_t SfWeaponShownWeapon;
    extern void *gInterfaceWindow;
    extern int32_t gCurrentWeapon[];
    extern SfSpriteMulti SfWeaponIconMultis[];
    extern void InterfaceWeaponDisplayUpdate(void);

    SpriteHideMulti((uint32_t)(uintptr_t)gInterfaceWindow, &SfWeaponIconMultis[sf_ui_weapon_view[SfWeaponShownWeapon << 5]]);
    SfWeaponShownWeapon = gCurrentWeapon[0];
    SpriteShowMulti((uint32_t)(uintptr_t)gInterfaceWindow, &SfWeaponIconMultis[sf_ui_weapon_view[SfWeaponShownWeapon << 5]]);
    InterfaceWeaponDisplayUpdate();
}


/* SF1 unit: interface */
#include "sf/recovered.h"

void InterfaceBuildWeaponStrip(uint32_t weapon)
{
#ifndef SF_PROTOTYPE_19981111
    static const char filename[16] = "s/intrface.c";
#endif
    int32_t i, j, count, x;
    uint32_t *destination, *source;
    const SfUiDescription *description;
    SfUiMulti *multi;
    for (i = 2; i != -1; --i)
        weapon = sf_ui_previous_id(weapon);
    for (i = 0, x = -294; i < 7; ++i, x += 98) {
        description = &sf_ui_descriptions[sf_ui_weapon_view[weapon << 5]];
        destination = sf_ui_allocate(6);
#ifndef SF_PROTOTYPE_19981111
        if (destination == NULL)
            sf_ui_assert(1, NULL, filename, SF_INTRFACE_LINE(2847));
#endif
        source = sf_ui_sprite_get(description->sprite_id);
#ifndef SF_PS1_MATCHING
        count = description->count;
#endif
        for (j = 0; j <
#ifdef SF_PS1_MATCHING
             description->count
#else
             count
#endif
             ; ++j) {
#ifdef SF_PS1_MATCHING
            ((SfUiSprite44 *)destination)[j] = ((const SfUiSprite44 *)source)[j];
#else
            uint32_t *output = destination + 11u*(uint32_t)j;
            const uint32_t *input = source + 11u*(uint32_t)j;
            uint32_t block;
            for (block = 0; block < 8; block += 4) {
                uint32_t a = input[block], b = input[block+1];
                uint32_t c = input[block+2], d = input[block+3];
                output[block] = a;
                output[block+1] = b;
                output[block+2] = c;
                output[block+3] = d;
            }
            {
                uint32_t a = input[8], b = input[9], c = input[10];
                output[8] = a;
                output[9] = b;
                output[10] = c;
            }
#endif
            destination[11u*(uint32_t)j + 9u] = 0;
            destination[11u*(uint32_t)j + 10u] = 0;
        }
        multi = &sf_ui_groups[i];
        sf_ui_multi_create(multi, j, destination);
        sf_ui_multi_show(sf_ui_window, multi);
        sf_ui_multi_set_xy(multi, x, -80);
        weapon = sf_ui_next_id(weapon);
    }
}

/* SF1 unit: demo_map_matches part 69 of 270 */
/* 0x800404D0: InterfaceDestroyWeaponStrip (authored name; counterpart unnamed in both MAPs). Tears down the seven weapon-strip sprite groups: hides each in the interface window, disposes of its temporary sprites and destroys the group. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void InterfaceDestroyWeaponStrip(void)
{
    extern SfSpriteMulti SfWeaponStripMultis[];
    extern void *gInterfaceWindow;
    int32_t i;

    for (i = 0; i < 7; i++) {
        SpriteHideMulti((uint32_t)(uintptr_t)gInterfaceWindow, &SfWeaponStripMultis[i]);
        SpriteDisposeTemporary((SfSpriteRecord44 *)(uintptr_t)SfWeaponStripMultis[i].sprites);
        SpriteDestroyMulti(&SfWeaponStripMultis[i]);
    }
}
#endif


/* SF1 unit: demo_map_matches part 233 of 270 */
#ifdef SF_PS1_MATCHING
/* Retail 0x80040548: rebuild the seven-group weapon strip for a selection step. */
void InterfaceScrollWeaponStrip(int32_t weapon, int32_t direction)
{
    extern void InterfaceDestroyWeaponStrip(void);
    extern int32_t WeaponGetNextID(int32_t weapon);
    extern int32_t WeaponGetPreviousID(int32_t weapon);
    extern SfSpriteMulti SfWeaponStripMultis[];
    SfSpriteMulti *group;
    int32_t i;

    InterfaceDestroyWeaponStrip();
    if (direction > 0)
        weapon = WeaponGetNextID(weapon);
    else
        weapon = WeaponGetPreviousID(weapon);
    InterfaceBuildWeaponStrip(weapon);
    for (i = 0, group = SfWeaponStripMultis; i < 7; i++, group++) {
        int32_t strip_slot = i - 3;
        SpriteSetMultiXY(group, (strip_slot + direction) * 98, -80);
    }
}
#endif


/* SF1 unit: counterpart_matches part 119 of 128 */
/* 0x800405F4: InterfaceWeaponSelect (prototype MAP name). Weapon-select strip handler: while the select button is held it saves the joystick mode, builds and shows the selection boxes and lines, hides the current weapon icon, scrolls the seven strip entries and steps the weapon with WeaponSelect; on release it removes the strip and either reselects, or reloads and requests the draw action (37) when the weapon was moved, then restores the joystick mode. The hold counter, saved mode, moved flag, shown weapon and strip/box/line/icon views are AUTHORED names; SfWeaponStripMultis is a second access view of sf_ui_groups. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void InterfaceWeaponSelect(uint8_t held, int32_t dir)
{
    extern int32_t SfWeaponSelectHoldCount;
    extern int32_t SfWeaponSelectSavedJoyMode;
    extern uint8_t SfWeaponSelectMoved;
    extern int32_t SfWeaponShownWeapon;
    extern int32_t SfInterfaceMode;
    extern int32_t gInterfaceCurrentMode[1];
    extern void *gInterfaceWindow;
    extern uint8_t *gObjPlayer;
    extern int32_t gPlayerOffset;
    extern int32_t gCurrentWeapon[];
    extern uint16_t SfWeaponRoundsStringId;
    extern uint32_t SfWeaponSelectBoxes[];
    extern uint32_t SfWeaponSelectLines[];
    extern SfSpriteMulti SfWeaponIconMultis[];
    extern char SfWeaponSelectBlankText[];
    extern SfSpriteMulti SfWeaponStripMultis[];
    extern void WeaponSelect(uint8_t *gobj, int32_t weapon, int32_t quiet);
    extern void InterfaceWeaponDisplayUpdate(void);
    extern int32_t WeaponReload(int32_t weapon);
    extern void CASRequestAction(int32_t id, int32_t action);
    extern int32_t TextReplaceString(uint16_t id, char *text);
    extern void InterfaceScrollWeaponStrip(int32_t weapon, int32_t dir);
    extern void InterfaceDestroyWeaponStrip(void);
    int32_t weapon;
    int32_t step;
    int32_t i;
    uint8_t sprite;
    int16_t x;

    if (held) {
        if (SfWeaponSelectHoldCount == -5) {
            SfWeaponSelectSavedJoyMode = GameSysJoystickSetMode(6);
        } else if (GameSysJoystickGetMode() != 6) {
            SfWeaponSelectSavedJoyMode = GameSysJoystickGetMode();
            GameSysJoystickSetMode(6);
        }
    }
    if (SfInterfaceMode != 1 || gInterfaceCurrentMode[0] != 1) {
        if (!held) {
            if (SfWeaponSelectHoldCount >= -4) {
                WeaponSelect(gObjPlayer, 27, 0);
                SfWeaponShownWeapon = gCurrentWeapon[0];
                InterfaceWeaponDisplayUpdate();
                SfWeaponSelectHoldCount = -5;
                if (SfWeaponSelectSavedJoyMode != 6)
                    SfWeaponSelectSavedJoyMode = GameSysJoystickSetMode(SfWeaponSelectSavedJoyMode);
            }
        } else if (SfWeaponSelectHoldCount < 0) {
            SfWeaponSelectHoldCount++;
        }
        return;
    }
    if (dir != 0 && !SfWeaponSelectMoved) {
        if (SfWeaponSelectHoldCount < 0)
            goto done;
        SfWeaponSelectMoved = 1;
    }
    if (SfWeaponSelectHoldCount >= 0) {
        if (held) {
            if (SfWeaponSelectHoldCount == 0) {
                EGSDisplayBuildLineF((uint32_t)(uintptr_t)&SfWeaponSelectLines[0], 0x808080, 0xFFA4FF38, 0xFFA400C8);
                EGSDisplayBuildLineF((uint32_t)(uintptr_t)&SfWeaponSelectLines[6], 0x808080, 0xFFBCFF38, 0xFFBC00C8);
                EGSDisplayBuildPoly4F((uint32_t)(uintptr_t)&SfWeaponSelectBoxes[0], 0x503028, 0xFFA6FF38, 0xFFA600C8, 0xFFBBFF38, 0xFFBB00C8);
                EGSDisplayBuildPoly4F((uint32_t)(uintptr_t)&SfWeaponSelectBoxes[9], 0x503028, 0xFFA3FFCF, 0xFFA30031, 0xFFBEFFCF, 0xFFBE0031);
                ((uint8_t *)SfWeaponSelectBoxes)[15] |= 2;
                ((uint8_t *)SfWeaponSelectBoxes)[51] |= 2;
                EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectBoxes[0]);
                EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectBoxes[9]);
                EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectLines[0]);
                EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectLines[6]);
                weapon = gCurrentWeapon[0];
                SpriteHideMulti((uint32_t)(uintptr_t)gInterfaceWindow, &SfWeaponIconMultis[sf_ui_weapon_view[weapon << 5]]);
                InterfaceBuildWeaponStrip(weapon);
                SfWeaponRoundsStringId = TextReplaceString(SfWeaponRoundsStringId, SfWeaponSelectBlankText);
            }
            x = SfWeaponStripMultis[3].x;
            if (x != 0) {
                step = x;
                if ((uint32_t)(x + 32) > 64)
                    step >>= 2;
                else
                    step >>= 1;
                if (step == 0) {
                    step = -1;
                    if (SfWeaponStripMultis[3].x > 0)
                        step = 1;
                }
                for (i = 0; i < 7; i++)
                    sf_ui_multi_set_xy(&sf_ui_groups[i], SfWeaponStripMultis[i].x - step, -80);
            }
            if (dir != 0) {
                InterfaceScrollWeaponStrip(gCurrentWeapon[0], dir);
                for (i = dir; i > 0; i--)
                    WeaponSelect(gObjPlayer, 27, 1);
                for (; i < 0; i++)
                    WeaponSelect(gObjPlayer, 28, 1);
            }
        } else if (SfWeaponSelectHoldCount > 0) {
            sprite = sf_ui_weapon_view[gCurrentWeapon[0] << 5];
            InterfaceDestroyWeaponStrip();
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectBoxes[0]);
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectBoxes[9]);
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectLines[0]);
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, &SfWeaponSelectLines[6]);
            sf_ui_multi_show((uint32_t)(uintptr_t)gInterfaceWindow, (SfUiMulti *)&SfWeaponIconMultis[sprite]);
        }
    }
done:
    if (held) {
        SfWeaponSelectHoldCount++;
        return;
    }
    if (SfWeaponSelectHoldCount >= -4) {
        if (SfWeaponSelectHoldCount < 2 && !SfWeaponSelectMoved) {
            WeaponSelect(gObjPlayer, 27, 0);
        } else if (SfWeaponSelectMoved) {
            WeaponReload(gCurrentWeapon[0]);
            CASRequestAction(gPlayerOffset, 37);
        }
        SfWeaponSelectHoldCount = -5;
        SfWeaponSelectMoved = 0;
        SfWeaponShownWeapon = gCurrentWeapon[0];
        InterfaceWeaponDisplayUpdate();
        if (SfWeaponSelectSavedJoyMode != 6)
            SfWeaponSelectSavedJoyMode = GameSysJoystickSetMode(SfWeaponSelectSavedJoyMode);
    }
}


/* SF1 unit: demo_map_matches part 229 of 270 */
/* Retail 0x80040B50: report 0 at the upper limit even when the step stores 13. */
#ifdef SF_PS1_MATCHING
uint8_t InterfaceStepAnimLevel(uint8_t up, long *value)
{
    if (up) {
        if (*value >= 13)
            goto at_limit;
        ++*value;
        if (*value < 13)
            return 1;
at_limit:
        return 0;
    }
    if (*value < 0)
        goto at_limit;
    --*value;
    return 1;
}
#endif


/* SF1 unit: interface_update */
#include "sf/recovered.h"

#ifndef SF_PS1_MATCHING
static void sf_ui_direction_copy44(SfUiDirectionSprite *output, const SfUiDirectionSprite *input)
{
    uint32_t block;
    volatile uint32_t *destination = output->word;
    const volatile uint32_t *source = input->word;
    for (block = 0; block < 8; block += 4) {
        uint32_t a = source[block], b = source[block+1];
        uint32_t c = source[block+2], d = source[block+3];
        destination[block] = a;
        destination[block+1] = b;
        destination[block+2] = c;
        destination[block+3] = d;
    }
    {
        uint32_t a = source[8], b = source[9], c = source[10];
        destination[8] = a;
        destination[9] = b;
        destination[10] = c;
    }
}
#endif

void iSetupDirectionSprites(int32_t mode)
{
#ifndef SF_PROTOTYPE_19981111
    static const char filename[16] = "s/intrface.c";
#endif
    int32_t x, y, i;
#ifndef SF_PS1_MATCHING
    SfUiDirectionSprite *source, *sprites, *record;
    uint32_t link;
#endif
    switch (mode) {
    case 2:
        y = sf_ui_direction_view.y + sf_ui_direction_view.height + 25;
        x = sf_ui_direction_view.x - 27;
        break;
    case 3:
        y = -60;
        x = 150;
        break;
    default:
        return;
    }
    sf_ui_direction_first = (SfUiDirectionSprite *)sf_ui_allocate(5);
#ifndef SF_PROTOTYPE_19981111
    if (sf_ui_direction_first == NULL)
        sf_ui_assert(1, NULL, filename, SF_INTRFACE_LINE(3149));
#endif
#ifdef SF_PS1_MATCHING
    sf_ui_direction_first[0] = sf_ui_direction_first[4] = *(const SfUiDirectionSprite *)sf_ui_sprite_get(53);
    sf_ui_direction_first[1] = sf_ui_direction_first[3] = *(const SfUiDirectionSprite *)sf_ui_sprite_get(52);
    sf_ui_direction_first[2] = *(const SfUiDirectionSprite *)sf_ui_sprite_get(51);
#else
    source = (SfUiDirectionSprite *)sf_ui_sprite_get(53);
    sprites = sf_ui_direction_first;
    sf_ui_direction_copy44(sprites+4, source);
    sf_ui_direction_copy44(sprites, sprites+4);
    source = (SfUiDirectionSprite *)sf_ui_sprite_get(52);
    sprites = sf_ui_direction_first;
    sf_ui_direction_copy44(sprites+3, source);
    sf_ui_direction_copy44(sprites+1, sprites+3);
    source = (SfUiDirectionSprite *)sf_ui_sprite_get(51);
    sprites = sf_ui_direction_first;
    sf_ui_direction_copy44(sprites+2, source);
#endif
    for (i = 0; i < 5; ++i) {
#ifdef SF_PS1_MATCHING
        sf_ui_direction_first[i].field.link = sf_ui_list_add(sf_ui_window + 144, &sf_ui_direction_first[i]);
        sf_ui_direction_first[i].field.x = (int16_t)x;
#else
        link = sf_ui_list_add(sf_ui_window + 144, &sf_ui_direction_first[i]);
        record = &sf_ui_direction_first[i];
        record->field.link = link;
        record->field.x = (int16_t)x;
#endif
    }
    for (i = 0; i < 8; ++i) {
#ifdef SF_PS1_MATCHING
        sf_ui_direction_second[i].field.link = sf_ui_list_add(sf_ui_window + 144, &sf_ui_direction_second[i]);
        sf_ui_direction_second[i].field.y = (int16_t)y;
#else
        link = sf_ui_list_add(sf_ui_window + 144, &sf_ui_direction_second[i]);
        record = &sf_ui_direction_second[i];
        record->field.link = link;
        record->field.y = (int16_t)y;
#endif
    }
}

/* SF1 unit: main_a_retail part 54 of 278 */
/* iDestroyDirectionSprites: retail 0x80040E7C, 136 bytes; prototype 0x80041218 (SIPHON.MAP). */
void iDestroyDirectionSprites(void)
{
    extern void * gInterfaceWindow;
    extern SfSpriteRecord44 * SfDirectionSprites;
    extern SfSpriteRecord44 * SfDirectionSpritesExtra;
    int32_t i;
    for (i = 0; i < 5; i++)
        EGSDisplayDeleteSprite((void *)(gInterfaceWindow), (void *)(&SfDirectionSprites[i]));
    for (i = 0; i < 8; i++)
        EGSDisplayDeleteSprite((void *)(gInterfaceWindow), (void *)(&SfDirectionSpritesExtra[i]));
    SpriteDisposeTemporary(SfDirectionSprites);
    SfDirectionSprites = 0;
}


/* SF1 unit: demo_map_matches part 91 of 270 */
/* 0x80040FDC: InterfaceInitLinePolys (authored name; counterpart unnamed in both MAPs). Initialises `count` 24-byte flat line primitives: builds each with EGSDisplayBuildLineF in the colour tagged 0x40, sets or clears the semi-transparency bit from `semi`, and adds primitives whose tag word is still zero to the interface window's display list; returns the array. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
uint8_t *InterfaceInitLinePolys(uint8_t *lines, int32_t count, uint32_t color, int32_t semi)
{
    typedef struct SfLineSlot { uint32_t tag; uint8_t pad4[11]; uint8_t flags; uint8_t pad16[8]; } SfLineSlot;
    extern int32_t EGSDisplayBuildLineF(uint32_t a1, int32_t a2, int32_t a3, int32_t a4);
    extern void *gInterfaceWindow;
    SfLineSlot *line;
    int32_t i;

    line = (SfLineSlot *)lines;
    color = (color & 0xFFFFFF) | 0x40000000;
    for (i = 0; i < count; i++, line++) {
        EGSDisplayBuildLineF((uint32_t)line, color, 0x4000400, 0x4000400);
        if (semi)
            line->flags |= 2;
        else
            line->flags &= ~2;
        if (line->tag == 0)
            EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, (uint32_t *)line);
    }
    return lines;
}
#endif


/* SF1 unit: demo_map_matches part 179 of 270 */
/* 0x8004308C: InterfaceModeMenuAnimate (prototype counterpart func_80043B04 (interface menu code), unnamed in both MAPs). Menu sweep and tick lines for interface mode 4. With the level word (gMultiTextures[77]) negative it returns early while any of the six cursor lines is linked; without the sweep quads it unlinks all 36 cursor lines once and returns. Otherwise it steps the level through InterfaceStepAnimLevel and rescales the old and new level to sweep (30/12), tick (26/12) and mark (2x) positions. Clamped levels build the reset cursor lines or return early. The active path links and colours the sweep quads with their edge lines, a highlighted leading quad and edges, the per-range cursor lines through a fall-through switch on the new sweep position, the horizontal progress line and the tick, rule and mark lines; the inactive path unlinks the same sets in reverse and repositions the remaining cursor lines. Calls InterfaceRadarUpdate when the radar frame is linked. Returns 1, or the early-exit results above. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t InterfaceModeMenuAnimate(uint8_t active)
{
    typedef struct SfMnLine { uint32_t tag; int32_t depth; uint32_t w8; union { uint32_t w; uint8_t c[4]; } color; int32_t xy0; int32_t xy1; } SfMnLine;
    typedef struct SfMnQuad { uint32_t tag; int32_t depth; uint32_t w8; union { uint32_t w; uint8_t c[4]; } color; int32_t xy[4]; uint32_t w32; } SfMnQuad;
    extern long gMultiTextures[];
    extern SfMnLine sfMnCursor[] __asm__("SfTargetCursorPolys");
    extern uint32_t SfRadarFramePolys[];
    extern SfMnQuad *SfMenuSweepPolys;
    extern SfMnLine *SfMenuSweepLines;
    extern const int32_t SfMenuSweepQuads[];
    extern int32_t SfInterfaceMode;
    extern void *gInterfaceWindow;
    extern uint8_t InterfaceStepAnimLevel(uint8_t up, long *value);
    extern void InterfaceRadarUpdate(void);
    extern int32_t sfMnAdd(void *win, void *prim) __asm__("EGSDisplayAddPoly");
    extern int32_t sfMnDelete(void *win, void *prim) __asm__("EGSDisplayDeletePoly");
    extern void sfMnLineF(SfMnLine *l, int32_t color, int32_t xy0, int32_t xy1) __asm__("EGSDisplayBuildLineF");
    extern void sfMnQuadF(SfMnQuad *q, int32_t color, int32_t xy0, int32_t xy1, int32_t xy2, int32_t xy3) __asm__("EGSDisplayBuildPoly4F");
    auto inline void sfMnHide(SfMnLine *l)
    {
        if (l->tag != 0) {
            sfMnDelete(gInterfaceWindow, l);
        }
    }
#define SF_MN_XY(x, y) (((x) & 0xFFFF) | ((y) << 16))
    long *level;
    int32_t lvl;
    int32_t i;
    int32_t k;
    int32_t from;
    int32_t to;
    int32_t tick0;
    int32_t tick1;
    int32_t rule0;
    int32_t rule1;
    int32_t mark0;
    int32_t mark1;

    if (gMultiTextures[77] < 0) {
        SfMnLine *l;

        for (k = 0, l = sfMnCursor; k < 6; k++, l++) {
            if (l->tag != 0) {
                return SfInterfaceMode == 4;
            }
        }
    }
    if (SfMenuSweepPolys == 0) {
        if (gMultiTextures[77] != -1) {
            SfMnLine *l;

            gMultiTextures[77] = -1;
            for (k = 0, l = sfMnCursor; k < 36; k++, l++) {
                if (l->tag != 0) {
                    sfMnDelete(gInterfaceWindow, l);
                }
            }
        }
        return active;
    }
    level = &gMultiTextures[77];
    lvl = *level;
    if (!InterfaceStepAnimLevel(active, level)) {
        return 0;
    }
    from = lvl * 30 / 12;
    tick0 = lvl * 26 / 12;
    rule0 = tick0;
#if defined(SF_VERSION_NTSC_J)
    mark0 = lvl; /* Japan draws half as many marks */
#else
    mark0 = lvl * 2;
#endif
    lvl = *level;
    to = lvl * 30 / 12;
    tick1 = lvl * 26 / 12;
    rule1 = tick1;
#if defined(SF_VERSION_NTSC_J)
    mark1 = lvl;
#else
    mark1 = lvl * 2;
#endif
    if (lvl <= 0) {
        if (active) {
            SfMnLine *l = sfMnCursor;

            sfMnLineF(l, 0xF060F0, 0x04000400, 0x04000400);
            for (k = 1, l++; k < 36; k++, l++) {
                sfMnLineF(l, 0xB4645A, 0x04000400, 0x04000400);
            }
            if (sfMnCursor[0].tag == 0) {
                sfMnAdd(gInterfaceWindow, &sfMnCursor[0]);
            }
            return active;
        }
        if (lvl < 0) {
            return 0;
        }
    } else if (lvl >= 12 && (!active || lvl >= 13)) {
        return !active;
    }
    if (SfRadarFramePolys[0] != 0) {
        InterfaceRadarUpdate();
    }

    if (active) {
        int32_t j;
        int32_t y;
        int32_t a;
        int32_t b;
        const int32_t *v;
        SfMnQuad *quad;
        SfMnLine *line;

        v = &SfMenuSweepQuads[from * 2];
        quad = &SfMenuSweepPolys[from];
        line = &SfMenuSweepLines[from * 2];
        if (SfMenuSweepPolys[30].tag == 0) {
            sfMnAdd(gInterfaceWindow, &SfMenuSweepPolys[30]);
            SfMenuSweepPolys[30].color.w = 0x28B46450;
            SfMenuSweepPolys[30].color.c[3] |= 2;
        }
        for (j = from; j < to; v += 2, j++) {
            sfMnQuadF(quad, 0xA0463C, v[0], v[1], v[2], v[3]);
            quad->color.c[3] |= 2;
            quad->depth = 6;
            if (quad->tag == 0) {
                sfMnAdd(gInterfaceWindow, quad);
            }
            quad++;
            if (j != 14) {
                sfMnLineF(line, 0xB4645A, v[0], v[2]);
                line->depth = 5;
                if (line->tag == 0) {
                    sfMnAdd(gInterfaceWindow, line);
                }
            }
            line++;
            if (j != 16) {
                sfMnLineF(line, 0xB4645A, v[1], v[3]);
                line->depth = 5;
                if (line->tag == 0) {
                    sfMnAdd(gInterfaceWindow, line);
                }
            }
            line++;
        }
        if (to < 30) {
            sfMnQuadF(quad, 0xFFB478, v[0], v[1], v[2], v[3]);
            quad->depth = 6;
            sfMnAdd(gInterfaceWindow, quad);
            sfMnLineF(line, 0xFFB478, v[1], v[3]);
            line->depth = 5;
            sfMnAdd(gInterfaceWindow, line);
            line++;
            sfMnLineF(line, 0xFFB478, v[1], v[3]);
            line->depth = 5;
            sfMnAdd(gInterfaceWindow, line);
        }
        switch (to) {
        case 26: case 27: case 28: case 29: case 30:
            if (sfMnCursor[1].tag == 0) {
                sfMnAdd(gInterfaceWindow, &sfMnCursor[1]);
            }
            sfMnCursor[1].xy0 = SF_MN_XY(115, 4);
            sfMnCursor[1].xy1 = SF_MN_XY(-((to - 26) * 56) / 4 + 115, 4);
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
            if (sfMnCursor[3].tag == 0) {
                sfMnAdd(gInterfaceWindow, &sfMnCursor[3]);
            }
            sfMnCursor[3].xy0 = SF_MN_XY(-54, 98);
            sfMnCursor[3].xy1 = SF_MN_XY((to - 10) * -115 / 20 - 54, 98);
        case 8: case 9:
            if (sfMnCursor[4].tag == 0) {
                sfMnAdd(gInterfaceWindow, &sfMnCursor[4]);
            }
            sfMnCursor[4].xy0 = SF_MN_XY(-169, 90);
            sfMnCursor[4].xy1 = SF_MN_XY(-169, (to - 8) * 8 / 22 + 90);
        case 6: case 7:
            if (sfMnCursor[5].tag == 0) {
                sfMnAdd(gInterfaceWindow, &sfMnCursor[5]);
            }
            sfMnCursor[5].xy0 = SF_MN_XY(-169, 51);
            sfMnCursor[5].xy1 = SF_MN_XY(-169, -((to - 6) * 81) / 24 + 51);
            break;
        }
        if (sfMnCursor[2].tag == 0) {
            sfMnAdd(gInterfaceWindow, &sfMnCursor[2]);
        }
        sfMnCursor[2].xy0 = SF_MN_XY(35, -94);
        sfMnCursor[2].xy1 = SF_MN_XY(to * 78 / 30 + 35, -94);

        for (j = tick0, line = &SfMenuSweepLines[60 + tick0]; j <= tick1; line++, j++) {
            y = j < 18 ? j * 10 - 89 : -10 - (j - 18) * 10;
            if (j == 0) {
                b = 31;
            } else if (j < 18) {
                b = 34;
            } else {
                b = j == 18 ? 154 : 156;
            }
            a = -156;
            if (j >= 7) {
                if (j == 7) {
                    a = -151;
                } else {
                    a = -147;
                    if (j >= 18) {
                        if (j == 18) {
                            a = 43;
                        } else {
                            a = 43;
                            if (j < 25) {
                                a = 42;
                            }
                        }
                    }
                }
            }
            if (j == tick1) {
                if (tick1 < 26) {
                    sfMnLineF(line, 0xF0B478, SF_MN_XY(a, y), SF_MN_XY(b, y));
                    line->depth = 5;
                    sfMnAdd(gInterfaceWindow, line);
                }
            } else {
                sfMnLineF(line, 0x8C3C46, SF_MN_XY(a, y), SF_MN_XY(b, y));
                line->color.c[3] |= 2;
                line->depth = 5;
                if (line->tag == 0) {
                    sfMnAdd(gInterfaceWindow, line);
                }
            }
        }
        for (j = rule0, line = &SfMenuSweepLines[86 + rule0]; j <= rule1; line++, j++) {
            y = j < 16 ? j * 12 - 151 : (j - 16) * 12 + 44;
            if (j == 0) {
                a = -20;
            } else {
                a = 88;
                if (j >= 15) {
                    a = 86;
                    if (j != 15) {
                        if (j == 16) {
                            a = -10;
                        } else {
                            a = -9;
                            if (j < 25) {
                                a = -5;
                            }
                        }
                    }
                }
            }
            if (j == 0) {
                b = -94;
            } else {
                b = -95;
                if (j >= 15) {
                    b = -91;
                    if (j != 15) {
                        if (j == 16) {
                            b = -82;
                        } else {
                            b = -84;
                            if (j < 25) {
                                b = -85;
                            }
                        }
                    }
                }
            }
            if (j == rule1) {
                if (rule1 < 26) {
                    uint16_t x = y;

                    sfMnLineF(line, 0xF0B478, SF_MN_XY(x, a), SF_MN_XY(x, b));
                    line->depth = 5;
                    sfMnAdd(gInterfaceWindow, line);
                }
            } else {
                uint16_t x = y;

                sfMnLineF(line, 0x8C3C46, SF_MN_XY(x, a), SF_MN_XY(x, b));
                line->color.c[3] |= 2;
                line->depth = 5;
                if (line->tag == 0) {
                    sfMnAdd(gInterfaceWindow, line);
                }
            }
        }
        line = &SfMenuSweepLines[112];
        for (j = mark0; j < mark1; j++) {
            sfMnAdd(gInterfaceWindow, &line[j]);
        }
        if (j < 12) {
            sfMnCursor[0].xy0 = line[j].xy0;
            sfMnCursor[0].xy1 = line[j].xy1;
        } else {
            sfMnDelete(gInterfaceWindow, &sfMnCursor[0]);
        }
        return 1;
    }

    {
    SfMnQuad *quad;
    SfMnLine *line;

    quad = &SfMenuSweepPolys[to];
    line = &SfMenuSweepLines[to * 2];
    if (SfMenuSweepPolys[30].tag != 0) {
        sfMnDelete(gInterfaceWindow, &SfMenuSweepPolys[30]);
    }
    for (i = to; i < from; i++, quad++) {
        if (quad->tag != 0) {
            sfMnDelete(gInterfaceWindow, quad);
        }
        if (line->tag != 0) {
            sfMnDelete(gInterfaceWindow, line);
        }
        line++;
        if (line->tag != 0) {
            sfMnDelete(gInterfaceWindow, line);
        }
        line++;
    }
    switch (to) {
    case 26: case 27: case 28: case 29: case 30:
        i = -((to - 26) * 56) / 4;
        sfMnCursor[1].xy0 = SF_MN_XY(115, 4);
        sfMnCursor[1].xy1 = SF_MN_XY(i + 115, 4);
        goto tail3;
    case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 17:
    case 18: case 19: case 20: case 21: case 22: case 23: case 24: case 25:
        if (sfMnCursor[1].tag != 0) {
            sfMnDelete(gInterfaceWindow, &sfMnCursor[1]);
        }
    tail3:
        i = (to - 10) * -115 / 20;
        sfMnCursor[3].xy0 = SF_MN_XY(-54, 98);
        sfMnCursor[3].xy1 = SF_MN_XY(i - 54, 98);
    case 8: case 9:
        i = (to - 8) * 8 / 22;
        sfMnCursor[4].xy0 = SF_MN_XY(-169, 90);
        sfMnCursor[4].xy1 = SF_MN_XY(-169, i + 90);
    case 6: case 7:
        i = -((to - 6) * 81) / 24;
        sfMnCursor[5].xy0 = SF_MN_XY(-169, 51);
        sfMnCursor[5].xy1 = SF_MN_XY(-169, i + 51);
        break;
    default:
        line = &sfMnCursor[3];
        sfMnHide(line);
        sfMnHide(&line[1]);
        sfMnHide(&line[2]);
        break;
    }
    i = to * 78 / 30;
    if (i <= 0) {
        if (sfMnCursor[2].tag != 0) {
            sfMnDelete(gInterfaceWindow, &sfMnCursor[2]);
        }
    } else {
        sfMnCursor[2].xy0 = SF_MN_XY(35, -94);
        sfMnCursor[2].xy1 = SF_MN_XY(i + 35, -94);
    }
    for (i = tick1, line = &SfMenuSweepLines[60 + tick1]; i < tick0; i++, line++) {
        sfMnDelete(gInterfaceWindow, line);
    }
    for (i = rule1, line = &SfMenuSweepLines[86 + rule1]; i < rule0; i++, line++) {
        sfMnDelete(gInterfaceWindow, line);
    }
    line = &SfMenuSweepLines[112];
    for (i = mark1; i < mark0; i++) {
        sfMnDelete(gInterfaceWindow, &line[i]);
    }
    if (sfMnCursor[0].tag != 0) {
        sfMnDelete(gInterfaceWindow, &sfMnCursor[0]);
    }
    return 1;
    }
#undef SF_MN_XY
}
#endif


/* SF1 unit: demo_map_matches part 176 of 270 */
/* 0x80044008: InterfaceModeInfraredAnimate (prototype counterpart func_80044AC0 (interface.c), unnamed in both MAPs). Sniffer/infrared targeting overlay step: returns whether the interface mode is 5 when the zoom level (gMultiTextures word 78) is negative and the cursor lines are already linked; otherwise steps the level through InterfaceStepAnimLevel and, on change, opens or closes the spare text window (three strings from SfSnifferSpareStrings), switches infrared, radar colours and the cue song when entering level 0 or leaving below it, adding or removing the 28 cursor lines, then lays out the cross-hair, bracket and corner lines in SfTargetCursorPolys for the new level; returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
uint8_t InterfaceModeInfraredAnimate(uint8_t active)
{
    typedef struct SfCursorLine { uint32_t tag; uint32_t w4; uint32_t w8; uint32_t w12; uint32_t xy0; uint32_t xy1; } SfCursorLine;
    extern long gMultiTextures[];
    extern SfCursorLine SfTargetCursorPolys[];
    extern char *SfSnifferSpareStrings[];
    extern uint8_t gSpareTextWindow;
    extern int32_t SfInterfaceMode;
    extern void *gInterfaceWindow;
    extern SfInfraredPacket **sfIfCamera __asm__("gCamera");
    extern uint8_t InterfaceStepAnimLevel(uint8_t up, long *value);
    extern void SysPlaySong(int32_t song, int32_t channel, int32_t first, int32_t second);
    extern void TextRemoveWindowNow(uint8_t index);
    extern uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags);
    extern void InterfaceRadarSetColors(uint32_t a, uint32_t b, uint32_t c);
    extern int32_t EGSDisplayBuildLineF(uint32_t a1, int32_t a2, int32_t a3, int32_t a4);
#define SF_MIN(a, b) ((a) < (b) ? (a) : (b))
#define XY(x, y) (((x) & 0xFFFF) | ((y) << 16))
    long *level;
    int32_t lvl, i, y, x, bx, by, by2, ox, oy, ix, iy;
    inline int32_t sfMax(int32_t a, int32_t b) { return a < b ? b : a; }

    if (gMultiTextures[78] < 0 && SfTargetCursorPolys[0].tag != 0) {
        return SfInterfaceMode == 5;
    }
    level = &gMultiTextures[78];
    if (!InterfaceStepAnimLevel(active, level)) {
        return 0;
    }
    lvl = *level;
    if (!active) {
        if (gSpareTextWindow != 0xFF) {
            SysPlaySong(2, 36, 0, 0);
            TextRemoveWindowNow(gSpareTextWindow);
            gSpareTextWindow = 0xFF;
        }
    } else if (lvl >= 9 && gSpareTextWindow == 0xFF) {
        gSpareTextWindow = TextAddWindow(-132, 36, 100, 100);
        TextSetWindowMini(gSpareTextWindow, 1);
        TextSetWindowColor(gSpareTextWindow, 0x7F, 0x52, 0x27);
        TextSetWindowJustification(gSpareTextWindow, 1);
        TextAddString(gSpareTextWindow, SfSnifferSpareStrings[0], 45, 0);
        TextAddString(gSpareTextWindow, SfSnifferSpareStrings[1], 45, 0);
        TextAddString(gSpareTextWindow, SfSnifferSpareStrings[2], 30, 0);
    }
    if (lvl == 0 && active) {
        EGSDisplayInfraredOn(*sfIfCamera, 1);
        InterfaceRadarSetColors(0x1E5080, 0x4DAEFF, 0x20D0D0);
        SysPlaySong(2, 35, 0, 0);
        for (i = 0; i < 28; i++) {
            EGSDisplayBuildLineF((uint32_t)&SfTargetCursorPolys[i], 0x4DAEFF, 0, 0);
            EGSDisplayAddPoly((SfDisplayView *)gInterfaceWindow, (uint32_t *)&SfTargetCursorPolys[i]);
        }
#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
        SfTargetCursorPolys[0].xy0 = XY(0, 128);
        SfTargetCursorPolys[1].xy0 = XY(0, -128);
#else
        SfTargetCursorPolys[0].xy0 = XY(0, 120);
        SfTargetCursorPolys[1].xy0 = XY(0, -120);
#endif
        SfTargetCursorPolys[6].xy0 = XY(192, 0);
        SfTargetCursorPolys[7].xy0 = XY(-192, 0);
    } else if (lvl < 0 && !active) {
        EGSDisplayInfraredOff(*sfIfCamera);
        InterfaceRadarSetColors(0x503028, 0xE77E6B, 0xD0D0D0);
        for (i = 0; i < 28; i++) {
            EGSDisplayDeletePoly((SfDisplayView *)gInterfaceWindow, (uint32_t *)&SfTargetCursorPolys[i]);
        }
    }

#if defined(SF_VERSION_PAL_I) || defined(SF_VERSION_PAL_E) || defined(SF_VERSION_PAL_F) || defined(SF_VERSION_PAL_G) || defined(SF_VERSION_PAL_S)
    y = 128 - lvl * 128 / 12 < 26 ? 26 : 128 - lvl * 128 / 12; /* PAL: 256-line screen */
#else
    y = sfMax(120 - lvl * 10, 26);
#endif
    SfTargetCursorPolys[0].xy1 = XY(0, y);
    SfTargetCursorPolys[1].xy1 = XY(0, -y);
    SfTargetCursorPolys[2].xy0 = XY(-42, y);
    SfTargetCursorPolys[2].xy1 = XY(42, y);
    SfTargetCursorPolys[3].xy0 = XY(-42, -y);
    SfTargetCursorPolys[3].xy1 = XY(42, -y);
    SfTargetCursorPolys[4].xy0 = XY(-42, y);
    SfTargetCursorPolys[4].xy1 = XY(-42, y + 8);
    SfTargetCursorPolys[5].xy0 = XY(-42, y + 8);
    SfTargetCursorPolys[5].xy1 = XY(-32, y + 8);

    x = sfMax(192 - lvl * 16, 36);
    SfTargetCursorPolys[6].xy1 = XY(x, 0);
    SfTargetCursorPolys[7].xy1 = XY(-x, 0);
    SfTargetCursorPolys[8].xy0 = XY(x, 10);
    SfTargetCursorPolys[8].xy1 = XY(x, -10);
    SfTargetCursorPolys[9].xy0 = XY(-x, 10);
    SfTargetCursorPolys[9].xy1 = XY(-x, -10);

    bx = lvl * 58 / 12 - 29;
    if (bx < 0) {
        bx = 0;
    }
    by = lvl * 40 / 12 - 20;
    if (by < 0) {
        by = 0;
    }
    by2 = by - 7;
    if (bx != 0 || by != 0) {
        SfTargetCursorPolys[10].xy0 = XY(-bx, -by2);
        SfTargetCursorPolys[10].xy1 = SfTargetCursorPolys[11].xy0 = XY(-bx, -by);
        SfTargetCursorPolys[11].xy1 = SfTargetCursorPolys[12].xy0 = XY(bx, -by);
        SfTargetCursorPolys[12].xy1 = SfTargetCursorPolys[13].xy0 = XY(bx, by);
        SfTargetCursorPolys[13].xy1 = SfTargetCursorPolys[14].xy0 = XY(-bx, by);
        SfTargetCursorPolys[14].xy1 = XY(-bx, by2);
        SfTargetCursorPolys[15].xy0 = XY(bx, -by2);
        SfTargetCursorPolys[15].xy1 = SfTargetCursorPolys[16].xy0 = XY(bx, -by);
        SfTargetCursorPolys[16].xy1 = SfTargetCursorPolys[17].xy0 = XY(-bx, -by);
        SfTargetCursorPolys[17].xy1 = SfTargetCursorPolys[18].xy0 = XY(-bx, by);
        SfTargetCursorPolys[18].xy1 = SfTargetCursorPolys[19].xy0 = XY(bx, by);
        SfTargetCursorPolys[19].xy1 = XY(bx, by2);
    } else {
        SfTargetCursorPolys[10].xy0 = SfTargetCursorPolys[10].xy1 = SfTargetCursorPolys[11].xy0 =
        SfTargetCursorPolys[11].xy1 = SfTargetCursorPolys[12].xy0 = SfTargetCursorPolys[12].xy1 =
        SfTargetCursorPolys[13].xy0 = SfTargetCursorPolys[13].xy1 = SfTargetCursorPolys[14].xy0 =
        SfTargetCursorPolys[14].xy1 = SfTargetCursorPolys[15].xy0 = SfTargetCursorPolys[15].xy1 =
        SfTargetCursorPolys[16].xy0 = SfTargetCursorPolys[16].xy1 = SfTargetCursorPolys[17].xy0 =
        SfTargetCursorPolys[17].xy1 = SfTargetCursorPolys[18].xy0 = SfTargetCursorPolys[18].xy1 =
        SfTargetCursorPolys[19].xy0 = SfTargetCursorPolys[19].xy1 = 0x04000400;
    }

    ox = lvl * 11;
    oy = lvl * 41 / 12;
    ix = ox - SF_MIN(lvl * 32 / 12, 16);
    if (ox - SF_MIN(lvl * 32 / 12, 16) < 0) {
        ix = 0;
    }
    iy = oy - SF_MIN(lvl * 16 / 12, 8);
    if (oy - SF_MIN(lvl * 16 / 12, 8) < 0) {
        iy = 0;
    }
    SfTargetCursorPolys[20].xy0 = SfTargetCursorPolys[21].xy0 = XY(-ox, -oy);
    SfTargetCursorPolys[20].xy1 = XY(-ox, -iy);
    SfTargetCursorPolys[21].xy1 = XY(-ix, -oy);
    SfTargetCursorPolys[22].xy0 = SfTargetCursorPolys[23].xy0 = XY(ox, -oy);
    SfTargetCursorPolys[22].xy1 = XY(ox, -iy);
    SfTargetCursorPolys[23].xy1 = XY(ix, -oy);
    SfTargetCursorPolys[24].xy0 = SfTargetCursorPolys[25].xy0 = XY(ox, oy);
    SfTargetCursorPolys[24].xy1 = XY(ox, iy);
    SfTargetCursorPolys[25].xy1 = XY(ix, oy);
    SfTargetCursorPolys[26].xy0 = SfTargetCursorPolys[27].xy0 = XY(-ox, oy);
    SfTargetCursorPolys[26].xy1 = XY(-ox, iy);
    SfTargetCursorPolys[27].xy1 = XY(-ix, oy);
    return 1;
#undef XY
#undef SF_MIN
}
#endif


/* SF1 unit: demo_map_matches part 67 of 270 */
/* 0x80044780: sub_80044780 (authored name; counterpart unnamed in both MAPs). Steps gMultiTextures word 79 (0x8010C37C, inside the demo-MAP gMultiTextures span) up or down through InterfaceStepAnimLevel and, when it changed, forwards the new value to the overlay entry at 0x8014E1B8; returns its byte result, or 0 when nothing changed. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
uint8_t sub_80044780(uint8_t up)
{
    extern long gMultiTextures[];
    extern uint8_t InterfaceStepAnimLevel(uint8_t up, long *value);
    extern uint8_t SfOvlEntry_8014E1B8(uint8_t up, long value);

    if (!InterfaceStepAnimLevel(up, &gMultiTextures[79])) {
        return 0;
    }
    return SfOvlEntry_8014E1B8(up, gMultiTextures[79]);
}
#endif

/* 0x800447E4: sub_800447E4 (authored name; counterpart unnamed in both MAPs). Same step-and-forward helper as sub_80044780 for gMultiTextures word 80 (0x8010C380) and the overlay entry at 0x80146DE8. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
uint8_t sub_800447E4(uint8_t up)
{
    extern long gMultiTextures[];
    extern uint8_t InterfaceStepAnimLevel(uint8_t up, long *value);
    extern uint8_t SfOvlEntry_80146DE8(uint8_t up, long value);

    if (!InterfaceStepAnimLevel(up, &gMultiTextures[80])) {
        return 0;
    }
    return SfOvlEntry_80146DE8(up, gMultiTextures[80]);
}
#endif


/* SF1 unit: main_a_retail part 266 of 278 */
/* InterfaceSetMode: retail 0x80044848, 40 bytes; prototype 0x8004545C (SIPHON.MAP). */
int32_t InterfaceSetMode(int32_t mode)
{
    extern int32_t SfInterfaceMode;
    extern uint8_t SfInterfaceAnimating;
    extern int32_t gInterfaceCurrentMode[1];
    int32_t previous = SfInterfaceMode;
    if (mode != previous) {
        SfInterfaceAnimating = 1;
        SfInterfaceMode = mode;
        gInterfaceCurrentMode[0] = 9;
        return previous;
    }
    return mode;
}


/* SF1 unit: claude_main_r1 part 23 of 29 */
/* 0x80044900: InterfaceAddRandomSnifferText (retail inventory name). When the spare text window is open and the random tick matches gSystemTick, adds one of four random strings from the table at 0x8010DE90 for 20 ticks. Match-main round 2, reconstructed from the US retail executable. */
void InterfaceAddRandomSnifferText(void)
{
    extern uint8_t gSpareTextWindow;
    extern int32_t gSystemTick;
    extern char *SfData_8010DE90[];
    extern uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags);
    extern int32_t rand(void);
    int32_t r = rand();

    if (gSpareTextWindow != 255 && (r & 0x3F) == (gSystemTick & 0x3F))
        TextAddString(gSpareTextWindow, SfData_8010DE90[(r >> 8) & 3], 20, 0);
}


/* SF1 unit: counterpart_matches part 54 of 128 */
/* 0x80044968: InterfaceSetSniperDoodads (prototype and demo MAP name). Positions the
   sniper-scope direction sprites from the view angle and pitch, updates
   the zoom bars in scope mode 3, and shows the target-lock, hit-part
   and zoom-factor text strings. */
void InterfaceSetSniperDoodads(int32_t angle, int32_t pitch, int32_t zoom)
{
    typedef struct SfIsdSprite { uint32_t pad_00; int16_t x, y; uint8_t pad_08[36]; } SfIsdSprite;
    typedef struct SfIsdBar { uint8_t pad_00[12]; uint32_t color; uint8_t pad_10[20]; } SfIsdBar;
    typedef struct SfIsdInfo { uint8_t pad_00[52]; uint8_t *runtime; uint8_t pad_38[20]; } SfIsdInfo;
#ifdef SF_PS1_MATCHING
    typedef struct SfIsdView { int16_t x, y; uint16_t width; int16_t height; } SfIsdView;
    extern SfIsdView sfIsdView __asm__("sf_ui_direction_view");
    extern SfIsdSprite *sfIsdFirst __asm__("sf_ui_direction_first");
    extern SfIsdSprite *sfIsdSecond __asm__("sf_ui_direction_second");
    extern SfIsdBar SfSniperZoomBars[8];
    extern int16_t sfIsdGobjHit[] __asm__("gSniperGobjHit");
    extern int32_t sfIsdBonesHit[] __asm__("gSniperBonesHit");
    extern SfIsdInfo *sfIsdInfo[] __asm__("gameObjectsInfo");
    extern uint32_t sfIsdTick[] __asm__("gSystemTick");
    extern char *sfIsdLockMsg[] __asm__("gTargetLockMsg");
    extern char *sfIsdHeadMsg[] __asm__("gHeadMsg");
    extern char *sfIsdWeaponMsg[] __asm__("gWeaponMsg");
    extern char *sfIsdHandMsg[] __asm__("gHandMsg");
    extern char *sfIsdBodyMsg[] __asm__("gBodyMsg");
    extern char *sfIsdLimbMsg[] __asm__("gLimbMsg");
    extern char *sfIsdTargetFmt[] __asm__("gTargetFmt");
    extern char *sfIsdZoomFmt[] __asm__("gZoomFmt");
#define SF_ISD_WIDTH sfIsdView.width
#define SF_ISD_HEIGHT sfIsdView.height
#define SF_ISD_FIRST sfIsdFirst
#define SF_ISD_SECOND sfIsdSecond
#define SF_ISD_BARS SfSniperZoomBars
#define SF_ISD_GOBJ sfIsdGobjHit[0]
#define SF_ISD_BONES sfIsdBonesHit[0]
#define SF_ISD_INFO sfIsdInfo[0]
#define SF_ISD_TICK sfIsdTick[0]
#define SF_ISD_LOCK_MSG sfIsdLockMsg[0]
#define SF_ISD_HEAD_MSG sfIsdHeadMsg[0]
#define SF_ISD_WEAPON_MSG sfIsdWeaponMsg[0]
#define SF_ISD_HAND_MSG sfIsdHandMsg[0]
#define SF_ISD_BODY_MSG sfIsdBodyMsg[0]
#define SF_ISD_LIMB_MSG sfIsdLimbMsg[0]
#define SF_ISD_TARGET_FMT sfIsdTargetFmt[0]
#define SF_ISD_ZOOM_FMT sfIsdZoomFmt[0]
#else
    extern uint32_t SfSniperZoomBars[];
    extern int16_t gSniperGobjHit;
    extern int32_t gSniperBonesHit;
    extern SfLevelObjectRecord76 *gameObjectsInfo;
    extern uint32_t gSystemTick[];
    extern char *gTargetLockMsg;
    extern char *gHeadMsg;
    extern char *gWeaponMsg;
    extern char *gHandMsg;
    extern char *gBodyMsg;
    extern char *gLimbMsg;
    extern char *gTargetFmt;
    extern char *gZoomFmt;
#define SF_ISD_WIDTH ((uint16_t)sf_ui_direction_view.width)
#define SF_ISD_HEIGHT sf_ui_direction_view.height
#define SF_ISD_FIRST ((SfIsdSprite *)(void *)sf_ui_direction_first)
#define SF_ISD_SECOND ((SfIsdSprite *)(void *)sf_ui_direction_second)
#define SF_ISD_BARS ((SfIsdBar *)(void *)SfSniperZoomBars)
#define SF_ISD_GOBJ gSniperGobjHit
#define SF_ISD_BONES gSniperBonesHit
#define SF_ISD_INFO ((SfIsdInfo *)(void *)gameObjectsInfo)
#define SF_ISD_TICK gSystemTick[0]
#define SF_ISD_LOCK_MSG gTargetLockMsg
#define SF_ISD_HEAD_MSG gHeadMsg
#define SF_ISD_WEAPON_MSG gWeaponMsg
#define SF_ISD_HAND_MSG gHandMsg
#define SF_ISD_BODY_MSG gBodyMsg
#define SF_ISD_LIMB_MSG gLimbMsg
#define SF_ISD_TARGET_FMT gTargetFmt
#define SF_ISD_ZOOM_FMT gZoomFmt
#endif
    extern int32_t SfInterfaceMode;
    extern int32_t SfSniperLockTick;
    extern uint16_t SfSniperTextId;
    extern uint16_t SfSniperZoom;
    extern uint8_t SfSniperZoomShown;
    extern uint8_t SfSniperLastPart;
    extern uint8_t gSpareTextWindow;
    extern uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags);
    extern int32_t TextIsStringShowing(uint16_t id);
    extern void TextRemoveString(int32_t id);
#ifdef SF_PS1_MATCHING
    extern int sprintf(char *buf, const char *fmt, ...);
#define SF_ISD_SPRINTF(out, format, a) sprintf(out, format, a)
#else
    extern int sf_host_sprintf6(char *out, const char *format, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
#define SF_ISD_SPRINTF(out, format, a) sf_host_sprintf6(out, format, (uint32_t)(uintptr_t)(a), 0, 0, 0)
#endif
    char buf[16];
    int32_t hi, lo, h, step, mid, n, i, y;
    char *msg;
    SfIsdSprite *sp;

    switch (SfInterfaceMode) {
    case 2:
        h = SF_ISD_HEIGHT;
        hi = (int16_t)SF_ISD_WIDTH / 2;
        lo = -(int16_t)SF_ISD_WIDTH / 2;
        break;
    case 3:
        hi = 0;
        lo = -140;
        h = 100;
        break;
    default:
        return;
    }
    step = (hi - lo) * 3 / 10;
    angle *= 60;
    mid = (hi + lo) / 2;
    angle /= 1024;
    angle = -angle;
    sp = SF_ISD_FIRST;
    if (sp != 0) {
        for (i = 0; i < 5; i++) {
            y = i * 30 - 60;
            n = y + angle;
            if (n <= h / 2 && n >= -h / 2) {
                sp[i].y = n;
            } else {
                sp[i].y = -256;
            }
        }
    }
    {
        int32_t t = pitch * 8;
        pitch = t * step;
    }
    pitch /= 4096;
    pitch = -pitch;
    sp = SF_ISD_SECOND;
    for (i = 0; i < 8; i++) {
        n = pitch + i * step + mid;
        if (n > hi) {
            n -= step * 8;
            pitch -= step * 8;
            if (n > hi) {
                sp[i].x = -256;
                continue;
            }
        }
        if (n >= lo) {
            sp[i].x = n;
        } else {
            sp[i].x = -256;
        }
    }
    if (SfInterfaceMode == 3) {
        h = (zoom - 215) * 8;
        h /= 612;
        h = 8 - h;
        for (i = 0; i < 8; i++) {
            SfIsdBar *bar = &SF_ISD_BARS[i];
            if (i < h) {
                bar->color = 0x2840FF40;
            } else {
                bar->color = 0x28106010;
            }
        }
        return;
    }
    if (SF_ISD_GOBJ >= 0 && SF_ISD_INFO[SF_ISD_GOBJ].runtime[34] == 2) {
        if (SfSniperLockTick == -1) {
            SfSniperLockTick = SF_ISD_TICK + 10;
#if !defined(SF_VERSION_PAL_G) /* German has no target-lock message */
        } else if ((uint32_t)SfSniperLockTick == SF_ISD_TICK) {
            TextAddString(gSpareTextWindow, SF_ISD_LOCK_MSG, 60, 0);
#endif
        } else if (SF_ISD_TICK >= (uint32_t)(SfSniperLockTick + 10)) {
            msg = 0;
            if (SF_ISD_BONES & 1) {
                if (SfSniperLastPart != 1) {
                    msg = SF_ISD_HEAD_MSG;
                    SfSniperLastPart = 1;
                }
            } else if (SF_ISD_BONES & 0x8000) {
                if (SfSniperLastPart != 5) {
                    msg = SF_ISD_WEAPON_MSG;
                    SfSniperLastPart = 5;
                }
            } else if (SF_ISD_BONES & 0x104) {
                if (SfSniperLastPart != 3) {
                    msg = SF_ISD_HAND_MSG;
                    SfSniperLastPart = 3;
                }
            } else if (SF_ISD_BONES & 0x6000) {
                if (SfSniperLastPart != 2) {
                    msg = SF_ISD_BODY_MSG;
                    SfSniperLastPart = 2;
                }
            } else if (SfSniperLastPart != 4) {
                msg = SF_ISD_LIMB_MSG;
                SfSniperLastPart = 4;
            }
            if (msg != 0) {
                SF_ISD_SPRINTF(buf, SF_ISD_TARGET_FMT, msg);
                if (TextIsStringShowing(SfSniperTextId)) {
                    TextRemoveString(SfSniperTextId);
                }
                SfSniperTextId = TextAddString(gSpareTextWindow, buf, -1, 0);
            }
            SfSniperLockTick = -2;
        }
    } else {
        if (TextIsStringShowing(SfSniperTextId)) {
            TextRemoveString(SfSniperTextId);
        }
        SfSniperTextId = 0xFFFF;
        SfSniperLockTick = -1;
        SfSniperLastPart = 0;
    }
    if (zoom == SfSniperZoom) {
        if (!SfSniperZoomShown) {
            SfSniperZoomShown = 1;
            h = 0xA6F99 / (zoom * zoom);
            SF_ISD_SPRINTF(buf, SF_ISD_ZOOM_FMT, h);
            TextAddString(gSpareTextWindow, buf, 50, 0);
        }
    } else {
        SfSniperZoom = zoom;
        SfSniperZoomShown = 0;
    }
#undef SF_TIS_TICK
#undef SF_TIS_RECORDS
}

/* SF1 unit: counterpart_matches part 96 of 128 */
/* 0x80044E68: iInterfaceDoSniffer (prototype and demo MAP name). Bomb sniffer HUD update: projects the bomb position to the screen and derives a lock distance when it is near the centre, clamps it around the current bracket half-width, shows the sniffer-lock text (with noise) while locked and flashes the bracket colour, removes the text otherwise, recolours all 18 bracket lines (inside SfTargetCursorPolys) when the colour changes and slides the two bracket halves and their end caps by the change. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
void iInterfaceDoSniffer(void)
{
    typedef struct SfSniffLine { uint8_t pad_0[12]; int32_t color; union { int32_t w; uint16_t h; } x0; uint16_t x1; uint8_t pad_16[2]; } SfSniffLine;
    extern SfTransformVector4 mBombPosition;
    extern uint16_t SfHalf_80115F8A;
    extern char *SfWord_80116370[];
    extern uint8_t gSpareTextWindow;
    extern uint16_t TextAddString(uint8_t window, char *text, int32_t time, int32_t flags);
    extern void TextRemoveString(int32_t id);
    extern void EGSDisplayTransformWorldPointToScreen(SfTransformVector4 *point, uint32_t camera, SfTransformVector4 *out);
#ifdef SF_PS1_MATCHING
    extern SfSniffLine sfSniffPolys[] __asm__("SfTargetCursorPolys");
    extern uint32_t *sfSniffCamera[] __asm__("gCamera");
    extern uint32_t sfSniffTick[] __asm__("gSystemTick");
#define SF_SNIFF_CAMERA (*sfSniffCamera[0])
#define SF_SNIFF_TICK sfSniffTick[0]
#else
    extern uint32_t SfTargetCursorPolys[];
    extern uint32_t gSystemTick[];
#define sfSniffPolys ((SfSniffLine *)(void *)SfTargetCursorPolys)
#define SF_SNIFF_CAMERA (*(uint32_t *)(void *)gCamera)
#define SF_SNIFF_TICK gSystemTick[0]
#endif
    SfTransformVector4 scr;
    int32_t color = 0x404DAEFF;
    int32_t dist;
    int32_t half;
    int32_t i;
    SfSniffLine *lines;

    if (mBombPosition.x != 0 || mBombPosition.y != 0 || mBombPosition.z != 0) {
        EGSDisplayTransformWorldPointToScreen(&mBombPosition, SF_SNIFF_CAMERA, &scr);
        dist = 0;
        if (scr.z > 0 && (scr.x < 0 ? -scr.x : scr.x) < 51) {
            dist = -((scr.y < 0 ? -scr.y : scr.y) < 21) & 30;
        }
    } else {
        dist = 0;
    }
    lines = &sfSniffPolys[10];
    half = (int16_t)(sfSniffPolys[10].x0.w - sfSniffPolys[17].x0.w) / 2;
    if (half + 5 < dist) {
        dist = half + 5;
    }
    dist = (dist < half - 5) ? half - 5 : dist;
    if (dist == 30) {
        if (SF_SNIFF_TICK & 4) {
            color = 0x40070EDB;
        }
        if (SfHalf_80115F8A == 0xFFFF) {
            SfHalf_80115F8A = TextAddString(gSpareTextWindow, SfWord_80116370[0], -1, 0);
            TextStringMakeNoise(SfHalf_80115F8A, 1);
        }
    } else if (SfHalf_80115F8A != 0xFFFF) {
        TextRemoveString(SfHalf_80115F8A);
        SfHalf_80115F8A = 0xFFFF;
    }
    dist -= half;
    if (lines->color != color) {
        for (i = 17; i >= 0; i--) {
            lines[i].color = color;
        }
    }
    if (dist != 0) {
        for (i = 0; i < 5; i++) {
            lines[i].x0.h += dist;
            lines[i].x1 += dist;
        }
        for (i = 5; i < 10; i++) {
            lines[i].x0.h -= dist;
            lines[i].x1 -= dist;
        }
        ((SfSniffLine *)((uint8_t *)sfSniffPolys + 144))->x1 += dist;
        sfSniffPolys[7].x1 -= dist;
        sfSniffPolys[8].x0.h += dist;
        sfSniffPolys[8].x1 += dist;
        sfSniffPolys[9].x0.h -= dist;
        sfSniffPolys[9].x1 -= dist;
    }
}


