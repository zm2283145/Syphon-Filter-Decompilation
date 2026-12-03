# Level tables - <LEVEL>.BIN (world bin) and <LEVEL>.DAT (levdata)

**Tool:** `docs/formats/tools/level.py` dumps both files (and the SF2/SF3 common table files)
to JSON; `--check` parses every given file and reports what it found. The same tool and the
same layouts apply to SF1, SF2 and SF3; the differences are listed per game below.

**Confidence:** BIN header, model info, object record framing, paths, activation lists and
generators: high (INIT.OVL `LevelLoadWorldBin` relocation code, `LevelCreateGOBJ`,
`SetupGameObjects`, `LevelGetPathInfo`, `PathGetPoint`, `npcMovementGobjSetPathEndPoints`;
every BIN of SF1 (19), SF2 disc 1 (29) and the extracted SF3 levels (4) parses). Individual
object parameter words: medium (named from data). SF2/SF3 DAT section stream: high - the
parser reproduces the engine reader exactly and every SF2/SF3 DAT and every common table file
is consumed to its padding byte. SF1 levdata header: medium.

Both files exist as stand-alone FOG members and, byte-identical for their used length, inside
`DLF.RFF` ([RFF.md](RFF.md)). Offsets inside the BIN are relative to the BIN start and are
relocated in place at load. Fill patterns: `0xCA` (BIN pads), `0xCD` (DAT tail), `0x4B` (SF1 DAT).

## <LEVEL>.BIN - `gWorldBin`

### Header
SF1 (0x2C bytes; prototype `SIPHON.MAP` globals):

| Off | Field | Global |
|---|---|---|
| 0x00 | u32 version stamp (`0x00980512`) | - |
| 0x04 | u32 number of world sectors (= blocks in `WLDEMD.HOG`) | `gNumSectors` |
| 0x08 | u32 number of game objects | `gLevelGameObjCount` |
| 0x0C | u32 number of model-info records | `gLevelUniqueGameObjCount` |
| 0x10 | off model info (0x14 bytes each) | `gameObjectsModelInfo` |
| 0x14 | off game objects (0x4C bytes each) | `gameObjectsInfo` |
| 0x18 | off object activation list | `objActivationList` |
| 0x1C | u32 index of the player object | `gPlayerOffset` |
| 0x20 | u32 number of NPC generators | `gNPCGeneratorCount` |
| 0x24 | off generators (0x10 bytes each) | `generatorInfo` |
| 0x28 | off generator activation list | `generatorActivationList` |
| 0x2C | path area (paths, see below) runs from here to the model info | - |

SF2 / SF3 (0x30 bytes + hotbox bitfield; SF2 prototype `SYPHON.MAP`, `LevelLoadWorldBin`
0x8015AF4C):

| Off | Field | Global |
|---|---|---|
| 0x00 | u32 version stamp (`0x00990318`) | - |
| 0x04 | u32 sectors | `gNumSectors` |
| 0x08 | u32 objects | `gLevelGameObjCount` |
| 0x0C | u32 model infos | `gLevelUniqueGameObjCount` |
| 0x10 | u32 NPC generators | `gNPCGeneratorCount` |
| 0x14 | u32 hotboxes (the rot boxes of the EMD sectors, [EMD.md](EMD.md)) | `gHotboxCount` |
| 0x18 | u32 index of the player object | `gPlayerOffset` |
| 0x1C | off model info | `gameObjectsModelInfo` |
| 0x20 | off game objects | `gameObjectsInfo` |
| 0x24 | off object activation list | `objActivationList` |
| 0x28 | off generators (only if count > 0) | `generatorInfo` |
| 0x2C | off generator activation list | `generatorActivationList` |
| 0x30 | u32 bitfield[(hotboxes+31)/32], all ones on disc ("hotbox on"; the pointer to it is `gbfHotboxOn`) | `gbfHotboxOn` |
| .. | path area up to the model info | - |

### Model info (0x14 bytes)
| Off | Field |
|---|---|
| 0x00 | u16 object class (the byte the engine dispatches the class module on) |
| 0x02 | u16 flags: bit0 -> gobj byte +0xA bit 0x20 and frame flag 0x8000; bit1 -> gobj +0xB bit 1; bit2 -> gobj +0xB bit 8 (`LevelCreateGOBJ`) |
| 0x04 | off model name, empty = no model (invisible marker / trigger). Written `NAME.TMD`/`NAME.HMD`; `SetupGameObjects` replaces the extension and tries the level HOG for `.GMD`, `.HMD`, `.EMD` |
| 0x08 | runtime: model pointer |
| 0x0C | off second model name (damaged / low-detail `...X`/`...D` model), empty = none |
| 0x10 | runtime: second model pointer |

