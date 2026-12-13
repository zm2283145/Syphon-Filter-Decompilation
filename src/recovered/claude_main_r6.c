/* Claude match-main round 6 (2026-12-13): MAIN routines reconstructed from US retail SCUS_942.40.
   Kept in its own translation unit so block-scope views do not collide with the earlier rounds. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x800C31E8: GetVoiceVolume (prototype MAP name, shape 1.000; UnfilteredSyphon snddrv.c). Computes a tone's left/right SPU volume from the VAB header, program and tone attributes and a (volume, pan) pair: level and pan position from the larger of the two inputs, then 127-scaled products of the header, program, tone and level volumes and three successive 64-centred pan attenuations. The program index is a signed 16-bit parameter, as retail sign-extends it (sll/sra) before indexing; main_b.h is corrected accordingly in the same batch. --expand-div for the checked divisions. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, used with the author's permission) as orientation. PS1-only: the body builds only for PS1 matching (it reads retail layouts through 32-bit pointer views); host builds keep their existing stand-in. */
#ifdef SF_PS1_MATCHING
void GetVoiceVolume(uint32_t vab, int16_t prog, int16_t tone, int16_t vol, int16_t pan, int16_t *left, int16_t *right)
{
    typedef struct SfGvHdr {
        uint8_t pad00[24];
        uint8_t mvol;
        uint8_t pan;
        uint8_t pad1A[6];
    } SfGvHdr;
    typedef struct SfGvProg {
        uint8_t tones;
        uint8_t mvol;
        uint8_t prior;
        uint8_t mode;
        uint8_t mpan;
        uint8_t reserved0;
        int16_t attr;
        uint32_t reserved1;
        uint32_t reserved2;
    } SfGvProg;
    typedef struct SfGvTone {
        uint8_t prior;
        uint8_t mode;
        uint8_t vol;
        uint8_t pan;
        uint8_t pad04[28];
    } SfGvTone;
#define hdr ((SfGvHdr *)(uintptr_t)vab)
    int16_t level;
    int16_t pos;
    SfGvProg *progs;
    SfGvTone *tones;
    uint32_t v, l, r;

    if (pan < vol) {
        level = vol;
        if (vol == 0) {
            vol = 1;
        }
        pos = (pan << 6) / vol;
    } else {
        level = pan;
        if (pan == 0) {
            pan = 1;
        }
        pos = 0x7F - vol * 63 / pan;
    }
    progs = (SfGvProg *)(hdr + 1);
    tones = (SfGvTone *)((uint8_t *)progs + (progs[prog].reserved1 * 0x200 + 0x800));
    v = (hdr->mvol << 7) + hdr->mvol;
    v = (uint32_t)(v * progs[prog].mvol) / 127;
    v = (uint32_t)(v * tones[tone].vol) / 127;
    v = (uint32_t)(v * level) / 127;
    if (hdr->pan <= 64) {
        l = v;
        r = v * hdr->pan >> 6;
    } else {
        l = v * (0x7F - hdr->pan) >> 6;
        r = v;
    }
    if (progs[prog].mpan <= 64) {
        r = r * progs[prog].mpan >> 6;
    } else {
        l = l * (0x7F - progs[prog].mpan) >> 6;
    }
    if (tones[tone].pan <= 64) {
        r = r * tones[tone].pan >> 6;
    } else {
        l = l * (0x7F - tones[tone].pan) >> 6;
    }
    if (pos <= 64) {
        r = r * pos >> 6;
    } else {
        l = l * (0x7F - pos) >> 6;
    }
    *left = l;
    *right = r;
#undef hdr
}
#endif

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
