/* SF1 unit: claude_main_r6 part 2 of 2 */
/* 0x800848D4: sub_800848D4 (prototype MAP name TextSpriteInitialize; the address name is kept for its matched callers; UnfilteredSyphon text.c). Initialises count 44-byte text glyph sprites (attribute, 8-pixel height, texture page 13, CLUT 0x300/0x1E3, unit scale, cleared links) and marks each semi-transparent through EGSTextureSetSpriteTransparency. Walking the byte pointer parameter itself (no typed local copy) gives retail's 48-byte frame without the upstream draft's unused local. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in. */
#ifdef SF_PS1_MATCHING
void sub_800848D4(uint8_t *spritesPtr, int32_t count)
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


/* SF1 unit: counterpart_matches part 64 of 127 */
/* 0x80084B58: iTextRemoveWindow (prototype and demo MAP name). Deletes every string attached to one of the first six text windows, or clears its active bit when it has none. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
int32_t iTextRemoveWindow(uint32_t *window)
{
    extern uint8_t SfTextWindows[];
    extern void sub_80086050(SfAddress text);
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
            sub_80086050(node->text);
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
    extern void sub_80086050(SfAddress text);
    extern void TextExpirePersistentStrings(void);
    SfAddress text;

    text = SfTextLookupStringHandle(id);
    if (text != 0) {
        sub_80086050(text);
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


/* SF1 unit: counterpart_matches part 37 of 127 */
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
        if ((uint8_t)mini)
            window->flags |= 0x10;
        else
            window->flags &= ~0x10u;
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
    extern SfTaWindow SfTextWindows[7];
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
    extern void sfTmRemove(SfTmString *s) __asm__("sub_80086050");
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

    wordStart = 0;
    sum = 0;
    startX = *x;
    lines = 1;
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
    for (; *text != 0; text++) {
        code = *text;
        sum += code;
        switch (code) {
        case ' ':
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
            wordStart = 0;
            break;
        case '\n':
            *x = startX;
            *y += (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) ? 6 : 8;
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
                ch++;
                n++;
            } else {
                if (wordStart != 0) {
                    dx = wordStart->x - startX;
                    for (p = wordStart; p != ch; p++) {
                        p->x -= dx;
                        p->y += (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) ? 6 : 8;
                    }
                    wordStart = 0;
                    *x -= dx;
                } else {
                    *x = startX;
                }
                *y += (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) ? 6 : 8;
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
        if (w != 0 && (((SfTbWindow *)w)->flags & 0x10)) {
            rows = dy / 6;
        } else {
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
    scale = 8;
    if (w != NULL && (w->flags & 0x10))
        scale = 6;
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


/* SF1 unit: counterpart_matches part 75 of 127 */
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
        sf_ui_assert(1, 0, SfTextSourceFile, 2087);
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
/* 0x80086050: sub_80086050 (generic name). Walks a linked list of on-screen text strings; for each string copies every character's r/g/b from the preceding character and clamps the string's timer to gSystemTick. The demo-order alignment places TextRemoveString here, but the body does not remove anything, so the generic name is kept. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void sub_80086050(void *list)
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


/* SF1 unit: counterpart_matches part 57 of 127 */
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

/* SF1 unit: counterpart_matches part 87 of 127 */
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
    if (str->flags & 0x80) {
        lineHeight = 6;
    }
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
    register SfTwNode *node __asm__("$20"); /* FORCED: register_hint (retail keeps node in s4; prototype text.c used a permuter FAKE dead use of node instead) */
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
                if (s->flags & 0x80) {
                    scale = 6;
                }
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
            glyph = SfTextPunctGlyphs + 44;
            break;
        case '?':
            glyph = SfTextPunctGlyphs + 52;
            break;
        case '!':
            glyph = SfTextPunctGlyphs + 56;
            break;
        case '.':
            glyph = SfTextPunctGlyphs + 48;
            break;
        case ',':
            glyph = SfTextPunctGlyphs + 68;
            break;
        case '\'':
            glyph = SfTextPunctGlyphs + 60;
            break;
        case '"':
            glyph = SfTextPunctGlyphs + 64;
            break;
        case '-':
            glyph = SfTextPunctGlyphs + 72;
            break;
        default:
            glyph = 0;
            break;
        }
        ch->h = 6;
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
        default:
            glyph = 0;
            break;
        }
        ch->h = 8;
    }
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


/* SF1 unit: demo_map_matches part 150 of 270 */
/* 0x80087B10: FriendlyInit (prototype SIPHON.MAP name, also present in the demo SIPHON.MAP at the aligned position). Friendly collision box setup: builds the eight box corner vertices and the six box faces (vertex indices, face flags and face normals) used for friendly-fire tests, then hands the box to CollisionInitFakeFacePool. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FriendlyInit(void)
{
    typedef struct SfFiVertex { int16_t x, y, z, pad; } SfFiVertex;
    typedef struct SfFiFace {
        uint8_t head[8];
        int32_t count;
        uint8_t *flags;
        SfFiVertex *normalPtr;
        SfFiVertex normal;
        SfFiVertex *verts[4];
    } SfFiFace;
    extern SfFiVertex sfFiVerts[][2][2][2] __asm__("mCollisionBoxVertices");
    extern uint8_t sfFiFlags[][3][2] __asm__("mCollisionBoxFaceFlags");
    extern SfFiFace sfFiFaces[][3][2] __asm__("mCollisionBoxFaces");
    extern void sfFiFinish(void) __asm__("CollisionInitFakeFacePool");
    SfFiVertex *quad[4];
    int32_t box;
    int32_t axis;
    int32_t side;

    for (box = 0; box < 10; box++) {
        for (axis = 0; axis < 3; axis++) {
            for (side = 0; side < 2; side++) {
                switch (axis) {
                case 0:
                    quad[0] = &sfFiVerts[box][side][0][0];
                    quad[1] = &sfFiVerts[box][side][0][1];
                    quad[2] = &sfFiVerts[box][side][1][1];
                    quad[3] = &sfFiVerts[box][side][1][0];
                    break;
                case 1:
                    quad[0] = &sfFiVerts[box][0][side][0];
                    quad[1] = &sfFiVerts[box][1][side][0];
                    quad[2] = &sfFiVerts[box][1][side][1];
                    quad[3] = &sfFiVerts[box][0][side][1];
                    break;
                case 2:
                    quad[0] = &sfFiVerts[box][0][0][side];
                    quad[1] = &sfFiVerts[box][0][1][side];
                    quad[2] = &sfFiVerts[box][1][1][side];
                    quad[3] = &sfFiVerts[box][1][0][side];
                    break;
                }
                sfFiFaces[box][axis][side].count = 4;
                switch (side) {
                case 0:
                    sfFiFaces[box][axis][side].verts[0] = quad[0];
                    sfFiFaces[box][axis][side].verts[1] = quad[1];
                    sfFiFaces[box][axis][side].verts[2] = quad[2];
                    sfFiFaces[box][axis][side].verts[3] = quad[3];
                    break;
                case 1:
                    sfFiFaces[box][axis][side].verts[0] = quad[0];
                    sfFiFaces[box][axis][side].verts[1] = quad[3];
                    sfFiFaces[box][axis][side].verts[2] = quad[2];
                    sfFiFaces[box][axis][side].verts[3] = quad[1];
                    break;
                }
                sfFiFaces[box][axis][side].flags = &sfFiFlags[box][axis][side];
                sfFiFaces[box][axis][side].normalPtr = &sfFiFaces[box][axis][side].normal;
            }
        }
    }
    sfFiFinish();
}
#endif


/* SF1 unit: demo_map_matches part 79 of 270 */
/* 0x80087DA0: CollisionInitFakeFacePool (authored name; counterpart unnamed in both MAPs). Initialises the 30-entry collision fake-face pool that follows mCollisionFakeFacePool: links each face to its four zeroed vertices, its zeroed normal and its cleared flag byte, then calls CollisionClearFakeFaces. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void CollisionInitFakeFacePool(void)
{
    typedef struct FakeVert {
        int16_t x;
        int16_t y;
        int16_t z;
        int16_t pad;
    } FakeVert;
    typedef struct FakeFace {
        int32_t unk00;
        int32_t unk04;
        int32_t unk08;
        uint8_t *flag;
        FakeVert *normal;
        FakeVert normal_data;
        FakeVert *verts[4];
    } FakeFace;
    typedef struct FakeFacePool {
        FakeFace faces[30];
        FakeVert verts[30][4];
    } FakeFacePool;
    extern FakeFacePool SfData_8012CD3C;
    extern uint8_t SfData_8012D624[30];
    extern void CollisionClearFakeFaces(void);
    FakeFace *face;
    int32_t i;
    int32_t j;

    for (i = 0; i < 30; i++) {
        face = &SfData_8012CD3C.faces[i];
        face->unk08 = 0;
        for (j = 0; j < 4; j++) {
            face->verts[j] = &SfData_8012CD3C.verts[i][j];
            ((FakeVert *)SfData_8012CD3C.verts + i * 4)[j].x = 0;
            ((FakeVert *)SfData_8012CD3C.verts + i * 4)[j].y = 0;
            ((FakeVert *)SfData_8012CD3C.verts + i * 4)[j].z = 0;
        }
        face->normal = &face->normal_data;
        face->normal_data.x = 0;
        face->normal_data.y = 0;
        face->normal_data.z = 0;
        face->flag = &SfData_8012D624[i];
        SfData_8012D624[i] = 0;
        face->unk00 = 0;
        face->unk04 = 0;
    }
    CollisionClearFakeFaces();
}
#endif


/* SF1 unit: main_a_retail part 16 of 278 */
/* CollisionClearFakeFaces: retail 0x80087E64, 16 bytes; prototype 0x80086BE8 (SIPHON.MAP). */
void CollisionClearFakeFaces(void)
{
    extern int32_t mCollisionFakeFacePool;
    mCollisionFakeFacePool = 0;
}


