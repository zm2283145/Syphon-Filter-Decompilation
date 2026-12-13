/* Claude match-main round 11 (2026-12-13): FORCED MAIN matches from US retail SCUS_942.40. Every routine here carries
   forcing constructs (flagged forced_match in config/ps1_matching.json, marked "FORCED:" in the body). */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x80086EA0: TextReplaceString (prototype SIPHON.MAP name, text.c; the existing external binding becomes this definition). Swaps new text into a live string while keeping its position: looks the string up by handle (retail calls SfTextLookupStringHandle where the prototype indexes the table inline), returns 0xFFFF when it is missing, expired or has no characters; lays the characters out (space +4, tab +25, newline back to the first x one line down, %-escapes through sub_8008798C, glyphs through sub_800876F0), deletes surplus sprites, adds and colours missing ones (retail no longer re-stores y there), refreshes the string (sub_800835C8), stores the byte checksum and returns checksum << 8 | handle byte. FORCED (asm_barrier): one empty asm taking the spilled handle and the low checksum byte reproduces retail's order at the return (handle reload and shift before the serial byte store); best natural form 186/189 (the (uint16_t) return cast without the barrier). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/text.c, used with the author's permission) as orientation; Copilot draft round188-text-replace.c compared. PS1-only: the body builds only for PS1 matching; the host keeps its draft stand-in (moved to tools/host_compat/main_b_calls.c). */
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
    extern int32_t sub_8008798C(char *, SfTrChar *);
    extern uint8_t sub_800876F0(int32_t, SfTrChar *, int32_t);
    extern void sub_800835C8(SfTrString *);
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
                    x += sub_8008798C(&str[i], ch);
                    if (str[i] == 'l' || str[i] == 'r' || str[i] == 's') {
                        i++;
                    }
                } else {
                    x += sub_800876F0(c, ch, s->flags >> 7);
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
    sub_800835C8(s);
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
