# EMD - world sector geometry (SF1)

**Confidence:** high for header, subsector header, vertices and triangle/quad decoding
(`EGSDisplaySortSector`, prototype 0x800CE138); medium for the quad UV rule; the trailing
tables and poly word 3 are not decoded.

## Purpose / where it lives
`WLDEMD.HOG` in every FOG holds one `.EMD` per world **sector**, named by grid cell
(`A2.EMD` .. `M4.EMD`; PARK has 75). The count equals `<LEVEL>.BIN` +0x04 (`gNumSectors`).
Sectors are streamed into the terrain cache by `SetupTerrain` / `TerrainStreamCallback`
(2 KB-aligned HOG blocks); the ones in DLF header +0x38 are preloaded from `DLF.RFF`.
All coordinates are absolute world coordinates (PS1 convention: +Y down).

## Sector header
| Off | Size | Field |
|---|---|---|
| 0x00 | u8 | high nibble: **VRAM page set** the sector's textures come from (0 = `VRAM.HOG`, 1 = `VRAM1.HOG`; `SectorActivated` passes it to `StreamVramPage`); low nibble 3 in all files |
| 0x01 | u8 | 5 or 4 (`03 05` / `03 04` / `13 03` / `03 07` variants seen) - meaning open |
| 0x02 | s16 | runtime: sector index (written by `SectorActivated`); copied to scratch 0x1F8003F7 by `EGSDisplaySortSector` (`0xF0` selects a special depth rule) |
| 0x04 | u32[] | offsets of the subsectors (relative to file start, relocated in place), terminated by `0xFFFFFFFF`, table padded with 0xFF to 0x80 |
| 0x80 | off | **sector light array** (`EGSDisplayGetSectorLightArray` returns it; 0x40 bytes of 0xFF = no lights) |
| 0x84 | off | **rotated collision-box list** `{u32 count; boxes...}` (`EGSDisplayGetSectorRotBoxList`; count 0 in the sampled sectors, area zero-filled to end of file) |
| 0x88 | u32 | **texture-page mask**: bit n set = this sector needs VRAM page n; `SectorActivated` streams every page not yet in `gTexturePageMap` from the set selected by byte 0 |
| 0x9C | u32 | ? (unique per sector, e.g. `0x000D59EA`) |
| 0xA0 | | first subsector |
## Subsector
| Off | Size | Field |
|---|---|---|
| 0x00 | u16 | kind (always 1 in SF1) |
| 0x02 | u16 | index within the sector |
| 0x04 | s16 | polygon count |
| 0x06 | s16 | vertex count |
| 0x08 | s16[4] | bounding rectangle: x_min, z_min, x_max, z_max |
| 0x10 | s16[2] | y_min, y_max |
| 0x14 | u32 | ? (small int, 7..0x11) |
| 0x18 | 12 bytes | zero (runtime) |
| 0x24 | u32 | vertex array offset (relative to subsector) |
| 0x28 | u32 | subsector size (offset of the next one) |
| 0x2C | 16 x npolys | polygons, then zero padding up to the vertex array |
| verts | 8 x nverts | `s16 x, y, z; u16 colour` - colour is RGB555 pre-lit vertex colour (bit 15 kept as flag) |

## Polygon (16 bytes = 4 words)
Vertex references are **vertex index x 3** (byte offsets / 4 into the 12-byte transformed
vertex scratch entries).

| Word | Bits | Triangle | Quad (w0 bit 31 set) |
|---|---|---|---|
| w0 | 0-15 | uv0 | uv0 (top-left of the texture rectangle) |
| w0 | 16-21 | (texture page again) | same |
| w0 | 22-26 | CLUT row: CLUT = (768, 480 + row) | same |
| w0 | 31 | 0 | 1 = quad |
| w1 | 0-15 | uv1 | unused |
| w1 | 16-23 | GPU tpage (low byte: page x/64 + 16*(y/256), semi-transparency, colour depth) | same |
| w1 | 24-31 | v0 x 3 | v0 x 3 |
| w2 | 0-15 | uv2 | bits 0-7: v3 x 3; bits 8-15: rectangle flags |
| w2 | 16-23 | v1 x 3 | v1 x 3 |
| w2 | 24-31 | v2 x 3 | v2 x 3 |
| w3 | | not read by the renderer; **four per-edge bytes**: bits 0-5 a 6-bit value, bits 6-7 a 2-bit edge class, byte n = edge n (byte 3 only on quads). Statistics over all SF1 sectors (159 k polygons, 15 783 distinct words): class bits are set on exactly one edge of most wall polygons (`0xC0`, `0x40`, `0xC00000`, `0x400000`), floors and ceilings carry them on edge 1 (`0x4000` / `0xC000`), 0 = no edge data (mostly walls). Probably collision / edge-adjacency data; reader not traced | same |

Quads are drawn as `POLY_GT4` with an axis-aligned texture rectangle derived from uv0:
width W = 31 (flag bit 3 clear) or 15 (bit 3 set), height H = 63 (bit 0 clear) or 31
(bit 0 set); vertex UVs (v0..v3) are `(u,v) (u+W,v) (u,v+H) (u+W,v+H)`, or mirrored
`(u+W,v) (u,v) (u+W,v+H) (u,v+H)` when bit 1 is set. Vertex order is the PS1 strip order
(0-1-2, 1-3-2). Triangles are `POLY_GT3`. Texture pages 0-5 / 16-21 are remapped like the
VRAM pages ([VRAM.md](VRAM.md)).

## Which texture a polygon sees
Polygon tpages are physical VRAM pages (6-15, 22-31). The page mask at +0x88 is in
*logical* page numbers: bit `n` = HOG block `TPnn`, and logical pages 0-5 / 16-21 are
uploaded to physical pages 6-11 / 22-27 (`VramSwap`). Over all 20 SF1 levels the mask is
exactly the set of pages the sector's polygons use under that remap: never both `n` and
`n + 6`, no unused bits. So, while a sector is active, physical page `P` holds logical
`P - 6` if that bit is in the mask, otherwise logical `P`; a logical page comes from
`VLF.RFF` when resident there (VLF mask), else from the `VRAM.HOG` / `VRAM1.HOG` named by
byte 0. All SF1 world polygons are 8-bit with u < 128 (one page). `gltf.py world` builds
this per-sector VRAM and writes one PNG per distinct (page image, CLUT) pair - PARK: 75
sectors, 40 783 triangles, 40 textures.

Vertex colours are pre-lit RGB555; the GPU modulates texels by `colour / 128`, so exports
write `COLOR_0 = min(1, c8 / 128)` (over-bright values are clipped).

## Tools
`python docs/formats/tools/gltf.py world WLDEMD.HOG --vlf VLF.RFF --vram VRAM.HOG --vram1 VRAM1.HOG -o level.gltf [--obj]`
(textured glTF with one node per sector, or OBJ + MTL with the same PNGs);
`python docs/formats/tools/models.py obj --hog WLDEMD.HOG -o level.obj` (whole level, verified to
give a coherent top-down layout for PARK) or `models.py info/obj FILE.EMD`.

## Open questions
- Light-array entry layout (EGSDisplaySectorLight), rot-box layout, header byte 1 and 0x9C.
- Subsector +0x14 and the meaning of the poly word 3 edge bytes - check
  `EGSDisplayLOSSectorPolys`, `CollisionGobjUpdate`, `gSectorsCollidedArray`.