Model kind is chosen from the third-last character of the found name: `H` -> `EGSAnimHMDCreate`
(skinned, instance count from the generators), `E` -> `EGSAnimSimpleCreate` + `FixupEMDGameObject`,
otherwise a simple (GMD) object.

### Game object (0x4C bytes)
| Off | Field | Evidence |
|---|---|---|
| 0x00 | u32 model-info index | `LevelCreateGOBJ` |
| 0x04 | s16 m[3][3] rotation (4096 = 1.0), u16 0xCACA | `LevelGetGameObjectMatrix` |
| 0x18 | s32 x, y, z start position | `LevelGetGameObjectStartPosition` |
| 0x24 | u32 behaviour word (NPCs: low byte AI mode, next byte group; props 0) | data |
| 0x28 | s16 path speed | `LevelGetPathInfo` (`lh +0x28`) -> `PathGetVelocity` |
| 0x2A | runtime: u8 object class (copied from the model info; 0 on disc) | SF2 INIT, `NPCIsSpecial` reads `lbu +0x2A` |
| 0x2C | off path, 0 = none (relocated) | `LevelGetPathInfo` |
| 0x30 | s32 reference id (-1 = none) for `ObjectMatchToRefID*` / script references | data |
| 0x34 | runtime: created GOBJ pointer | `LevelCreateGOBJ` |
| 0x38 | 0x14-byte class parameter block; the GOBJ keeps a pointer to it (gobj +0x18) | `LevelCreateGOBJ` |
| 0x38 | u16 / u16 (1,1 for characters and live objects, 0 for markers) | data |
| 0x3C | u16 0xFFFF, u16 hit points | 100 NPC (SF1), 200/250 (SF2), 300 CHEMO... |
| 0x40 | u16 max hit points, u16 0xFFFF | data |
| 0x44 | u32 0 | |
| 0x48 | SF1: u16 0, u16 0xCACA. SF2/SF3: u16 0xFFFF, s16 **subtype** | SF2/SF3: `iUseCheckUseStringTable`, `NPCIsSpecial` (`lh +0x4A`) |

The subtype selects among same-class objects in the DAT string tables (use / lock / object / NPC
strings, below).

### Paths (record +0x2C, generator spawn lists)
Two shapes, both in the path area:
* **points path** - `{u32 count; u32 0 (runtime pointer to the points); count x {s16 x, y, z; u16 0xCACA}}`
  read through `PathGetNumPoints` / `PathGetPoint` (index * 8): moving props, vehicles,
  scripted cameras. (The SF1 "5 position records at 0x34" of the previous revision are such a
  path: its count is the word at 0x2C.)
* **node graph** - 12-byte nodes `{s16 x, y, z; u8 b6, b7; u8 link[3]; u8 0xCA}`, read by
  `npcMovementGobjSetPathEndPoints` (index * 12). `link[]` are neighbour node indices
  (0xFF = none); the graph is walked from node 0. `b6/b7` are mostly 0 (non-zero on a few
  nodes - per-node flags, meaning not traced). Used by NPC patrols and generator spawns.
`level.py` tells them apart by the 0xCACA pad of the first point.

### Activation lists
`objActivationList` / `generatorActivationList`: one `{u32 count; off list}` per sector; the
list holds object (generator) indices, turned into pointers at load. An object becomes active
when the player enters a listed sector.

### NPC generators (0x10 bytes)
| Off | Field |
|---|---|
| 0x00 | s16 (0x7FFF = unlimited / spawn count), u8, u8 |
| 0x04 | u8 number of spawn entries |
| 0x05 | u8 number of model-info indices at +0x0C |
| 0x06 | u16 0xCACA |
| 0x08 | off -> off[count]: spawn paths (node graphs) |
| 0x0C | off -> u8 model-info indices of the characters it spawns |
Each record is passed to `NPCInitTerrainGenerator`; `LevelCreateGOBJ` counts generator
references to size HMD instance pools.

## <LEVEL>.DAT - `levdata` (0x800 bytes SF1/SF2, 0x1000 SF3)

