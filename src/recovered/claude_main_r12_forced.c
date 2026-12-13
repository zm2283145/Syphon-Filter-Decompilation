/* Claude match-main round 12 (2026-12-13): FORCED MAIN routines (see each row's forced_match and the FORCED: comments), each
   started from its MrSapps/UnfilteredSyphon prototype counterpart. */
#include "sf/recovered.h"
#include "sf/main_a_retail.h"
#include "sf/main_a_inline.h"
#ifdef _MSC_VER
#pragma warning(disable: 4210) /* block-scope declarations mirror the original unit */
#pragma warning(disable: 4244) /* narrowing stores mirror the original byte and halfword writes */
#endif

/* 0x8003E2D4: sub_8003E2D4 (prototype interface.c func_8003E894, a static with no MAP entry). Radar heading marks: rotates the player's flat facing by the radar matrix (ApplyMatrixLV), builds the player arrow (SfInterfaceChasePoly) from it through the radar centre offset, and places up to two compass letter quads (SfRadarBlipPolys) from the heading table SfCompassRects, parking the unused one. Same as the prototype. FORCED (shaping_local): FORCED: the radar point helper SfRdRadarXY (main_a_inline.h) keeps the prototype's never-referenced 8-byte leftover block, which only reserves retail's frame bytes; best natural 253/259 (frame only). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/interface.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_8003E2D4(SfRdMatrix *m)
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
