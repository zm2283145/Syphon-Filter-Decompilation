# VRAM pages - VRAM.HOG / VRAM1.HOG / VLF.RFF / ZCLUT (SF1)

**Confidence: high** for layout and placement (`ENTEROverlay`, `VramSwap`,
`StreamVramPage`); medium for the page-swap policy.

World/level textures are not stored as TIMs. The level's texture memory is prepared on
the PC and shipped as raw VRAM rectangles of one texture page each
(64 x 256 halfwords = 32 768 bytes = 128 x 256 8-bit texels or 256 x 256 4-bit texels).
Model/world polygons address them with ordinary GPU tpage/CLUT words.

## VRAM map used by SF1
| Area | Content |
|---|---|
| x 0-383 (pages 0-5, both rows) | display/draw frame buffers |
| x 384-1023, y 0-255 (pages 6-15) | texture pages |
| x 384-1023, y 256-511 (pages 22-31) | texture pages |
| (768, 480) 256 x 32 | CLUT strip (`ZCLUT`): 32 rows of 256-colour (or 16 x 16-colour) palettes |
| x 896-1023 | also used by the TIMs from `INTRFACE/SPFX/TITLE/MENU.HOG` (they carry their own VRAM position) |

Page number `n` -> `x = (n & 15) * 64`, `y = (n >> 4) * 256`.

## VRAM.HOG / VRAM1.HOG
HOG ([HOG.md](HOG.md)) with 33 blocks:

| Block | Size | Content |
|---|---|---|
| `TP00.BIN` .. `TP31.BIN` | 32768 each | raw page `n` (64x256 halfwords, row-major) |
| `ZCLUT.BIN` | 16384 | CLUT strip for (768, 480, 256, 32) |

All 33 blocks are present even if unused (zero filled). `VRAM1.HOG` is a second,
alternative page set (present in 9 of 20 levels). The CD position of every page of both
HOGs is kept in `gVRAMMap[hog*33 + page]`; `StreamVramPage(page, hog)` issues a 16-sector
`StreamRequest` and the completion callback `VramSwap` uploads it with `LoadImage`.
Pages `TP00`-`TP05` (and 16-21) cannot live at their own position (frame buffer); they are
alternates that are swapped into pages 6-11 (22-27): `VramSwap` targets `page+6` and marks
`gTexturePageMap` for the page it replaces as not loaded.

`CUT\BUFFERn.DUM`, `EOL\BUFFERn.DUM`, `SOL\BUFFERn.DUM` (1 067 008 bytes each) are byte
copies of a VRAM HOG used only as disc filler.

## VLF.RFF
The level's resident pages + CLUT, uploaded once at level start. Layout in
[RFF.md](RFF.md#vlfrff---resident-texture-pages).

## Tools
`python docs/formats/tools/vram.py --vlf VLF.RFF [--hog VRAM.HOG] --png vram.png`
(`--page8 N --clut-y Y` renders one 8-bit page through a CLUT row).

## Open questions
- Which CLUT row each page/polygon uses is decided by the model/sector polygon data
  ([EMD.md](EMD.md), [MODELS.md](MODELS.md)); not tabulated here.
- Resolved: each world sector names its page set (EMD byte 0 high nibble: 0 = VRAM, 1 = VRAM1) and its page mask (EMD +0x88); `SectorActivated` streams the missing pages when the sector becomes active ([EMD.md](EMD.md)).