### Fixed header (all games)
| Off | Type | Use |
|---|---|---|
| 0x01 | u8 | terrain fog parameter (`EGSDisplaySetTerrainFog(.., levdata[1])`) |
| 0x02 | s16 | terrain fog distance (0 -> 0x7FF) |
| 0x04 | .. | SF1: fog colour, then 4 position records (see SF1 details); SF2/SF3: not re-traced |
| 0x08-0x0A | u8 x3 | player animation set selection (`LoadPlayerAnimations`) |
| 0x0B | u8 | `SetupTerrain` cache granularity (CD sectors) |
| 0x4C | s16 | `TargetInit`, `SniperShoot` |
| 0x4E, 0x50 | s16 | collision X/Z extents (`EGSDisplaySetCollideXZ`, SF2 `iLevelInitCollideXYZ`) |
| 0x52 | s16 | `NPCActivationOK` |
| 0x54 | s16 | fog scrim (`GameCameraScrimInit`) |
| 0x6C.. | u8[] | SF1: 12 x 0xFF, then at 0x78 a sector list for `SetupTerrain` (see SF1 details; SF3 holds sector numbers at 0x78 too) |
| 0x88 | u32 | number of sectors (= BIN +0x04) |
| 0x8C | u32 | player start sector (SF1: copied to `gGabeSector`, rewritten by `SaveCreateContinue`) |
| 0x90 | rows | sector visibility: one row per sector, **15 bytes in SF1, 16 in SF2/SF3**: sector indices visible from that sector, `0xFE` separates near from far entries, `0xFF` ends the row |

### SF1 header details (retail code: `gLevData` pointer 0x80116A60, buffer 0x8012F148)
Traced from every retail reference (main EXE, INIT.OVL, level overlays) and the prototype
(`levdata` 0x8012F2E0; the prototype struct is 0x10 bytes shorter from 0x6C on):

