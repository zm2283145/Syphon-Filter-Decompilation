# Level tables - <LEVEL>.BIN (world bin) and <LEVEL>.DAT (levdata) (SF1)

**Confidence:** header fields of the BIN: high (relocation code in INIT.OVL at prototype
0x80145F98); record contents: partial; DAT: only the fields the code was seen reading.

Both exist as stand-alone FOG members and, byte-identical for their used length, inside
`DLF.RFF` ([RFF.md](RFF.md)). Offsets inside the BIN are relative to the BIN start and are
relocated in place at load. Unused/padding words are filled with `0xCACACACA` (the engine's
own fill pattern) or `0xCDCDCDCD`.

## <LEVEL>.BIN - `gWorldBin`

| Off | Field | Global set by INIT | Meaning |
|---|---|---|---|
| 0x00 | u32 | - | ? (e.g. `0x00980512`) |
| 0x04 | u32 | `gNumSectors` | number of world sectors (= blocks in `WLDEMD.HOG`) |
| 0x08 | u32 | `gLevelGameObjCount` | number of placed game objects |
| 0x0C | u32 | `gLevelUniqueGameObjCount` | number of model-info records |
| 0x10 | off | `gameObjectsModelInfo` | model-info records, 0x14 bytes each |
| 0x14 | off | `gameObjectsInfo` | game-object records, 0x4C bytes each |
| 0x18 | off | `objActivationList` | per sector `{u32 count; off list}`; list entries are object indices, turned into object pointers |
| 0x1C | u32 | `gPlayerOffset` | index of the player object |
| 0x20 | u32 | `gNPCGeneratorCount` | number of NPC generators |
| 0x24 | off | `generatorInfo` | 0x10-byte records (`+4` u8 count, `+8` off -> off[count], `+0xC` off); each is passed to `NPCInitTerrainGenerator` |
| 0x28 | off | `generatorActivationList` | per sector `{u32 count; off list}` |
| 0x2C | u32 | - | number of 8-byte position records at 0x34 |
| 0x30 | u32 | - | 0 |
| 0x34 | 8 x n | - | position records `s16 x, y, z; u16 0xCACA` (5 in PARK; restart/checkpoint positions - **unverified**) |
| .. | | | path node area (see below), then the tables above |

### Model info (0x14 bytes)
| Off | Field |
|---|---|
| 0x00 | u32 object class id |
| 0x04 | off -> model file name (written `NAME.TMD` / `NAME.HMD`; the loader looks the model up in the perm HOG, where TMD names exist as `.GMD`) |
| 0x08 | 0 |
| 0x0C | off -> second (damaged-state) model name |
| 0x10 | 0 |

### Game object (0x4C bytes)
Field meanings from `LevelCreateGOBJ` / `LevelGet*` (INIT.OVL, prototype 0x801463A4) and
from comparing all 248 PARK records:

| Off | Field | Evidence |
|---|---|---|
| 0x00 | u32 model-info index (x 0x14 into model info) | `LevelCreateGOBJ` |
| 0x04 | `MATRIX`: s16 m[3][3] (4096 = 1.0), pad, s32 t[3] at +0x18 | `LevelGetGameObjectMatrix` copies 32 bytes |
| 0x18 | s32 x, y, z start position | `LevelGetGameObjectStartPosition` |
| 0x24 | u32 behaviour flags (NPCs: 0x10C, 0x8104, 0x8307...; 0 for props) | data |
| 0x28 | u32 path parameter (NPC patrol mode / speed class: 0x02, 0x0C, 0x32, 0x50, 0x63) | `LevelGetPathInfo` returns it |
| 0x2C | off -> first path node, 0 = none (relocated by INIT) | `LevelGetPathInfo` |
| 0x30 | s32 reference id (-1 = none) used by `ObjectMatchToRefID*` | data (bombs 3..6, CHEMO 0..3) |
| 0x34 | runtime: pointer to the created GOBJ (0 on disc) | `LevelCreateGOBJ` writes through it |
| 0x38 | u16 1 / 0, u16 class sub-type (0x0F bombs, 0x01 people, 0x04 dish) | data |
| 0x3C | u16 0xFFFF, u16 hit points | 100 NPCs, 250 bombs, 300 CHEMO, 400 dish |
| 0x40 | u16 max hit points, u16 0xFFFF | data |
| 0x44 | u32 0 | |
| 0x48 | u16 0, u16 0xCACA pad | |

Class-specific behaviour is in the `*ObjInit` functions of INIT.OVL (`DOORObjInit`,
`PICKUPObjInit`, ...) and, in SF2/SF3, the `OBJ_*.BNR` modules.

### Path nodes (12 bytes)
`s32 x; s32 z; u8 node index; u8 next / branch (0xFF = none); u8 flag; u8 0xCA` - an XZ
patrol graph (no Y). Object +0x2C points at its first node. **Confidence: medium-low**
(layout from the data; reader is `MovementGobj*` / NPC path code, not traced).
## <LEVEL>.DAT - `levdata` (0x800-byte global, `gLevData`)
| Off | Type | Use |
|---|---|---|
| 0x01 | u8 | terrain fog parameter (`EGSDisplaySetTerrainFog(.., levdata[1])`) |
| 0x02 | s16 | terrain fog distance (0 -> 0x7FF) |
| 0x04 | array | sniper zones (`SniperInit`, `SniperUpdate`) |
| 0x08-0x0A | u8 x3 | player animation set selection (`LoadPlayerAnimations`) |
| 0x0B | u8 | `SetupTerrain` mode |
| 0x4C | s16 | `TargetInit`, `SniperShoot` |
| 0x4E, 0x50 | s16 | collision X/Z extents (`EGSDisplaySetCollideXZ`) |
| 0x52 | s16 | `NPCActivationOK` |
| 0x54 | s16 | fog scrim (`GameCameraScrimInit`) |
| 0x78 | u32 | `TerrainGetOriginalId` |
| 0x7C | u32 | starting sector of the player (`gGabeSector`), saved in continues |

## Open questions
- Remaining object-record fields, the per-sector table at BIN +0x34, the rest of levdata.
  The object classes are dispatched by the `*ObjInit` functions in INIT.OVL
  (`DOORObjInit`, `PICKUPObjInit`, ...) - their field reads would complete the record.
