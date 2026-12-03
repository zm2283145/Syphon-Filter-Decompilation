# TIM - Sony standard image (all games)

**Confidence: high.** Standard PsyQ TIM (`GsGetTimInfo` / `LoadImage`); not re-derived.

Header `u32 0x10`, `u32 flags` (bits 0-2 pixel mode: 0 = 4 bpp, 1 = 8 bpp, 2 = 16 bpp,
3 = 24 bpp; bit 3 = CLUT present), then optional CLUT block and image block, each
`{u32 length; u16 x, y, w, h; data}` with x/w in VRAM halfwords.

## Where TIMs appear in SF1
| Container | Count | Notes |
|---|---|---|
| `COMMON\INTRFACE.HOG` | 86 | HUD, fonts, radar, item icons (8 bpp, VRAM x 896+) |
| `COMMON\SPFX.HOG` | ~115 | particle / effect sprites |
| `COMMON\TITLE.HOG` | 4 | title-menu captions |
| `MENU.HOG` (each FOG) | 13-ish | inventory weapon pictures, level map (`MAP1.TIM`) |

All 475 TIM blocks on the SF1 disc parse with the standard layout; every one carries its
own VRAM position and CLUT position (CLUTs at y 480-511, x 768+).
The first two HOGs are linked into RAM in the prototype map as `gINTRFACEHog`
(0x80150000) and `gSPFXHog` (0x801781C0) - loaded as whole images, then uploaded.

World/model textures are **not** TIMs - see [VRAM.md](VRAM.md).

## Tools
`python docs/formats/tools/tim.py FILE.HOG --png OUTDIR`.
