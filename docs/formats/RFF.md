# RFF - level resource images (SLF / VLF / DLF) (SF1)

**Confidence:** DLF header and VLF layout high (read by INIT.OVL `ENTEROverlay`, retail
INIT 0x8014DA40.. and prototype 0x80147458..); SLF chaining medium-high; meaning of a few
DLF header words still open.

"RFF" is not one format: the three `*.RFF` members of each FOG are opened with
`EGSHogOpen` (= read whole file into memory) and then interpreted differently.
Names: **S**ound / **V**RAM / **D**ata **L**evel **F**ile (our expansion; the code only
has the literal file names `"\%s\SLF.RFF;1"` etc. in INIT.OVL).

All three were produced by a PC tool that dumped the level's memory state (0xCD fill =
MSVC debug heap; DLF contains absolute PS1 RAM pointers into the level overlay).

---
## VLF.RFF - resident texture pages

| Offset | Size | Field |
|---|---|---|
| 0x00 | u32 | page mask: bit `i` set -> a 32 KB page image follows |
| 0x04 | 32768 x popcount(mask) | page images, ascending bit order; each is a 64x256 16-bit VRAM rectangle (one texture page wide) |
| ... | 16384 | CLUT strip, uploaded to VRAM rect (768, 480, 256, 32) |

Placement of page `i` (`ENTEROverlay`): `p = i + 6` if `(i & 15) < 6` else `p = i`;
`x = (p & 15) * 64`, `y = (p >= 16) ? 256 : 0`, rect `w=64, h=256`
(the first 6 pages of each row are the frame buffers, so "pages" 0-5 / 16-21 are
remapped onto 6-11 / 22-27; in retail the low bits are never set).
Each uploaded page sets `gTexturePageMap[p] = 1`.
The mask is repeated in `DLF.RFF` header +0x28.

The FOG directory stores the member as whole sectors (floor), so the file on disc is
always 4 bytes shorter than `4 + n*32768 + 16384`; the last 4 bytes of the CLUT strip are
read past the buffer at runtime.

---
## DLF.RFF - level data image

Memory image of the level's permanent data; all offsets below are relative to the file
start and are turned into pointers at load time (`levelLoadHeader->image + off`).
The 0xB8-byte header is copied (`EGSMiscMemcpy(levelLoadHeader, image, 0x2E words)`) to
`image + hdr.size` so that it survives a level restart.

| Off | Field | Meaning (code that reads it) |
|---|---|---|
| 0x00 | perm_hog | offset of the permanent model HOG (`permHogFile`): `*.GMD`, `*.HMD` ([MODELS.md](MODELS.md)); also start of the area reclaimed on restart (`gLevelRestartHeap = image + perm_hog`) |
| 0x04 | han_hog | offset of the level-specific HAN animation HOG (`hanLvlHogFile`, -> `LoadPlayerAnimations(0)`) |
| 0x08 | han_hog_end | end of the HAN HOG; equal to 0x04 when the level has none. Also the start of the terrain cache (`SetupTerrain`) |
| 0x0C | world_bin | offset of the embedded `<LEVEL>.BIN` (`gWorldBin`, [LEVEL.md](LEVEL.md)); ends at perm_hog |
| 0x10 | levdata | offset of the embedded `<LEVEL>.DAT` (copied 0x200 words to `levdata`, [LEVEL.md](LEVEL.md)) |
| 0x14 | overlay | offset of the embedded level code overlay image (`<level>.OVL`, always 0xB8) |
| 0x18 | overlay_size | size of that overlay image (levdata follows it directly) |
| 0x1C | block_sectors | terrain-cache block size in CD sectors (3..8) - the same value as levdata +0x0B, which `SetupTerrain` uses to round every sector up to whole blocks |
| 0x20 | cache_blocks | number of terrain-cache blocks: the `terrain_cache` section is exactly `cache_blocks x block_sectors x 2048` bytes (all 20 SF1 levels, SF2 AIRBASE, SF3 LONDON1) |
| 0x24 | preload_sectors | number of distinct sectors in the preload list |
| 0x28 | vram_mask | same page mask as `VLF.RFF` +0 |
| 0x2C | size | total image size; the header copy is placed here at runtime |
| 0x30 | image | runtime: pointer to the loaded image (0xCDCDCDCD on disc) |
| 0x34 | preload_count | number of cache blocks filled by the preload (entries of the list below) |
| 0x38 | u8[] | owner sector of each preloaded cache block, `0xFF` terminated (rest 0xCD); a sector spanning k blocks appears k times |
| 0x68 | menu_hog_dir | (retail; prototype has no reader) offset of a copy of `MENU.HOG`'s 2 KB-padded directory; returned by `LevelGetMenuHogHeader` |
| 0x6C..0xB7 | - | 0xCD |

Region order in every retail file: header, level overlay, levdata, world BIN, perm HOG,
menu HOG directory, HAN HOG (optional), terrain cache image (preloaded `.EMD` sectors,
2 KB blocks) up to `size`.

The embedded BIN/DAT/overlay are byte-identical to the stand-alone `<LEVEL>.BIN`,
`<LEVEL>.DAT`, `<level>.OVL` in the FOG for their used length (the stand-alone files are
sector padded). The stand-alone copies are only read on the "load from files" path
(INIT `0x80145F98` with flag 0 -> `SysLoadData("\%s\%s.BIN;1")`).

---
## SLF.RFF - level sound bank (chain of HOGs)

```
HOG #1  (stamp = word offset of HOG #2)   blocks: AM.VB, MUSIC.VB, PL.VB, RC.VB ...
HOG #2  (stamp = word offset of section 3) blocks: AM.VH, MI.MMD, MUSIC.VH, PL.VH, RC.VH
section 3: MIDI/sequence bank ("park" tag + SEQ `pQES` data)  -> SoundRegisterMIDI
```
`SysInitSound` opens the file, computes `image + stamp*4` for the VH HOG, and for every
`X.VB` block looks up `X.VH`, then calls `SoundRegisterVAB(vh, vb)`; the `MUSIC/PL/AM/RC`
names select sound-bank slots 1/0/2/3. If section 3's first word is non-zero it is again a
word offset, and the data there is passed to `SoundRegisterMIDI`.
Block payloads are described in [AUDIO.md](AUDIO.md).
The last block of each HOG runs to the start of the next chained section (not to end of
file) - extractors must clamp it.

## Tools
`python docs/formats/tools/rff.py DLF.RFF|VLF.RFF|SLF.RFF` (lists the sections; `-x` extracts).