/* SF1 unit: demo_map_matches part 113 of 270 */
/* 0x80087E74: CollisionGobjAddFakeFace (prototype and demo SIPHON.MAP name CollisionGobjAddFakeFace (prototype 0x80086BF8, demo 0x8008ABCC); kept as CollisionGobjAddFakeFace because existing callers bind it under this name). Adds a fake collision face to a game object's face list: takes the next of the 30 mCollisionFakeFacePool faces, copies the polygon's vertices and normal, stores the flags byte, clears the face's bit halfword and sets its bit 15 (SfCobjBitSet), then links the face at the head of the object's anim face list. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void CollisionGobjAddFakeFace(uint8_t *gobjPtr, uint8_t *polyPtr, uint8_t flags)
{
    typedef struct { int16_t x; int16_t y; int16_t z; } FakeVertex;
    typedef struct {
        int32_t count;
        uint8_t *flags;
        int16_t *normalPtr;
        int16_t normal[3];
        uint16_t bits;
        FakeVertex *verts[4];
    } FakeCollisionFace;
    typedef struct FakeFace {
        struct FakeFace *prev;
        struct FakeFace *next;
        FakeCollisionFace face;
    } FakeFace;
    typedef struct { int32_t count; FakeFace faces[30]; } FakeFacePool;
    typedef struct { int32_t vx; int32_t vy; int32_t vz; int32_t pad; } PolyVert;
    typedef struct { int32_t count; PolyVert v[4]; int32_t nx; int32_t ny; int32_t nz; } FriendlyPoly;
    extern FakeFacePool sfFakeFacePool __asm__("mCollisionFakeFacePool");
    FriendlyPoly *poly = (FriendlyPoly *)polyPtr;
    FakeFace *f;
    FakeCollisionFace *face;
    uint8_t *anim;
    int32_t i;

    if (sfFakeFacePool.count < 30) {
        f = &sfFakeFacePool.faces[sfFakeFacePool.count];
        face = &f->face;
        face->count = poly->count;
        for (i = 0; i < poly->count; i++) {
            face->verts[i]->x = poly->v[i].vx;
            face->verts[i]->y = poly->v[i].vy;
            face->verts[i]->z = poly->v[i].vz;
        }
        face->normal[0] = poly->nx;
        face->normal[1] = poly->ny;
        face->normal[2] = poly->nz;
        face->normalPtr = face->normal;
        *face->flags = flags;
        f->face.bits = 0;
        SfCobjBitSet(&f->face.bits, 15);
        f->prev = NULL;
        anim = *(uint8_t **)(gobjPtr + 8);
        f->next = *(FakeFace **)(anim + 40);
        anim = *(uint8_t **)(gobjPtr + 8);
        *(FakeFace **)(anim + 40) = f;
        if (f->next != NULL) {
            f->next->prev = f;
        }
        sfFakeFacePool.count++;
    }
}
#endif


/* SF1 unit: collision_y */
#include "sf/collision_face_y.h"

void CollisionNegateYValues(SfYSource *source, uint8_t mode)
{
    SfYFaceList *node = source->model->first;
    int32_t i, j;

    if (mode == 1) {
        int32_t count = SfNegatedYCount;

        for (i = 0; i < count; ++i)
            SfNegatedYValues[i]->y = (uint16_t)-SfNegatedYValues[i]->y;
        SfNegatedYCount = 0;
        while (node) {
            node->value->y = (uint16_t)-node->value->y;
            node = node->next;
        }
        return;
    }

    while (node) {
        int32_t count = node->member_count;

        for (i = 0; i < count; ++i) {
            SfYValue *value = node->members[i];

            for (j = 0; j < SfNegatedYCount; ++j) {
                if (SfNegatedYValues[j] == value)
                    break;
            }
            if (j >= SfNegatedYCount) {
                int32_t slot = SfNegatedYCount;

                if (slot >= 400)
                    return;
                SfNegatedYCount = slot + 1;
                value->y = (uint16_t)-value->y;
                SfNegatedYValues[slot] = value;
            }
        }
        node->value->y = (uint16_t)-node->value->y;
        node = node->next;
    }
}

/* SF1 unit: demo_map_matches part 244 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail 0x80088154: dispatches proximity and hit queries for a friendly object. */
int32_t FriendlyGobjQueryHotBoxes(void *gobj)
{
    typedef struct {
        int32_t x, y, z, w;
    } SfHotboxPoint;
    typedef struct {
        union {
            int32_t (*xz)(uint8_t **node, void *query, uint8_t *hit);
            int32_t (*box)(void *node, void *query, uint8_t *hit);
        } test;
        uint8_t opaque04[4];
        SfHotboxPoint point;
        void *self;
        int32_t radius;
        uint8_t opaque20[108];
    } SfHotboxQuery;
    typedef struct {
        int16_t sector;
        int32_t type;
        uint8_t flags;
        SfHotboxQuery proximity, hit;
    } SfHotboxRequest;
    extern int16_t gGabeSector;
    extern int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, uint8_t use_move);
    extern int32_t CobjHandleHotBoxXZ(uint8_t **node, void *query, uint8_t *hit);
    extern int32_t CobjHandleHotBox(void *node, void *query, uint8_t *hit);
    extern int32_t CobjLoop(SfHotboxRequest *request);
    SfHotboxPoint point = **(SfHotboxPoint **)((uint8_t *)gobj + 12);
    SfHotboxRequest request;

    point.y = FriendlyGobjGetReferenceY(gobj, 1) + 105;
    request.sector = gGabeSector;
    request.type = 4;
    request.flags = 0;
    request.proximity.test.xz = CobjHandleHotBoxXZ;
    request.proximity.point = point;
    request.proximity.self = gobj;
    request.proximity.radius = 9600;
    request.hit.test.box = CobjHandleHotBox;
    request.hit.point = point;
    request.hit.self = gobj;
    request.hit.radius = 2560;
    CobjLoop(&request);
    return 0;
}
#endif


/* SF1 unit: egs_misc_b part 22 of 28 */
int32_t sub_80088244(void *gobj)
{
    SF_SPAD_CALL1(GobjCollideLoop, gobj);
    return 0;
}


