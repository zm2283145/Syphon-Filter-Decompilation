# GMD and HMD - object and character models (SF1)

**Confidence:** high (GMD: `EGSDisplaySortGMD` 0x800C9560; HMD: `EGSAnimHMDLink`
0x800C66B0, `EGSAnimHMDCreate`, layout verified on every PARK model); HMD skeleton and
bind pose resolved from `EGSAnimHMDLink` / `EGSDisplayHAnimate`; HMD animation side in [ANIM.md](ANIM.md).

Neither is the Sony HMD/TMD format; both are Eidetic formats. Models live in the
**perm HOG** inside `DLF.RFF` ([RFF.md](RFF.md)) and are fetched by name
(`LevelGetModel`, `LevelGetHMDModel`, `LevelLoadHMD`). Names ending in `D` are damaged
variants (`BOMBD`, `UPLINKD`), names starting with `X` are low-detail versions
(`XOLT45`, `TERROX`, `XEST`). Textures come from the level VRAM pages ([VRAM.md](VRAM.md)).

---
## GMD - rigid model ("G" model, drawn by `EGSDisplaySortGMD`)

| Off | Size | Field |
|---|---|---|
| 0x00 | u32 | flags (0x7B in all SF1 files) |
| 0x04 | u16 | triangle count |
| 0x06 | u16 | vertex array offset |
| 0x08 | u16 | normal array offset |
| 0x0A | s16[6] | bounding box: x_min, y_min, z_min, x_max, y_max, z_max |
| 0x16 | u16 | 0 |
| 0x18 | 16 x n | triangles |

Triangle:

| Word | Bits | Meaning |
|---|---|---|
| w0 | 0-15 | uv0 |
| w0 | 16-23 | texture page byte (`(tp & 0xF) < 6` -> +6 remap) -> GPU tpage |
| w0 | 24-30 | CLUT row, CLUT = (768, 480 + row) |
| w0 | 31 | semi-transparent (sets GPU code bit 0x02000000) |
| w1 | 0-15 / 16-31 | uv1 / uv2 |
| w2 | 0-7, 8-15, 16-23 | vertex indices v0, v1, v2 |
| w2 | 24-30 | draw class: 0 = drawn only with display flag 0x10, 1 = skipped with display flag 0x80 (detail / LOD switches) |
| w2 | 31 | vertex format: 1 = packed 32-bit vertices, 0 = 8-byte SVECTOR vertices |
| w3 | 0-7, 8-15, 16-23 | normal indices n0, n1, n2 |

Packed vertex (u32): `x = s10(bits 0-9)`, `y = s10(bits 10-19)`, `z = s12(bits 20-31)`.
Normal (u32): `s8 x, s8 y, s8 z, pad`, 64 = 1.0 (the code shifts to 4096 = 1.0).
All SF1 GMDs use packed vertices. Triangles are emitted as `POLY_GT3` lit by the GTE
(colour 0xFFFFFF, or green 0x00FF00 in the infrared/night-vision mode).

---
## HMD - hierarchical (segmented) character model

| Off | Size | Field |
|---|---|---|
| 0x00 | u32 | flags: 0x48000000; bit 0 set = vertex references use stride 8 instead of 12 (low-detail `X` models) |
| 0x04 | u32 | part (bone) count (15 for all humans) |
| 0x08 | u32 | polygon area size in **words** |
| 0x0C, 0x10 | u32 | 0 |
| 0x14 | u32 | offset of the per-part bounding boxes (= end of the part records) |
| 0x18 | u32 | 0 |
| 0x1C | char[8] | model name (`gabe`, `terrox`) |
| 0x24 | 16 x n | triangles (n = size_words / 4) |
| 0x24 + size_words*4 | | part records |
| bbox_off | 2 x 16 x parts | per part: `s32 min[3], pad; s32 max[3], pad` (pad = 0xCDCDCDCD) |

Triangle (16 bytes): `u8 u0, v0; u16 clut; u8 u1, v1; u16 tpage; u8 u2, v2;
u16 a, b, c` - `clut` and `tpage` are real GPU halfwords; `a/b/c` are byte offsets into
the transformed-vertex buffer (vertex index x 12, or x 8 with flag bit 0). Vertex indices
are global: parts' vertices are concatenated in part order.

Part record (variable size, first word = size):