| Off | Type | Use |
|---|---|---|
| 0x00 | u8 | fog on (`LevelSetupLights` -> `EGSDisplayFogOn`) |
| 0x04 | u8[4] | fog colour r, g, b, pad (`EGSDisplaySetFogColor(camera, levdata + 4)`) |
| 0x08-0x0A | u8 x3 | player animation sets (`LoadPlayerAnimations`) |
| 0x0B | u8 | terrain cache granularity: `SetupTerrain` (INIT 0x80152EEC) rounds every sector's size up to a multiple of `levdata[0x0B]` CD sectors (3-8) |
| 0x0C-0x4B | 4 x {s32 x, y, z, s32 n} | world positions inside the level bounds (zero in 5 levels); no reader found through `gLevData` or the buffer address - the "sniper zones" label of the previous revision came from a mis-annotated camera pointer and is withdrawn |
| 0x4C | s16 | aim / shot drop factor (`TargetInit`, `SniperShoot`) |
| 0x4E, 0x50 | s16 | collision X/Z extents (INIT 0x8014DC34, `EGSDisplaySetCollideXZ`) |
| 0x52 | s16 | `NPCActivationOK`, `NPCGenerate` |
| 0x54-0x5A | s16 x4 | scrim (`GameCameraScrimInit`: on flag, then three parameters) |
| 0x6C-0x77 | u8[12] | 0xFF in every retail DAT (the prototype's 12-entry list moved to 0x78) |
| 0x78-0x87 | u8[16] | sector list, 0xFF-terminated, padded with the sector count: `SetupTerrain` sets display flag 0x00020000 on these sectors' objects (sectors named `8*` / `9*` get 0x00100000 / 0x00200000) |
| 0x88 | u32 | number of sectors (`TerrainGetOriginalId` bound check) |
| 0x8C | u32 | **player start sector**: copied to `gGabeSector` at level start (INIT 0x8014DDF4); `SaveCreateContinue` overwrites it with the current sector so a continue restarts there |
| 0x90 | rows | sector visibility, 15 bytes per sector (`ObjectReplaceSector`, `DeactivateCurrentTerrain`: `levdata + 0x6C + 15 * sector + 0x24`) |

Nothing follows the visibility rows (filled with 0x4B / 0xCD): SF1 has no section stream.

### SF1 mission text (briefings, objectives)
SF1 keeps it as C data in the **level-spec overlay**, not in the DAT: `BIN\<NAME>.OVL` /
`LEVSPEC.OVL`, the same image that `DLF.RFF` carries as its `overlay` section ([RFF.md](RFF.md)).
Every level overlay loads at 0x80146630 (header word 0 = overlay id) and one overlay serves
several levels (`WHOUSE.OVL`: WHOUSE, WHOUSE2, INWHOUSE, CAVE, CAVE2, SILO; `BASEEXT.OVL`:
BASEEXT, BASEEXT2, BUNKER; `LEVSPEC.OVL`: CATACOMB, CHURCH, CHURCH2). The strings sit right
after the 0x18-byte header; prototype names: `parkBriefings`, `parkObjectives`,
`LevelInitObjectives`.

| Struct | Layout |
|---|---|
| briefing (one per level) | `char *city; char *site; char *date_time ("08/24 00:45\n"); s32 n (2); char **texts` - the radio message (`INCOMING FROM BENTON: ...`) and the mission notes |
| objectives | `s32 n_goals; char **goals; s32 n_rules; char **rules` - goals are the objective list (`.` or empty = text built by code, e.g. `Locate and disarm %d%s viral bomb%s`), rules the `Do not ...` conditions |

`docs/formats/tools/ovltext.py BIN/*.OVL [--json out.json]` finds both by shape (string
pointers into the image, date/time pattern); all 14 retail level overlays give 1-4 briefings
and 1-2 objective tables. Format strings used by the level code (`%d Bomb%s Remaining`) are
in the same string area.

### SF2 / SF3: second block and section stream
`iLevelLoadStringDatFile` (SF2 prototype 0x8015DC9C, retail INIT 0x8015B794):
`gLevData2 = levdata + align4(0x90 + 16 * sectors)`, a 0x40-byte block, and the section
stream starts at `gLevData2 + 0x40`:

```
s16 section_count
section := 0xFE* ; s16 type ; s16 count ; count x (0xFE* ; entry)
```
`0xFE` bytes before a section or entry are skipped (the files use `FE FE` as a separator).
`type` indexes the handler table (SF2 retail INIT 0x8016881C, SF3 0x8016EB04; same order in
the prototype, names from `SYPHON.MAP`). Strings are NUL-terminated and stay in the buffer.

| Type | Handler | Entry |
|---|---|---|
| 1 | `iLevFileTextures` | texture animation: s16, s16, u8, u8, s16 n (1..16), 16 x {s16, s16}, 16 x u8 (first n used) |
| 2 | `iLevFileBriefing` | location, title, date/time strings; u8 n; n page strings |
| 3 | `iLevFileObjectives` | u8 index (<10); u8 shown at start (`LevelObjectiveAdd`); u8 **required** for level completion (`iLevelObjectivesAreComplete`); u8 linked flag bit (0xFF none) and u8 clear-flag switch (`LevelObjectiveComplete` clears that bit of the level-progress mask when the switch is set); u8 **trigger event** compared with the event code passed to `LevelCheckObjectives`; s16 object index (-1 = any) and s16 object subtype (BIN record +0x4A, -1 = any) the event must come from (`LevelCheckObjectives`); text. Field meanings from the SF2 prototype code: medium |
| 4 | `iLevFileSubobjectives` | u8 objective, u8, u8, 5 strings (first "." = none) |
| 5 | `iLevFileParameters` | u8 index (<6), u8 active, s16 object, s16, u8, text (mission parameters / fail conditions, e.g. "Protect Chance") |
| 6 | `iLevFileUseStrings` | s16 use kind (-1 any), s16 object class, s16 subtype (record +0x4A, -1 any), use string, action string ("." = none) - `iUseCheckUseStringTable` |
| 7 | `iLevFileLockStrings` | s16 class, s16 subtype, text (`iUseCheckLockedStringTable`) |
| 8 | `iLevFileNpcStrings` | s16 class, s16 subtype, u8 kind (<2), text (`NPCGetSpecialString`, `NPCIsSpecial`) |
| 9 | `iLevFileFootSounds` | s16 sound, u8 surface -> footstep table[surface] |
| 10 | `iLevFileInitSounds` | s16 sound, u8, u8 |
| 11 | `iLevFileSOLMSounds` | s16 sound, u8, u8 (start-of-level) |
| 12 | `iLevFileEOLMSounds` | s16 sound, u8 (end-of-level) |
| 13 | `iLevFileIRModel` | one string: infrared-view model name (only read when count = 1) |
| 14 | `iCmnFileStringTable` | s16 id, text (level file: level string table `gLevSpecStringTable*`; common file: ids < 0x29 then < 0x49 into two global tables) |
| 15 | `iCmnFileWeaponTable` | weapon record, see [MISC.md](MISC.md) |
| 16 | `iCmnFileLevelBitfields` | no per-entry framing: two u32 level bitfields |
| 17 | `iLevFileAmbientObjectSounds` | s16 class, s16 sound, u8, u8 |
| 18 | `iLevFileObjectStrings` | s16 class, s16 subtype, text (object names) |
| 19 | `iLevFileMovies` | s16 id, STR name |
| 20 | `iCmnFileItemStringTable` | s16 item id, 4 strings: name, "taken", "ammo taken", "ammo maxed" |
| 21 | `iLevFileUseObjectSounds` | s16 class, s16, s16 sound, u8, u8 |
| 22 | `iLevFileMovieData` | u8 movie, u8, u8 (common file only) |

Example (SF2 `HWAY.DAT`): sections 9, 11, 21, 13, 2 (briefing "Colorado, USA" / "Interstate 70"),
3 (4 objectives), 5 ("Protect Chance"), 6 (use strings "Fuel hose" class 0x67, "Equipment"
class 0x49, "Fuel Hose" class 0x31 subtype 1), 8 ("Chance").