/* SF1 unit: demo_map_matches part 83 of 270 */
/* 0x80088290: FriendlyPointInPolygonXZ (authored name; counterpart unnamed in both MAPs). Point-in-convex-polygon test in the x/z plane: for each edge computes the edge normal and the point offset and returns 0 (clearing the inside flag) when the point lies outside; returns 1 otherwise. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
int32_t FriendlyPointInPolygonXZ(void *point, void *polygon, uint8_t *inside)
{
    typedef struct Vec {
        int32_t vx;
        int32_t vy;
        int32_t vz;
        int32_t pad;
    } Vec;
    typedef struct Poly {
        int32_t count;
        Vec v[1];
    } Poly;
    Vec n;
    Vec r;
    int32_t d[2];
    int32_t i;
    int32_t j;

    *inside = 1;
    for (i = 0; i < ((Poly *)polygon)->count; i++) {
        if (i + 1 == ((Poly *)polygon)->count)
            j = 0;
        else
            j = i + 1;
        n.vx = ((Poly *)polygon)->v[i].vz - ((Poly *)polygon)->v[j].vz;
        n.vz = ((Poly *)polygon)->v[j].vx - ((Poly *)polygon)->v[i].vx;
        r.vx = ((Vec *)point)->vx - ((Poly *)polygon)->v[i].vx;
        r.vz = ((Vec *)point)->vz - ((Poly *)polygon)->v[i].vz;
        d[0] = r.vx * n.vx + r.vz * n.vz;
        if (d[0] > 0) {
            *inside = 0;
            break;
        }
    }
    return 1;
}
#endif


/* SF1 unit: demo_map_matches part 168 of 270 */
/* 0x8008836C: FriendlyGobjProbeFloor (prototype counterpart func_80087088 (friendly.c, static), unnamed in both MAPs). Friendly ground probe: from the object's position plus its ride box offset (lowered by the box height) walks the animation face list, skips faces whose normal Y is at most 0x800, keeps faces with a vertex at or below 64 units above the probe, tests the probe against each such polygon (FriendlyPointInPolygonXZ) and projects it onto the face along Y; the nearest hit no more than 63 units above becomes the floor (written to the move's floor Y and the out pointers). Returns 1. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t FriendlyGobjProbeFloor(void *gobjArg, uint8_t *found, void **face, int32_t *floorY, int32_t *dist)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfFgVec;
    typedef struct { int16_t x, y, z; } SfFgVert;
    typedef struct { int32_t count; int32_t pad04; int16_t *normal; int32_t pad0C[2]; SfFgVert *verts[4]; } SfFgFace;
    typedef struct SfFgFaceNode { int32_t pad00; struct SfFgFaceNode *next; SfFgFace face; } SfFgFaceNode;
    typedef struct { int32_t count; SfFgVec v[4]; int32_t nx, ny, nz; int32_t pad50; } SfFgPoly;
    typedef struct { uint8_t pad00[20]; int32_t height; uint8_t pad18[36]; int32_t ox, oy, oz; } SfFgBox;
    typedef struct { uint8_t pad00[44]; SfFgBox *box; } SfFgRide;
    typedef struct { SfFgVec pos; uint8_t pad10[252]; SfFgVec prev; uint8_t pad11C[16]; int32_t floorY; uint8_t pad130[112]; SfFgRide *ride; } SfFgMove;
    typedef struct { uint8_t pad00[40]; SfFgFaceNode *faces; } SfFgAnim;
    typedef struct { uint8_t pad00[8]; SfFgAnim *anim; SfFgMove *move; } SfFgGobj;
    extern void FriendlyPointInPolygonXZ(SfFgVec *pos, SfFgPoly *poly, uint8_t *near);
    extern void EGSGeometryINT_PointProjectOnFacePlaneAlongY(SfFgVec *pos, SfFgPoly *poly, uint8_t *hit, int32_t *y);
#define gobj ((SfFgGobj *)gobjArg)
    SfFgVec pos;
    SfFgPoly poly;
    uint8_t near;
    uint8_t hit;
    int32_t y;
    SfFgFaceNode *f;
    SfFgFace *cf;
    int32_t top;
    int32_t d;
    int32_t i;
    SfFgPoly *pp;

    f = gobj->anim->faces;
    pos = gobj->move->prev;
    pos.vy -= 9;
    pos = gobj->move->pos;
    pos.vx += gobj->move->ride->box->ox;
    pos.vy += gobj->move->ride->box->oy;
    pos.vz += gobj->move->ride->box->oz;
    pos.vy -= gobj->move->ride->box->height;
    gobj->move->floorY = 0x80000001;
    top = pos.vy + 0x40;
    *found = 0;
    *face = NULL;
    *dist = 0x7FFFFFFF;
    for (; f != NULL; f = f->next) {
        cf = &f->face;
        if (cf->normal[1] <= 0x800)
            continue;
        switch (cf->count) {
        case 3:
            near = 0;
            if (!(top < cf->verts[0]->y && top < cf->verts[1]->y && top < cf->verts[2]->y))
                near = 1;
            break;
        case 4:
            near = 0;
            if (!(top < cf->verts[0]->y && top < cf->verts[1]->y && top < cf->verts[2]->y &&
                  top < cf->verts[3]->y))
                near = 1;
            break;
        default:
            near = 0;
            for (i = 0; i < cf->count; i++) {
                if (top >= cf->verts[i]->y) {
                    near = 1;
                    break;
                }
            }
            break;
        }
        if (near) {
            poly.count = cf->count;
            for (i = 0; i < poly.count; i++) {
                (&poly.v[i])->vx = cf->verts[i]->x;
                (&poly.v[i])->vy = cf->verts[i]->y;
                (&poly.v[i])->vz = cf->verts[i]->z;
            }
            pp = &poly;
            FriendlyPointInPolygonXZ(&pos, pp, &near);
            if (near) {
                EGSGeometryINT_PointProjectOnFacePlaneAlongY(&pos, pp, &hit, &y);
                d = pos.vy - y;
                if (hit && d >= -0x3F && d < *dist) {
                    gobj->move->floorY = y;
                    *found = 1;
                    *face = cf;
                    *floorY = y;
                    *dist = d;
                }
            }
        }
    }
    return 1;
#undef gobj
}
#endif


/* SF1 unit: demo_map_matches part 174 of 270 */
/* 0x80088770: FriendlyGobjSnapToFloor (prototype counterpart func_800874C0 (friendly.c, static), unnamed in both MAPs). Friendly ground snap: clears the snapped/airborne flag pair for ride kind 1 (or as flags 4 and 0x100000 dictate), probes the floor (FriendlyGobjProbeFloor), stores the found face on the ride, sets or clears bit 7 of the animation byte at +11 for face kind 3, copies the face point and normal into the movement and rebuilds the shadow projection matrix (sub_8009498C), then marks the object grounded when the face is within 64 units and flatter than 0xB50 (or flag 4 is set) for non-kind-1 rides outside flag 0x100000, and airborne when no face is within 64 units. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FriendlyGobjSnapToFloor(void *gobjArg)
{
    typedef struct { int32_t vx, vy, vz, pad; } SfFgVec;
    typedef struct { int32_t kind; uint8_t pad04[4]; int16_t *normal; uint8_t pad0C[2]; int16_t slope; uint8_t pad10[4]; int16_t *point; } SfFgFace;
    typedef struct { int32_t kind; uint8_t pad04[56]; SfFgFace *ground; } SfFgRide;
    typedef struct { uint8_t pad00[308]; uint8_t shadowOk; uint8_t pad135[3]; uint8_t shadowMatrix[32]; } SfFgEdge;
    typedef struct { uint8_t pad00[320]; SfFgVec groundPoint; SfFgVec groundNormal; uint8_t pad160[52]; uint32_t flags; SfFgEdge *edge; uint8_t pad19C[4]; SfFgRide *ride; } SfFgMove;
    typedef struct { uint8_t pad00[11]; uint8_t flagB; } SfFgAnim;
    typedef struct { uint8_t pad00[8]; SfFgAnim *anim; SfFgMove *move; } SfFgObj;
    extern int32_t SfFgProbe(void *gobj, uint8_t *found, SfFgFace **face, int32_t *floorY, int32_t *dist) __asm__("FriendlyGobjProbeFloor");
    extern uint8_t SfFgShadowMatrix(SfFgVec *normal, void *matrix) __asm__("sub_8009498C");
#define gobj ((SfFgObj *)gobjArg)
    uint8_t found;
    SfFgFace *face;
    int32_t floorY;
    int32_t dist;

    if (gobj == 0 || gobj->move == 0 || gobj->move->ride == 0) {
        return;
    }
    if (gobj->move->ride->kind == 1) {
        gobj->move->flags &= ~0x100;
        gobj->move->flags &= ~0x80000;
    } else {
        if (gobj->move->flags & 4) {
            gobj->move->flags &= ~0x100;
        }
        if (gobj->move->flags & 0x100000) {
            gobj->move->flags &= ~0x80000;
        }
    }
    SfFgProbe(gobj, &found, &face, &floorY, &dist);
    gobj->move->ride->ground = face;
    if (face != 0 && face->kind == 3) {
        gobj->anim->flagB |= 0x80;
    } else {
        gobj->anim->flagB &= 0x7F;
    }
    if (face != 0) {
        SfFgVec point;
        SfFgVec normal;
        SfFgMove *move;

        point.vx = face->point[0];
        point.vy = face->point[1];
        point.vz = face->point[2];
        normal.vx = face->normal[0];
        normal.vy = face->normal[1];
        normal.vz = face->normal[2];
        move = gobj->move;
        move->groundPoint = point;
        move->groundNormal = normal;
        gobj->move->edge->shadowOk = SfFgShadowMatrix(&normal, gobj->move->edge->shadowMatrix);
    } else {
        gobj->move->edge->shadowOk = 0;
    }
    if (((found && dist <= 0x40 && face->slope < 0xB50) || (gobj->move->flags & 4)) &&
        gobj->move->ride->kind != 1 && !(gobj->move->flags & 0x100000)) {
        gobj->move->flags &= ~0x100;
        gobj->move->flags |= 0x80000;
    } else if (!found || dist > 0x40) {
        if (gobj->move->ride->kind != 1 && !(gobj->move->flags & 4)) {
            gobj->move->flags |= 0x100;
            gobj->move->flags &= ~0x80000;
        }
    }
#undef gobj
}
#endif


/* SF1 unit: demo_map_matches part 157 of 270 */
/* 0x80088ACC: FriendlyGobjGetReferenceY (prototype SIPHON.MAP name (friendly.c), at the aligned position). Friendly reference height: for an object in CAS state 8 returns the negated Y of the ridden target bone (bone 8 or 2, when riding type 1 with the 0x400000 model flag) or of bone 8, less 212; otherwise returns the movement floor Y, or the stored reference Y less 9 (or the position Y less 105) when the object is jumping, climbing, off the floor by more than 64 or riding. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
int32_t FriendlyGobjGetReferenceY(uint8_t *gobj, uint8_t useMove)
{
    typedef struct SfFrVec { int32_t vx, vy, vz, pad; } SfFrVec;
    typedef struct SfFrFrame { uint8_t pad00[20]; int32_t t[3]; } SfFrFrame;
    typedef struct SfFrModel { uint8_t pad00[40]; uint32_t flags; } SfFrModel;
    typedef struct SfFrAnim {
        uint8_t pad00[8];
        uint8_t flags;
        uint8_t pad09[7];
        SfFrModel *model;
        uint8_t pad14[4];
        SfFrFrame **frames;
    } SfFrAnim;
    typedef struct SfFrTarget { uint8_t pad00[60]; int32_t bone; } SfFrTarget;
    typedef struct SfFrRide { int32_t type; uint8_t pad04[4]; SfFrTarget *target; } SfFrRide;
    typedef struct SfFrMove {
        SfFrVec pos;
        uint8_t pad10[252];
        SfFrVec ref;
        uint8_t pad11c[16];
        int32_t floorY;
        uint8_t pad130[100];
        uint32_t flags;
        uint8_t pad198[8];
        SfFrRide *ride;
    } SfFrMove;
    typedef struct SfFrCas { uint32_t flags; uint8_t pad04[4]; uint8_t active; } SfFrCas;
    typedef struct SfFrGobj {
        uint8_t pad00[8];
        SfFrAnim *anim;
        SfFrMove *move;
        SfFrCas *cas;
        uint8_t pad14[14];
        uint8_t npcState;
    } SfFrGobj;
#define SF_G ((SfFrGobj *)gobj)
    SfFrVec a;
    SfFrVec b;
    SfFrVec c;
    SfFrRide *ride;
    SfFrAnim *anim;
    int32_t floorY;

    ride = 0;
    if (SF_G != 0 && SF_G->move != 0) {
        if (SF_G->move->ride != 0) {
            ride = SF_G->move->ride;
        }
    }
    if (SF_G->cas->active == 8) {
        if ((uint8_t)(SF_G->npcState - 1) < 2 && ((anim = SF_G->anim)->model->flags & 0x400000) &&
            !(anim->flags & 0x10) && SF_G->move != 0 && ride != 0 && ride->type == 1 &&
            ride->target != 0 && (ride->target->bone == 8 || ride->target->bone == 2)) {
            a.vx = anim->frames[ride->target->bone]->t[0];
            a.vy = SF_G->anim->frames[ride->target->bone]->t[1];
            a.vz = SF_G->anim->frames[ride->target->bone]->t[2];
            a.vy = -a.vy;
            return a.vy - 212;
        }
        b.vx = SF_G->anim->frames[8]->t[0];
        b.vy = SF_G->anim->frames[8]->t[1];
        b.vz = SF_G->anim->frames[8]->t[2];
        b.vy = -b.vy;
        c.vx = SF_G->anim->frames[8]->t[0];
        c.vy = SF_G->anim->frames[8]->t[1];
        c.vz = SF_G->anim->frames[8]->t[2];
        c.vy = -c.vy;
        if (b.vy < c.vy) {
            return c.vy - 212;
        }
        return b.vy - 212;
    }
    floorY = SF_G->move->floorY;
    a = SF_G->move->ref;
    a.vy -= 9;
    if ((SF_G->cas->flags & 0x9000) || SF_G->cas->active == 4 || SF_G->cas->active == 10 ||
        (SF_G->cas->flags & 0x800000) || (SF_G->move->flags & 0x100) ||
        floorY == (int32_t)0x80000001 || a.vy - floorY > 64 || (ride != 0 && ride->type == 1)) {
        if (useMove) {
            return a.vy;
        }
        b = SF_G->move->pos;
        return b.vy - 105;
    }
    return floorY;
#undef SF_G
}
#endif


/* SF1 unit: claude_main_r3 part 22 of 35 */
/* 0x80088E58: sub_80088E58 (retail inventory name). Adds an item to a 16-entry depth list when its span relative to the list base is in view (near edge below 33, far edge at least -48 or forced) and stores its rounded midpoint depth. Match-main round 3, reconstructed from the US retail executable. */
void sub_80088E58(int32_t unused, uint8_t *list, uint8_t *item, uint8_t force)
{
    typedef struct SfSpItem {
        uint8_t pad00[4];
        int32_t a;
        uint8_t pad08[12];
        int32_t b;
        uint8_t pad18[40];
        int32_t depth;
    } SfSpItem;
    typedef struct SfSpList {
        uint8_t pad00[36];
        int32_t count;
        SfSpItem *items[139];
        int32_t base;
    } SfSpList;
    SfSpList *l = (SfSpList *)list;
    SfSpItem *it = (SfSpItem *)item;
    int32_t base = l->base;
    int32_t sum = it->a + it->b;
    int32_t depth = (sum >= 0 ? sum >> 1 : -(-sum >> 1)) - base;
    int32_t lo;
    int32_t hi;
    int32_t n;

    (void)unused;
    if (it->a < it->b) {
        lo = it->a - base;
        hi = it->b - base;
    } else {
        lo = it->b - base;
        hi = it->a - base;
    }
    if (lo < 33 && (hi >= -48 || force)) {
        n = l->count;
        if (n < 16) {
            l->count = n + 1;
            l->items[n] = it;
            it->depth = depth;
        }
    }
}


