# Miscellaneous SF1 files

## COMMON\*.DEM - attract-mode demo input
`CAVE2.DEM`, `CHURCH.DEM`, `PARK.DEM`, `SUBWAY2.DEM`, 3960 bytes each. **Confidence: high**
(retail reader traced). In demo mode (flag 0x80116AF0) the level start code builds
`\COMMON\%s.DEM;1` from `gLevelNames[level]` and loads the file into a 4 KB buffer
(pointer 0x801169C4). The pad reader (retail 0x80034CCC) then replaces the controller with
record `gp[0x24C]++` every game frame:

| Off | Type | Use |
|---|---|---|
| 0 | s8 | stick axis -> pad state +0x0C |
| 1 | s8 | stick axis -> pad state +0x10 |
| 2 | s8 | third axis -> pad state +0x14 (0x7F in every file) |
| 3 | u8 | unused (0) |
| 4 | u16 | button word -> pad state +0x04; **0xFFFF ends the demo** |

So a file holds up to 659 frames plus the end record (`FF FF FF 00 FF FF`). The demo also stops
as soon as a real button is pressed; it then clears the demo flag and returns to the title
(`0x80015CF0(0, 7, ...)`). Only the retail executable has demo code (the prototype has none).

## TIM flag notes
All SF1 TIMs use standard flags 8 (4 bpp + CLUT) or 9 (8 bpp + CLUT). SF3's
`MPTITLE2.HOG` TIMs carry `0x80000009`: bit 31 is not a Sony flag; `GsGetTimInfo` only looks
at the low bits, so they load as normal 8-bit TIMs. The `MG*` pictures in the same HOG use
`0x84000009`. Every one of the 33 is otherwise a standard TIM (CLUT and image block sizes
consistent; `tim.py` converts all). No code testing bits 26/31 was found in `TITLE2.OVL` (the only
module naming `MPTITLE2`) or the SF3 EXE, so it is most likely a converter-tool marker.

## Padding / junk
`*\LOG.BAK` (CD-burner logs), `*\BUFFERn.DUM` (VRAM HOG copies), `DUMMY1-3.DAT` (STR
sectors), `MENU.HOG` `ZZZZZZZZ.PAD` - all filler.