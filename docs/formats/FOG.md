# FOG - per-level container (SF1)

**Confidence: high** (header parsed by code; every retail FOG checked).

## Purpose / where it lives
`FOG\<LEVEL>.FOG` on the disc (20 files in US v1.0). One FOG holds every file a level
needs, laid out sector-aligned so the CD head never has to leave it while the level runs.
The engine opens the FOG once (`EGSFileOpenFog`, called from INIT.OVL `ENTEROverlay`
with `"\FOG\%s.FOG;1"`) and afterwards every `EGSFileOpen("\<dir>\NAME.EXT;1")` is first
resolved against the FOG directory by bare file name (`EGSFileSearchCD`), falling back to
`CdSearchFile` (ISO9660) when the name is not in the FOG.

## Layout (little-endian, sector = 2048 bytes)

| Offset | Size | Field | Notes |
|---|---|---|---|
| 0x00 | u32 | magic | always `0x80000001` |
| 0x04 | u32 | total_sectors | sum of member sizes (start of last member + its count) |
| 0x08 | u32 | base_lba | 0 on disc; at runtime `EGSFileOpenFog` overwrites it with the absolute CD LBA of the FOG (`CdPosToInt`) |
| 0x0C | u32 | reserved | 0 |
| 0x10 | 16 x 24 | entries | see below; unused slots are filled with `0xCD` |

Entry (24 bytes, SF1):

| Offset | Size | Field |
|---|---|---|
| 0x00 | char[16] | file name, NUL-terminated, upper case, no path (`SLF.RFF`) |
| 0x10 | u32 | start sector, relative to the FOG start |
| 0x14 | u32 | sector count (0 = member absent, e.g. `VRAM1.HOG` in small levels) |

The runtime copy is `fogHeader` (0x64 words = 400 bytes = header + 16 entries, copied with
`EGSMiscMemcpy`, which counts words). `gFogHeader` points to it, `gFogFilePtr` holds the
open file. The CD position of a member is `base_lba + start`; the reported file size is
`count << 11`, i.e. members are always seen as whole sectors (this truncates `VLF.RFF`
by 4 bytes, see `RFF.md`).

The 0xCD fill (MSVC debug-heap pattern) in unused slots and padding shows the FOGs were
built by a PC tool. Every FOG ends with ~17 KB of 0xCD after `total_sectors`.

## Members (identical order in all 20 retail FOGs)

| # | Name | Format doc | Loaded by |
|---|---|---|---|
| 0 | `SLF.RFF` | [RFF.md](RFF.md) (sound bank) | `SysInitSound` |
| 1 | `VLF.RFF` | [RFF.md](RFF.md) / [VRAM.md](VRAM.md) | INIT `ENTEROverlay` -> `LoadImage` |
| 2 | `DLF.RFF` | [RFF.md](RFF.md) (level data image) | INIT `ENTEROverlay` |
| 3 | `WLDEMD.HOG` | [HOG.md](HOG.md), world sectors `.EMD` | `SetupTerrain` / terrain streaming |
| 4 | `VRAM.HOG` | [VRAM.md](VRAM.md) | `StreamVramPage` |
| 5 | `VRAM1.HOG` | [VRAM.md](VRAM.md) (alternate set; absent in 11 levels) | `StreamVramPage` |
| 6-8 | `MOVIE.OVL`, `MENU.OVL`, `TITLE.OVL` | code overlays (byte-identical to `BIN\*.OVL`) | `SysLoadOverlay` |
| 9 | `<LEVEL>.BIN` | [LEVEL.md](LEVEL.md) world/object tables | only when not taken from DLF |
| 10 | `<level>.OVL` | level code overlay (may be shared, e.g. `WHOUSE.OVL` for CAVE/SILO) | `SysLoadOverlay` |
| 11 | `<LEVEL>.DAT` | [LEVEL.md](LEVEL.md) `levdata` | only when not taken from DLF |
| 12 | `MENU.HOG` | [HOG.md](HOG.md) menu TIMs + `WEAPDESC.TXT` | menu overlay |
| 13 | `INIT.OVL` | level-init code overlay | `SysLoadOverlay` |

`FOG\LOG.BAK` is a CD-burner log (text), not a FOG.

## Functions (SIPHON.MAP names, prototype / retail address)
`EGSFileOpenFog` (0x800D88EC / 0x800DEC7C), `FileCloseFog` (0x800D88B8 / 0x800DEC48),
`EGSFileSearchCD` (0x800D87C0 / 0x800DEB50), `EGSFileOpen` (0x800D8B80 / 0x800DEEF4).

## SF2 / SF3
Same header, but 28-byte entries (`char name[20]`) and extra members (`.SS` scripts,
`OBJ_xxx.BNR` code modules inside `DLF.RFF`); documented in the SF2/SF3 sections of
[README.md](README.md) once verified.

## Tools
`python docs/formats/tools/fog.py --disc IMAGE.bin -x local/assets/fogx` lists/extracts every FOG.

## Open questions
- Why sector counts are floored for `VLF.RFF` (lost 4 bytes) - builder bug or intended.