/* SF1 unit: claude_mainb_r14_forced */
/* Claude SF1 matcher B round 14 (2026-12-13): FORCED MAIN matches (forced_match rows; every steering construct is marked FORCED).
   Reconstructed from US retail SCUS_942.40. */
#include "sf/recovered.h"

/* 0x80088EFC: FriendlyApproxDistance3D (retail-only, no prototype MAP name). Fast 3D distance estimate between two int32 vectors: per-axis deltas (kept in a stack record) and their absolute values, the largest absolute component plus a quarter of the other two. FORCED (asm_barrier, 2 constructs): two empty asm statements after the delta.x and delta.y stores keep retail's store-before-abs order (the abs is gcc's single-insn bgez/move/negu template). Natural form 32/46 words; either barrier alone 37/46 / 36/46. The UnfilteredSyphon reconstruction writes the same abs block as inline asm (gamecam.c shake). PS1-only. */
#ifdef SF_PS1_MATCHING
int32_t FriendlyApproxDistance3D(const int32_t *left, const int32_t *right)
{
    typedef struct {
        int32_t x, y, z;
    } SfDistanceVector;
    SfDistanceVector delta;
    SfDistanceVector distance;
    int32_t largest;
    extern int32_t abs(int32_t value);

    /* FORCED: asm_barrier - the two empty asm statements pin each delta store ahead of its abs (retail stores delta.x/delta.y
     * before the next loads); without them sched moves the stores after the abs template. Natural form (same statements, no
     * barriers): 32/46 words; with only the first barrier 37/46, only the second 36/46. */
    delta.x = left[0] - right[0];
    __asm__("");
    distance.x = abs(delta.x);
    delta.y = left[1] - right[1];
    __asm__("");
    distance.y = abs(delta.y);
    distance.z = abs(delta.z = left[2] - right[2]);

    if (distance.x < distance.y) {
        largest = distance.x;
        distance.x = distance.y;
        distance.y = largest;
    }
    if (distance.x < distance.z) {
        largest = distance.x;
        distance.x = distance.z;
        distance.z = largest;
    }
    return distance.x + ((distance.y + distance.z) >> 2);
}
#endif

