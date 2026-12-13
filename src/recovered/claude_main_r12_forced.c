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

/* 0x800410D0: sub_800410D0 (prototype interface.c func_8004146C, a static with no MAP entry). Radar zoom animation step: hides the target cursor when the mode shows no radar; steps the zoom level (sub_80040B50) and at its ends removes/adds the radar and its gauge lines; then lays out the radar frame quads, centre arrow and grid lines for the level, the gauge lines from the meter origins and the weapon icons and rounds/countdown text. Same as the prototype. FORCED (shaping_local): FORCED: the radar point helper SfRdRadarXY (main_a_inline.h) keeps the prototype's never-referenced 8-byte leftover block; best natural 458/472 (frame only). Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/interface.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
uint8_t sub_800410D0(uint8_t active)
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
    extern uint8_t sub_80040B50(uint8_t active, int32_t *level);
    extern void sub_80040FDC(SfRdLine *lines, int32_t n, int32_t color, int32_t semi);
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
    if (!sub_80040B50(active, level)) {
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
        sub_80040FDC(sfLinesB_, 4, 0xE77E6B, 1);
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
    line->xy0 = SF_RD_XY(-182, -94);
    line->xy1 = SF_RD_XY(-182, lvl * 30 / 12 - 94);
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
    y = 91;
    for (i = 0; i < 23; i++) {
        sfSetMultiXY_(&sfIcons_[i], x, y);
    }
    sfMoveString_(sfRoundsText_, x - 15, y + 3);
    if (sfCountdownText_ != 0xFFFF) {
        sfMoveString_(sfCountdownText_, -153, 130 - lvl * 80 / 12);
    }
    return 1;
}
#endif

/* 0x8003C0B0: sub_8003C0B0 (prototype interface.c func_8003C724, a static with no MAP entry). Places an NPC's radar blip: clamps the radar position to the current zoom extent, sets the four corners of the NPC box (eight when the NPC is the player's target in target mode, the extra four on the target box) through the radar centre offset, and for an NPC whose word is at least 0xE66 builds the direction arrow from the bearing +-0xAA clipped to the radar edge. Same as the prototype; the corner switch uses the retail jump table at 0x80011CD8 (rodata slot). FORCED (shaping_local): FORCED: the radar point helper SfRdRadarXY (main_a_inline.h) keeps the prototype's never-referenced 8-byte leftover block; best natural 337/410. Reconstructed from US retail with MrSapps/UnfilteredSyphon (upstream 8950f27, src/main/interface.c, used with the author's permission) as orientation. PS1-only. */
#ifdef SF_PS1_MATCHING
void sub_8003C0B0(int32_t slot, SfRdVec *pos)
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
