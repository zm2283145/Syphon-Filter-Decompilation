# Miscellaneous SF1 files

## COMMON\*.DEM - attract-mode demo input
`CAVE2.DEM`, `CHURCH.DEM`, `PARK.DEM`, `SUBWAY2.DEM`, 3960 bytes each (= 660 records of 6
bytes). Records repeat in runs (only 34 distinct records in PARK.DEM): bytes 0-1 vary
(controller buttons, active-low pairs such as `00 00` / `81 00`), byte 2 = 0x7F, byte 3 = 0,
byte 4 = 0/1, byte 5 = 0x10. The stream ends with `FF FF FF 00 FF FF`.
Only the retail executable references them (`"%s.DEM;1"` at 0x8001000A); the prototype has
no demo code. **Confidence: low** - reader not traced; treat as raw controller samples.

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