/* SF1 unit: demo_map_matches part 242 of 270 */
#ifdef SF_PS1_MATCHING
/* US retail 0x80088FB4: joins nearby friendly-edge rows with aligned normals. */
#ifdef SF_PS1_MATCHING
void FriendlyLinkConnectedEdges(void *context)
{
    typedef struct { int32_t x, y, z, pad; } Vec;
    typedef struct Row {
        Vec end[2];
        uint8_t reserved20[16];
        Vec facing;
        uint8_t reserved40[12];
        int32_t group;
        struct Row *root, *next;
    } Row;
    typedef struct {
        uint8_t reserved00[640];
        Row rows[32];
        int32_t rowsUsed;
    } EdgeState;
    extern int32_t approxDistance(const Vec *, const Vec *) __asm__("FriendlyApproxDistance3D");
    extern void exactDistance(const Vec *, const Vec *, int32_t *)
        __asm__("EGSGeometryINT_GetDistancePointToPoint");
    EdgeState *state = context;
    Row *rows = state->rows;
    int32_t count = state->rowsUsed;
    int32_t i, j;

#define SF_EDGE_NEAR(a, b) ((uint32_t)(a) - (uint32_t)(b) + 8u < 17u)
#define SF_EDGE_SAME(a, b) (SF_EDGE_NEAR((a).x, (b).x) && \
                            SF_EDGE_NEAR((a).y, (b).y) && \
                            SF_EDGE_NEAR((a).z, (b).z))
    for (i = 0; i < count; ++i) {
        rows[i].root = &rows[i];
        rows[i].next = 0;
    }
    for (i = 0; i < count; ++i) {
        Row *left = &rows[i];
        for (j = i + 1; j < count; ++j) {
            Row *right = &rows[j];
            int32_t measures[4];
            uint8_t connects;
            if (left->root == right->root || left->group != right->group)
                continue;
            if (SF_EDGE_SAME(left->end[0], right->end[0]) ||
                SF_EDGE_SAME(left->end[0], right->end[1]) ||
                SF_EDGE_SAME(left->end[1], right->end[0]) ||
                SF_EDGE_SAME(left->end[1], right->end[1])) {
                connects = 1;
            } else {
                measures[0] = approxDistance(&right->end[0], &right->end[1]);
                measures[1] = approxDistance(&left->end[0], &right->end[0]);
                measures[2] = approxDistance(&left->end[0], &right->end[1]);
                connects = 0;
                if (measures[1] + measures[2] > measures[0] + 40) {
                    measures[1] = approxDistance(&left->end[1], &right->end[0]);
                    measures[2] = approxDistance(&left->end[1], &right->end[1]);
                }
                if (measures[1] + measures[2] <= measures[0] + 40)
                    connects = 1;
                if (!connects)
                    continue;

                connects = 0;
                exactDistance(&right->end[0], &right->end[1], &measures[0]);
                exactDistance(&left->end[0], &right->end[0], &measures[1]);
                exactDistance(&left->end[0], &right->end[1], &measures[2]);
                if (measures[1] + measures[2] > measures[0] + 8) {
                    exactDistance(&left->end[1], &right->end[0], &measures[1]);
                    exactDistance(&left->end[1], &right->end[1], &measures[2]);
                }
                if (measures[1] + measures[2] <= measures[0] + 8)
                    connects = 1;
            }
            if (connects) {
                int32_t x = EGSMathFIXMul(left->facing.x, right->facing.x);
                int32_t y = EGSMathFIXMul(left->facing.y, right->facing.y);
                int32_t z = EGSMathFIXMul(left->facing.z, right->facing.z);
                measures[3] = x + y + z;
                connects = measures[3] >= 3974;
                if (connects) {
                    Row *tail = left->root;
                    Row *row;
                    while (tail->next)
                        tail = tail->next;
                    tail->next = right->root;
                    for (row = right->root; row; row = row->next)
                        row->root = left->root;
                }
            }
        }
    }
#undef SF_EDGE_SAME
#undef SF_EDGE_NEAR
}
#endif
#endif

#ifdef SF_PS1_MATCHING
#ifdef SF_PS1_MATCHING
/* US retail 0x8008AD30: initializes the friendly-edge cache and runs the requested group once. */
void FriendlyGobjPrepareEdgeGroup(void *object, int32_t edge)
{
    typedef struct Vec { int32_t x, y, z, pad; } Vec;
    typedef struct ShortExtent {
        uint8_t pad_00[4];
        int16_t x;
        uint8_t pad_06[4];
        int16_t y;
        uint8_t pad_0c[4];
        int16_t z;
    } ShortExtent;
    typedef struct ModelPoint {
        uint8_t pad_00[20];
        Vec position;
    } ModelPoint;
    typedef struct Pose {
        uint8_t pad_00[8];
        const ModelPoint *secondary;
        uint8_t pad_0c[20];
        const ModelPoint *primary;
    } Pose;
    typedef struct RenderInfo {
        uint8_t pad_00[12];
        const ShortExtent *extent;
        uint8_t pad_10[8];
        const Pose *pose;
    } RenderInfo;
    typedef struct Motion {
        Vec position;
        uint8_t pad_10[80];
        Vec offset, velocity;
    } Motion;
    typedef struct Actor {
        uint8_t pad_00[8];
        const RenderInfo *render;
        const Motion *motion;
    } Actor;
    typedef struct Slot {
        uint8_t pad_00[32];
        uint8_t ready;
        uint8_t pad_21[3];
        int32_t count;
        uint8_t pad_28[68];
    } Slot;
    typedef struct FoundFace { uint8_t bytes[88]; } FoundFace;
    typedef struct Scratch {
        Slot slots[5];
        uint8_t collected;
        uint8_t pad_21d[3];
        Vec origin, extent, travel, reference, primary, secondary;
        FoundFace faces[32];
        int32_t face_count;
    } Scratch;
    extern Scratch sf_edge_scratch __asm__("SfFriendlyEdges_8010D038");
    extern int32_t FriendlyGobjGetReferenceY(uint8_t *, uint8_t);
    extern void FriendlyLinkConnectedEdges(void *);
    extern void FriendlyClassifyEdgeFace(void *, void *, void *);
    extern void sf_edge_case_3(Actor *, Scratch *) __asm__("sub_8008A31C");
    extern void sf_edge_case_4(Actor *, Scratch *) __asm__("nullsub_9");
    extern void sf_edge_case_5(Actor *, Scratch *) __asm__("sub_8008A3BC");
    extern void sf_edge_case_6(Actor *, Scratch *) __asm__("sub_8008A3DC");
    extern void sf_edge_case_7(Actor *, Scratch *) __asm__("sub_8008A3FC");
    Scratch *scratch = &sf_edge_scratch;
#define SF_EDGE_ACTOR ((Actor *)object)

    if (!scratch->collected) {
        int32_t i;
        scratch->collected = 1;
        scratch->origin = SF_EDGE_ACTOR->motion->position;
        scratch->primary.x = SF_EDGE_ACTOR->render->pose->primary->position.x;
        scratch->primary.y = SF_EDGE_ACTOR->render->pose->primary->position.y;
        scratch->primary.z = SF_EDGE_ACTOR->render->pose->primary->position.z;
        scratch->primary.y = -scratch->primary.y;
        scratch->secondary.x = SF_EDGE_ACTOR->render->pose->secondary->position.x;
        scratch->secondary.y = SF_EDGE_ACTOR->render->pose->secondary->position.y;
        scratch->secondary.z = SF_EDGE_ACTOR->render->pose->secondary->position.z;
        scratch->secondary.y = -scratch->secondary.y;
        scratch->reference = scratch->origin;
        scratch->reference.y = FriendlyGobjGetReferenceY((uint8_t *)object, 0);
        scratch->extent.x = SF_EDGE_ACTOR->render->extent->x;
        scratch->extent.y = SF_EDGE_ACTOR->render->extent->y;
        scratch->extent.z = SF_EDGE_ACTOR->render->extent->z;
        scratch->extent.y = -scratch->extent.y;
        scratch->travel.x = SF_EDGE_ACTOR->motion->offset.x + SF_EDGE_ACTOR->motion->velocity.x;
        scratch->travel.y = SF_EDGE_ACTOR->motion->offset.y + SF_EDGE_ACTOR->motion->velocity.y;
        scratch->travel.z = SF_EDGE_ACTOR->motion->offset.z + SF_EDGE_ACTOR->motion->velocity.z;
#define SF_TRUNCATE_TRAVEL(n) ((n) >= 0 ? (n) >> 12 : -(-(n) >> 12))
        scratch->travel.x = SF_TRUNCATE_TRAVEL(scratch->travel.x);
        scratch->travel.y = SF_TRUNCATE_TRAVEL(scratch->travel.y);
        scratch->travel.z = SF_TRUNCATE_TRAVEL(scratch->travel.z);
#undef SF_TRUNCATE_TRAVEL
        FriendlyLinkConnectedEdges(scratch);
        scratch->slots[0].ready = 0;
        scratch->slots[1].ready = 0;
        scratch->slots[2].ready = 0;
        scratch->slots[3].ready = 0;
        scratch->slots[4].ready = 0;
        scratch->slots[0].count = 0;
        scratch->slots[1].count = 0;
        scratch->slots[2].count = 0;
        scratch->slots[3].count = 0;
        scratch->slots[4].count = 0;
        for (i = 0; i < scratch->face_count; ++i)
            FriendlyClassifyEdgeFace(object, scratch, &scratch->faces[i]);
    }

    switch (edge) {
    case 3:
        if (!scratch->slots[0].ready) {
            scratch->slots[0].ready = 1;
            sf_edge_case_3(object, scratch);
        }
        break;
    case 4:
        if (!scratch->slots[1].ready) {
            scratch->slots[1].ready = 1;
            sf_edge_case_4(object, scratch);
        }
        break;
    case 5:
        if (!scratch->slots[2].ready) {
            scratch->slots[2].ready = 1;
            sf_edge_case_5(object, scratch);
        }
        break;
    case 6:
        if (!scratch->slots[3].ready) {
            scratch->slots[3].ready = 1;
            sf_edge_case_6(object, scratch);
        }
        break;
    case 7:
        if (!scratch->slots[4].ready) {
            scratch->slots[4].ready = 1;
            sf_edge_case_7(object, scratch);
        }
        break;
    }
#undef SF_EDGE_ACTOR
}
#endif
#endif


