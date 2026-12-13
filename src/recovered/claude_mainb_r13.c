/* Claude SF1 matcher B round 13 (2026-12-13): clean MAIN matches. Reconstructed from US retail SCUS_942.40, each started from
   its MrSapps/UnfilteredSyphon prototype counterpart where one exists. */
#include "sf/recovered.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations */
#endif

/* 0x80087528: sub_80087528 (prototype text.c func_800862B0, a static with no MAP entry; called by sub_800869EC). String recolour: moves each character's colour 1/8 of the way towards the string's colour, at least one step per channel. The prototype body is taken as-is (dr = s->r; dr -= ch->r; dr /= 8 per channel); the string record is viewed through a block-scope struct #define over the parameter (borderline, same convention as earlier MAIN rows). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/text.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_80087528(void *arg)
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
