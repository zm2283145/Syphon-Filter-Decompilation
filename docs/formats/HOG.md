# HOG - named block archive (all games)

**Confidence: high** for the header (matched code: `EGSHogGetBlock`,
`EGSHogGetBlockByName`, `EGSHogGetBlockCount`, `EGSHogGetBlockInfoFromHeader`).

## Purpose / where it lives
Generic archive used everywhere: `COMMON\*.HOG`, `WLDEMD.HOG`, `VRAM*.HOG`, `MENU.HOG`
inside FOGs, nested HOGs inside `DLF.RFF` and `SLF.RFF`, and the `*.DUM` padding files
(`CUT\BUFFERn.DUM`, `EOL\..`, `SOL\..` are byte copies of a VRAM HOG used as filler).
`EGSHogOpen` simply reads the whole file into one heap block; the handle is
`{u32 image; u32 unused}` and all lookups work on the in-memory image.

## Layout (little-endian)

| Offset | Size | Field | Notes |
|---|---|---|---|
| 0x00 | u32 | stamp | build time (`time_t`, e.g. `0x369D6AD6` = 1999-01-14) in normal HOGs; in sound banks the **word offset of the next chained section** (see `RFF.md`) |
| 0x04 | u32 | count | number of blocks |
| 0x08 | u32 | offsets_off | offset of `u32 offsets[count]` (always 0x14) |
| 0x0C | u32 | names_off | offset of `count` packed NUL-terminated names |
| 0x10 | u32 | data_off | start of block data; 0x800 for HOGs that are streamed from CD |
| 0x14 | u32[count] | offsets | block start relative to `data_off`; ascending |
| names_off | char[] | names | 8.3 upper-case names, searched with a byte compare (`EGSHogGetBlockByName`) |

Block `i` starts at `data_off + offsets[i]`; its size is `offsets[i+1] - offsets[i]`,
the last block runs to the end of the file (`EGSHogGetBlockInfoFromHeader` uses the file
size stored by `EGSFileReadHogDirectory` at +0x7FC of the 2 KB directory buffer).
There is **no** terminating offset entry. Streamed HOGs (`WLDEMD`, `VRAM`) keep the whole
directory in the first sector and 2 KB-align every block so that one block = whole sectors
(`StreamHogBlock`, `EGSFileReadHogDirectory`).

Error codes returned by the `EGSHog*` functions: 1 bad argument, 3 out of memory,
5 name not found, 14 index out of range.

## Block types seen in SF1 retail

| Container | Blocks | Format |
|---|---|---|
| `WLDEMD.HOG` | `A2.EMD` .. `M4.EMD` (one per world sector) | [EMD.md](EMD.md) |
| `VRAM.HOG`, `VRAM1.HOG`, `*.DUM` | `TP00.BIN`..`TP31.BIN`, `ZCLUT.BIN` | [VRAM.md](VRAM.md) |
| `MENU.HOG` | weapon/map `*.TIM`, `WEAPDESC.TXT`, `ZZZZZZZZ.PAD` | Sony TIM; text |
| `COMMON\INTRFACE.HOG`, `SPFX.HOG`, `TITLE.HOG` | `*.TIM` | Sony TIM ([TIM.md](TIM.md)) |
| `COMMON\PCHAN.HOG` | `*.HAN`, `*.UPR`, `*.LWR` (player animations) | [ANIM.md](ANIM.md) |
| DLF perm HOG | `*.GMD`, `*.HMD` | [MODELS.md](MODELS.md) |
| `SLF.RFF` | `*.VB` then nested HOG of `*.VH`, `MI.MMD` | [AUDIO.md](AUDIO.md) |

## Tools
`python docs/formats/tools/hog.py FILE.HOG [-x OUTDIR]`.

## Functions
`EGSHogOpen_Common`, `EGSHogOpen`, `EGSHogOpenWithBuffer`, `EGSHogOpenDirectoryOnly`,
`EGSHogClose`, `EGSHogGetBlockCount`, `EGSHogGetBlock`, `EGSHogGetBlockByName`,
`EGSHogGetIdByName`, `EGSHogGetBlockName`, `EGSHogGetBlockInfoFromHeader`,
`EGSFileReadHogDirectory`, `OpenHogForStreaming`, `StreamHogBlock` (all in `s/egshog.c`,
`s/egsfile.c`, `s/stream.c`; recovered C in `src/recovered/hog*.c`).