/* SF1 unit: demo_map_matches part 135 of 270 */
/* 0x80089440: FriendlyClassifyEdgeFace (authored name; the prototype counterpart func_80087C28 (friendly.c) is unnamed in the prototype SIPHON.MAP). Classifies a found collision face by its height span relative to the reference Y and the vertical velocity, adding it to one of five 16-entry face groups and recording its mid height; returns when the target group is full. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FriendlyClassifyEdgeFace(void *context, void *collect, void *found)
{
    typedef struct SfFcFace { int32_t unknown_00; int32_t y0; uint8_t unknown_08[12]; int32_t y1; uint8_t unknown_18[40]; int32_t mid; uint8_t unknown_44[8]; uint32_t kind; } SfFcFace;
    typedef struct SfFcGroup { int32_t count; SfFcFace *faces[16]; uint8_t unknown_44[40]; } SfFcGroup;
    typedef struct SfFcCollect { uint8_t unknown_000[36]; SfFcGroup groups[5]; uint8_t unknown_240[4]; int32_t vy; uint8_t unknown_248[12]; int32_t refY; } SfFcCollect;
    SfFcCollect *c = collect;
    SfFcFace *face = found;
    int32_t ref;
    int32_t mid;
    int32_t sum;
    int32_t lo;
    int32_t hi;

    ref = c->refY;
    sum = face->y0 + face->y1;
    if (sum >= 0) {
        mid = (sum >> 1) - ref;
    } else {
        mid = -(-sum >> 1) - ref;
    }
    if (face->y0 < face->y1) {
        lo = face->y0 - ref;
        hi = face->y1 - ref;
    } else {
        lo = face->y1 - ref;
        hi = face->y0 - ref;
    }
    if (face->kind >= 3 && ((c->vy >= 0 && hi >= 200 && lo <= c->vy + 224) || (hi >= c->vy + 200 && lo <= 224))) {
        if (c->groups[3].count >= 16) {
            return;
        }
        c->groups[3].faces[c->groups[3].count++] = face;
        face->mid = mid;
    } else if (face->kind >= 2 && lo < 80) {
        if (lo <= 32 && hi >= -48) {
            if (c->groups[0].count >= 16) {
                return;
            }
            c->groups[0].faces[c->groups[0].count++] = face;
            face->mid = mid;
        }
        if (c->groups[1].count >= 16) {
            return;
        }
        c->groups[1].faces[c->groups[1].count++] = face;
        face->mid = mid;
    } else if (face->kind >= 2 && hi >= 80 && lo <= 200) {
        if (c->groups[2].count >= 16) {
            return;
        }
        c->groups[2].faces[c->groups[2].count++] = face;
        face->mid = mid;
    } else if (face->kind >= 3 && hi >= 224 && lo <= 416) {
        if (c->groups[4].count >= 16) {
            return;
        }
        c->groups[4].faces[c->groups[4].count++] = face;
        face->mid = mid;
    }
}
#endif


/* SF1 unit: egs_ports_b part 1 of 10 */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4244) /* int32_t to int16_t stores mirror the original narrowing */
#endif

/* Retail MAIN engine routines shared with Syphon Filter 2/3 (main-b batch 8).
 * Bodies ported from the byte-exact SF2/SF3 reconstructions and re-verified
 * against SF1 retail. Function names come from the prototype SIPHON.MAP;
 * iFriendlySolveForYOn2dLine and iEGSFrameUpdateHierarchyAbove are static in
 * the SF1 map and carry the SF2/SF3 SYPHON.MAP names. */

int32_t iFriendlySolveForYOn2dLine(int32_t x1, int32_t y1, int32_t dx, int32_t dy, int32_t x)
{
    int32_t delta = x - x1;

    if (dx != 0) {
        return y1 + dy * delta / dx;
    }
    return 0;
}


/* SF1 unit: claude_mainb_r16 part 2 of 2 */
/* 0x8008A41C: retail form of the prototype friendly.c edge collector func_80088EE4; no MAP name.
 * sub_8008B410 forwards the object through the scratchpad stack switch. Snapshot its movement,
 * collect up to 32 distinct oriented edges, and classify five 0x6C-byte face groups.
 * Retail also clears the move flags and derives solidity from the object type and flags. */
