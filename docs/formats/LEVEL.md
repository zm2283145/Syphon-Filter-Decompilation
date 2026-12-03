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
| 0x2C | u32 | ? | small int |
| 0x34.. | | | per-sector 8-byte records (not decoded) followed by the tables above |

### Model info (0x14 bytes)
| Off | Field |
|---|---|
| 0x00 | u32 object class id |
| 0x04 | off -> model file name (written `NAME.TMD` / `NAME.HMD`; the loader looks the model up in the perm HOG, where TMD names exist as `.GMD`) |
| 0x08 | 0 |
| 0x0C | off -> second (damaged-state) model name |
| 0x10 | 0 |

### Game object (0x4C bytes)
| Off | Field | Read by |
|---|---|---|
| 0x00 | u32 class / model index | `LevelGameObjectIsInvisibleClass` |
| 0x04 | `MATRIX`: s16 m[3][3] (4096 = 1.0), pad, s32 t[3] at +0x18 | `LevelGetGameObjectMatrix` (32 bytes) |
| 0x18 | s32 x, y, z start position | `LevelGetGameObjectStartPosition` |
| 0x28 | path info | `LevelGetPathInfo` |
| 0x2C | off -> path (0 = none) | `LevelGetPathInfo`, relocated by INIT |
| 0x30 | u32 (sector?) | |
| 0x34 | u32 | passed to `GameCameraActivateAndDisplay` for the player object |
| 0x38-0x4B | | not decoded |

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