| Off | Size | Field |
|---|---|---|
| 0x00 | u32 | record size |
| 0x04 | u32 | 0x218 (constant) |
| 0x08 | u32 | vertex triplets (vertices / 3, rounded up) - `gHMDVertTriplets` |
| 0x0C | u32 | same |
| 0x10 | s16[9] | 3x3 matrix, 4096 = 1.0, stored transposed (`EGSAnimHMDLink` reads it column-wise) |
| 0x22 | s16[3] | joint offset from the parent joint |
| 0x28 | char[12] | part name (`Head`, `LeftFoot`, ..., `Chest`, `Hips`) |
| 0x34 | u16 | vertex count |
| 0x36 | u16 | normal count (= vertex count) |
| 0x38 | s16 | parent part index, -1 = root (`Hips`) |
| 0x3A | s16 | 0 |
| 0x3C | u32 | runtime: frame pointer |
| 0x40 | u32 | offset (from file start) of this part's normal array |
| 0x44 | 8 x nv | vertices `s16 x, y, z, pad`, local to the joint |
| 0x44+8nv | 8 x nv | normals `s16 x, y, z, pad` (4096 = 1.0) |

### Skeleton, part matrices and bind pose (resolved)
`EGSAnimHMDLink` (retail 0x800CBF44) builds one `EGSFrame` per part: the 3x3 at +0x10 is read
column-wise into a PS1 `MATRIX` (`m[r][c] = file[c*3 + r]`), the offset at +0x22 is copied
**unchanged** into the frame translation, and each frame is linked to its parent
(`EGSFrameLinkParent`; the root `Hips` is linked to the actor's frame).
`EGSFrameUpdateHierarchyDown` (0x800C7628) then composes `world = parent * local` with
`CompMatrixLV` (R = Rp * Rl, t = Rp * tl + tp), and the GTE draws `world * vertex`.

That file state is never shown, however: `EGSDisplayHAnimate` overwrites the rotation of
every keyed part with `R = Ry * Rx * Rz` from the animation angles (`sub_800D1608`,
sin/cos table at 0x801103F8: low half sin, high half cos, 4096 = 360 degrees) and, on the
first frame (tag 1), the translation with the animation's own offset `(x, -y, z)`. An upper
(`UPR`) plus a lower (`LWR`) animation key all 15 parts (0x2B2D | 0x54D2 = 0x7FFF).
Consequences, verified on every PARK / PARK2 character and all 151 PCHAN animations:
- **Vertex space = all angles zero.** With identity rotations and offsets `(tx, -ty, tz)`
  the parts form an arms-down standing figure (Gabe 207 units tall, feet 107 below the hip
  joint); posed with any animation the limbs stay attached and walk cycles bend the knees
  backwards with the character facing +Z.
- The **offsets in the file are stored +Y up**: the animations' first-frame offsets equal
  `(tx, -ty, tz)` within a unit (Head file `(0, 52, 4)` -> anim `(0, -51, 3)`). Z is *not*
  negated (the earlier `(tx, -ty, -tz)` rule only looked right because the Z offsets are a
  few units); the `Hips` offset (e.g. `(1, 3, -25)`) is ignored - the root is placed by the
  actor / root motion.
- The **part matrices** are the modelling tool's joint orientations (identity except the
  upper arms: `LeftUpArm` = Rz(+90), `RightUpArm` ~ Rz(-90), small tilts on `RightUpLeg`,
  `Hips` = Ry(180) on HANS). They only matter between `EGSAnimHMDLink` and the first
  animation frame, so exporters should ignore them.

`docs/formats/tools/gltf.py char` exports this skeleton (joint translations above, identity
bind rotations, one joint per vertex) as a skinned glTF 2.0 mesh with the animations.

## Tools
`python docs/formats/tools/models.py info|obj FILE.GMD FILE.HMD -o OUTDIR` (OBJ, rest pose).
`python docs/formats/tools/gltf.py char FILE.HMD --anims PCHAN.HOG --vlf VLF.RFF --common COMMON -o X.gltf`
(skinned glTF with skeleton, animations and PNG texture pages) and
`gltf.py model FILE.GMD ... -o DIR` (rigid glTF). `gltf.py check X.gltf` re-parses an export
(buffer ranges, NaN, bounds, skin, animation key counts).

## Textures of models
HMD polygons carry real GPU tpage/CLUT halfwords; every SF1 character uses 8-bit pages 14,
15 or 30 with CLUT rows (768, 490) / (768, 510), all resident in `VLF.RFF`. GMD objects use
pages 12/13/28 with CLUT row 31: those are the common TIMs of `COMMON\SPFX.HOG` /
`INTRFACE.HOG`, which the game uploads after the VLF (their CLUTs replace ZCLUT rows 3 and
31, which differ in the VLF). All model UVs are below 128, i.e. inside one 64-halfword page.

## Open questions
- Resolved: joint offsets / part matrices (see "Skeleton" above).
- GMD flags value 0x7B; other values in SF2/SF3?