#ifdef SF_PS1_MATCHING
void FriendlyGobjCollectEdges(void *gobjv)
{
    typedef struct EmVec {
        int32_t vx, vy, vz, pad;
    } EmVec;
    typedef struct EmVertex {
        int16_t x, y, z, pad;
    } EmVertex;
    typedef struct EmFace {
        int32_t count;
        uint8_t *flags;
        int16_t *normalPtr;
        int16_t normal[3];
        int16_t pad;
        EmVertex *verts[4];
    } EmFace;
    typedef struct EmFakeFace {
        struct EmFakeFace *prev;
        struct EmFakeFace *next;
        EmFace face;
    } EmFakeFace;
    typedef struct EmFound {
        EmVec p0;
        EmVec p1;
        EmVec delta;
        EmVec normal;
        int32_t midY;
        int32_t facing;
        uint8_t left, right, pad4A[2];
        uint32_t kind;
        uint8_t pad50[8];
    } EmFound;
    typedef struct EmGroup {
        int32_t flagBit;
        int32_t leftBit;
        int32_t rightBit;
        int32_t facingMin, facingMax, distMin, distMax;
        int32_t unk1C, unk20;
        int32_t count;
        EmFound *faces[16];
        EmFound *best;
    } EmGroup;
    typedef struct EmCollect {
        EmGroup groups[5];
        uint8_t unk21C;
        uint8_t pad21D[3];
        EmVec pos;
        int32_t dir[3];
        uint8_t pad23C[4];
        int32_t vel[3];
        uint8_t pad24C[4];
        EmVec ref;
        EmVec head;
        EmVec chest;
        EmFound found[32];
        int32_t foundCount;
    } EmCollect;
    typedef struct EmMatrix {
        int16_t m[3][3];
        int16_t pad;
        int32_t t[3];
    } EmMatrix;
    typedef struct EmAnim {
        uint8_t pad00[12];
        EmMatrix *frame;
        uint8_t pad10[8];
        EmMatrix **frames;
        uint8_t pad1C[12];
        EmFakeFace *faceList;
    } EmAnim;
    typedef struct EmMove {
        EmVec pos;
        uint8_t pad010[0x50];
        EmVec unk60;
        EmVec unk70;
        uint8_t pad080[0x114];
        uint32_t flags194;
    } EmMove;
    typedef struct EmType {
        uint32_t flags;
        uint8_t pad04[4];
        uint8_t kind;
    } EmType;
    typedef struct EmGobj {
        uint8_t pad00[8];
        EmAnim *anim;
        EmMove *move;
        EmType *type;
    } EmGobj;
    extern EmCollect SfFriendlyEdges_8010D038;
    extern int32_t FriendlyGobjGetReferenceY(EmGobj *gobj, uint8_t useMove);
    extern void sub_80088E58(EmGobj *gobj, EmCollect *c, EmFound *found, uint8_t flag);
    extern void FriendlyGobjAddEdgeWalls(EmGobj *gobj, EmCollect *c, uint8_t flag);
#define EM_CLEAR(bit)                                \
    if (bit) {                                       \
        gobj->move->flags194 &= ~(1 << (bit));       \
    }
#define EM_WHOLE(v) ((v) >= 0 ? (v) >> 12 : -(-(v) >> 12))
    EmGobj *gobj = gobjv;
    EmCollect *c = &SfFriendlyEdges_8010D038;
    EmFakeFace *f;
    EmFace *cf;
    EmFound *found;
    EmVertex **verts;
    EmVec normal;
    EmVec v;
    uint8_t *edgeFlags;
    uint8_t flags;
    uint8_t solid;
    int32_t n, i, j, k;

    c->unk21C = 0;
    c->foundCount = 0;
    EM_CLEAR(c->groups[0].flagBit);
    EM_CLEAR(c->groups[0].rightBit);
    EM_CLEAR(c->groups[0].leftBit);
    EM_CLEAR(c->groups[1].flagBit);
    EM_CLEAR(c->groups[1].rightBit);
    EM_CLEAR(c->groups[1].leftBit);
    EM_CLEAR(c->groups[2].flagBit);
    EM_CLEAR(c->groups[2].rightBit);
    EM_CLEAR(c->groups[2].leftBit);
    EM_CLEAR(c->groups[3].flagBit);
    EM_CLEAR(c->groups[3].rightBit);
    EM_CLEAR(c->groups[3].leftBit);
    EM_CLEAR(c->groups[4].flagBit);
    EM_CLEAR(c->groups[4].rightBit);
    EM_CLEAR(c->groups[4].leftBit);
    c->pos = gobj->move->pos;
    c->head.vx = gobj->anim->frames[8]->t[0];
    c->head.vy = gobj->anim->frames[8]->t[1];
    c->head.vz = gobj->anim->frames[8]->t[2];
    c->head.vy = -c->head.vy;
    c->chest.vx = gobj->anim->frames[2]->t[0];
    c->chest.vy = gobj->anim->frames[2]->t[1];
    c->chest.vz = gobj->anim->frames[2]->t[2];
    c->chest.vy = -c->chest.vy;
    c->ref = c->pos;
    c->ref.vy = FriendlyGobjGetReferenceY(gobj, 0);
    c->dir[0] = gobj->anim->frame->m[0][2];
    c->dir[1] = gobj->anim->frame->m[1][2];
    c->dir[2] = gobj->anim->frame->m[2][2];
    c->dir[1] = -c->dir[1];
    c->vel[0] = gobj->move->unk60.vx + gobj->move->unk70.vx;
    c->vel[1] = gobj->move->unk60.vy + gobj->move->unk70.vy;
    c->vel[2] = gobj->move->unk60.vz + gobj->move->unk70.vz;
    c->vel[0] = EM_WHOLE(c->vel[0]);
    c->vel[1] = EM_WHOLE(c->vel[1]);
    c->vel[2] = EM_WHOLE(c->vel[2]);
    for (f = gobj->anim->faceList; f != NULL; f = f->next) {
        flags = *f->face.flags;
        cf = &f->face;
        if (flags == 0) {
            continue;
        }
        if (f->face.count == 4) {
            edgeFlags = f->face.flags - 1;
        } else {
            edgeFlags = f->face.flags - 12;
        }
        if (*edgeFlags & 8) {
            continue;
        }
        n = cf->count;
        normal.vx = cf->normalPtr[0];
        normal.vy = cf->normalPtr[1];
        normal.vz = cf->normalPtr[2];
        verts = cf->verts;
        for (i = 0; i < n; i++) {
            if (!((flags >> (i * 2)) & 3)) {
                continue;
            }
            if (c->foundCount >= 32) {
                return;
            }
            found = &c->found[c->foundCount];
            k = i + 1;
            if (k == n) {
                k = 0;
            }
            if (normal.vy > 0x800) {
                found->p0.vx = verts[i]->x;
                found->p0.vy = verts[i]->y;
                found->p0.vz = verts[i]->z;
                found->p1.vx = verts[k]->x;
                found->p1.vy = verts[k]->y;
                found->p1.vz = verts[k]->z;
            } else {
                found->p0.vx = verts[k]->x;
                found->p0.vy = verts[k]->y;
                found->p0.vz = verts[k]->z;
                found->p1.vx = verts[i]->x;
                found->p1.vy = verts[i]->y;
                found->p1.vz = verts[i]->z;
            }
            found->delta.vx = found->p1.vx - found->p0.vx;
            found->delta.vy = found->p1.vy - found->p0.vy;
            found->delta.vz = found->p1.vz - found->p0.vz;
            for (j = 0; j < c->foundCount; j++) {
                if (c->found[j].p0.vx == found->p0.vx && c->found[j].p0.vy == found->p0.vy &&
                    c->found[j].p0.vz == found->p0.vz && c->found[j].p1.vx == found->p1.vx &&
                    c->found[j].p1.vy == found->p1.vy && c->found[j].p1.vz == found->p1.vz) {
                    break;
                }
            }
            if (j < c->foundCount) {
                continue;
            }
            v.vx = -found->delta.vz;
            v.vy = 0;
            v.vz = found->delta.vx;
            GTEMath_VectorNormal((uint32_t)&v, (uint32_t)&found->normal);
            found->kind = (flags >> (i * 2)) & 3;
            c->foundCount++;
        }
    }
    solid = 0;
    if (gobj->type->kind == 4 || (gobj->type->flags & 0x1000) || gobj->type->kind == 10 ||
        (gobj->type->flags & 0x8000) || gobj->type->kind == 12) {
        solid = 1;
    }
    c->groups[0].count = 0;
    for (i = 0; i < c->foundCount; i++) {
        sub_80088E58(gobj, c, &c->found[i], solid);
    }
    FriendlyGobjAddEdgeWalls(gobj, c, solid);
#undef EM_CLEAR
#undef EM_WHOLE
}
#endif

/* US 0x80089684, friendly edge selection (Claude ef6). All four wrappers
 * dispatch for side effects in FriendlyGobjPrepareEdgeGroup; no result is consumed.
 * FORCED: shaping_local. The per-item threshold update is dead, but removing
 * it adds a word. The dot helpers use addressable outputs, and the second
 * pass reuses its probe for the selected segment's endpoints. */
#ifdef SF_PS1_MATCHING
void FriendlyGobjSelectGroupEdge(SfEfGobj *gobj, SfEfCollect *c, SfEfGroup *g)
{
    typedef SfEfVec Vec;
    typedef SfEfEdge Edge;
    extern Vec SfFriendlyScratch_8010DDBC;
    extern void CollisionGobjPlaneContactTest(void *gobj, int32_t probe, int32_t height, void *offset, void *pos, void *dir,
                             uint8_t *left, uint8_t *right, void *push);
    SfEfLine edge;
    int32_t facing;
    int32_t dist;
    uint8_t hit;
    uint8_t left, right;
    int32_t index = 0;
    Edge *best;
    Edge *e;
    Edge *it;
    uint32_t pass;
#define DROP()                                                                \
    {                                                                         \
        Edge *t = g->items[index];                                            \
        g->items[index] = g->items[g->count - 1];                             \
        g->items[g->count - 1] = t;                                           \
        g->count--;                                                           \
    }
#define SOLVE(u, v, t) iFriendlySolveForYOn2dLine(best->a.u, best->a.v, best->dir.u, best->dir.v, t)

    best = 0;
    for (; index < g->count;) {
        e = g->items[index];
        sfEfDotWhole(&c->dir, &e->normal, &facing);
        if (facing < g->dotMin || facing > g->dotMax) {
            DROP();
            continue;
        }
        e->dot = facing;
        edge.start = e->a;
        edge.dir = e->normal;
        dist = sfEfPlaneDist(&c->pos, &edge.start, &edge.dir);
        if (dist < g->distMin || dist > g->distMax) {
            DROP();
            continue;
        }
        index++;
    }
    {
        SfEfLine probe;

        for (pass = 0; !best && pass < 2; pass++) {
            for (index = 0; index < g->count; index++) {
                int32_t threshold = 0x7fffffff;

                e = g->items[index];
                edge.start = e->a;
                edge.dir = e->dir;
                if (!pass) {
                    probe.start = c->pos;
                    probe.dir = e->normal;
                    sfEfSegment(&probe, &edge, &hit, 0);
                } else {
                    Vec offset;

                    offset.x = e->normal.z;
                    offset.y = 0;
                    offset.z = -e->normal.x;
                    offset.x = EGSMathFIXMul(offset.x, 40);
                    offset.y = EGSMathFIXMul(offset.y, 40);
                    offset.z = EGSMathFIXMul(offset.z, 40);
                    probe.start.x = c->pos.x - offset.x;
                    probe.start.y = c->pos.y - offset.y;
                    probe.start.z = c->pos.z - offset.z;
                    probe.dir = e->normal;
                    sfEfSegment(&probe, &edge, &hit, 0);
                    if (!hit) {
                        probe.start.x = c->pos.x + offset.x;
                        probe.start.y = c->pos.y + offset.y;
                        probe.start.z = c->pos.z + offset.z;
                        sfEfSegment(&probe, &edge, &hit, 0);
                    }
                }
                if (hit && (!best || e->dot < threshold)) {
                    best = e;
                    threshold = e->dot;
                }
            }
        }
        gobj->move->flags194 &= ~(1 << g->flagBit);
        gobj->move->flags194 &= ~(1 << g->leftBit);
        gobj->move->flags194 &= ~(1 << g->rightBit);
        g->best = best;
        if (best) {
            Vec size;
            int32_t low, high;

            size.x = abs(best->dir.x);
            size.y = abs(best->dir.y);
            size.z = abs(best->dir.z);
            low = 0x7fffffff;
            high = -0x7fffffff;
            for (it = best->head; it; it = it->next) {
                int32_t a, b;

                if (size.x > size.z) {
                    a = it->a.x;
                    b = it->b.x;
                } else {
                    a = it->a.z;
                    b = it->b.z;
                }
                if (a < low)
                    low = a;
                if (b < low)
                    low = b;
                if (a > high)
                    high = a;
                if (b > high)
                    high = b;
            }
            if (size.x > size.z) {
                if (best->dir.x < 0)
                    sfEfSwap(&low, &high);
                probe.start.x = low;
                probe.start.y = SOLVE(x, y, low);
                probe.start.z = SOLVE(x, z, low);
                probe.dir.x = high;
                probe.dir.y = SOLVE(x, y, high);
                probe.dir.z = SOLVE(x, z, high);
            } else {
                if (best->dir.z < 0)
                    sfEfSwap(&low, &high);
                probe.start.x = SOLVE(z, x, low);
                probe.start.y = SOLVE(z, y, low);
                probe.start.z = low;
                probe.dir.x = SOLVE(z, x, high);
                probe.dir.y = SOLVE(z, y, high);
                probe.dir.z = high;
            }
            best->a = probe.start;
            best->b = probe.dir;
            best->dir.x = probe.dir.x - probe.start.x;
            best->dir.y = probe.dir.y - probe.start.y;
            best->dir.z = probe.dir.z - probe.start.z;
            gobj->move->flags194 |= 1 << g->flagBit;
            CollisionGobjPlaneContactTest(gobj, g->probe, (gobj->type->flags & 2) ? 24 : 12, &SfFriendlyScratch_8010DDBC, &best->a, &best->dir,
                         &left, &right, 0);
            if (left) {
                best->left = 0;
            } else {
                best->left = 1;
                gobj->move->flags194 |= 1 << g->leftBit;
            }
            if (right) {
                best->right = 0;
            } else {
                best->right = 1;
                gobj->move->flags194 |= 1 << g->rightBit;
            }
        }
    }
#undef DROP
#undef SOLVE
}
#endif

/* SF1 unit: demo_map_matches part 214 of 270 */
/* Retail 0x8008A0AC, 624 bytes. Builds four-vertex collision walls
 * from collected edges, offsetting each endpoint eight fixed-point units
 * along its normal. Retail selects a 384- or 64-unit wall height from the
 * third argument. Corresponds to prototype friendly.c's unnamed 0x80088BAC
 * helper, whose height is always 64. The collector's retail count and face
 * array are at +36/+40. The 84-byte polygon follows the prototype access
 * layout, including its unknown final word; no independent Data credit.
 * Original helper and local field names remain unknown.
 * Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27,
 * used with the author's permission) as orientation. */
#ifdef SF_PS1_MATCHING
void FriendlyGobjAddEdgeWalls(void *object, void *collector, uint8_t high)
{
    typedef struct SfEdgeVector { int32_t x, y, z, pad; } SfEdgeVector;
    typedef struct SfEdgeFace { SfEdgeVector a, b, unknown20, normal; } SfEdgeFace;
    typedef struct SfEdgeCollector { uint8_t pad00[36]; int32_t count; SfEdgeFace *faces[16]; } SfEdgeCollector;
    typedef struct SfEdgePolygon { int32_t count; SfEdgeVector vertices[4]; int32_t nx, ny, nz, unknown50; } SfEdgePolygon;
    extern uint8_t JoystickGobjShouldCollideWithEdges(void *object);
    extern void CollisionGobjAddFakeFace(uint8_t *, uint8_t *, uint8_t);
    SfEdgePolygon polygon;
    SfEdgeVector a, b, normal, offset;
    SfEdgeFace **edges;
    int32_t i, count;

    if (JoystickGobjShouldCollideWithEdges(object)) {
        count = ((SfEdgeCollector *)collector)->count;
        polygon.count = 4;
        edges = ((SfEdgeCollector *)collector)->faces;
        for (i = 0; i < count; i++) {
            a = edges[i]->a;
            b = edges[i]->b;
            normal = edges[i]->normal;
            offset.x = EGSMathFIXMul(normal.x, 8);
            offset.y = EGSMathFIXMul(normal.y, 8);
            offset.z = EGSMathFIXMul(normal.z, 8);
            a.x += offset.x;
            a.y += offset.y;
            a.z += offset.z;
            b.x += offset.x;
            b.y += offset.y;
            b.z += offset.z;
            polygon.vertices[0] = b;
            polygon.vertices[1] = a;
            polygon.vertices[2] = a;
            polygon.vertices[3] = b;
            polygon.vertices[2].y += high ? 384 : 64;
            polygon.vertices[3].y += high ? 384 : 64;
            polygon.nx = -normal.x;
            polygon.ny = -normal.y;
            polygon.nz = -normal.z;
            CollisionGobjAddFakeFace(object, (uint8_t *)&polygon, 0);
        }
    }
}
#endif


/* SF1 unit: demo_map_matches part 72 of 270 */
/* 0x8008A31C: sub_8008A31C (authored name; counterpart unnamed in both MAPs). Moves items whose state word (+76) is below 2 to the end of the list and shrinks its count, then calls FriendlyGobjSelectGroupEdge with the list as both list and target. Reconstructed from the US retail executable. */
#ifdef SF_PS1_MATCHING
void sub_8008A31C(void *object, void *arg)
{
    SfEfGroup *list = arg;
    SfEfEdge *item;
    int32_t i;

    for (i = 0; i < list->count; i++) {
        item = list->items[i];
        if (item->kind < 2) {
            list->items[i] = list->items[list->count - 1];
            list->items[list->count - 1] = item;
            list->count--;
        }
    }
    FriendlyGobjSelectGroupEdge(object, (SfEfCollect *)list, list);
}
#endif


/* SF1 unit: egs_misc_b part 12 of 28 */
void nullsub_9(void)
{
}

void nullsub_10(void)
{
}

#ifdef SF_PS1_MATCHING
void sub_8008A3BC(void *object, void *scratch)
{
    SfEfCollect *c = scratch;
    FriendlyGobjSelectGroupEdge(object, c, &c->groups[2]);
}
#endif

#ifdef SF_PS1_MATCHING
void sub_8008A3DC(void *object, void *scratch)
{
    SfEfCollect *c = scratch;
    FriendlyGobjSelectGroupEdge(object, c, &c->groups[3]);
}
#endif

#ifdef SF_PS1_MATCHING
void sub_8008A3FC(void *object, void *scratch)
{
    SfEfCollect *c = scratch;
    FriendlyGobjSelectGroupEdge(object, c, &c->groups[4]);
}
#endif


