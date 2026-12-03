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

## Weapon table (in the executable)
SF1 has no weapon file: `gWeaponInfo` (retail 0x8010C384, prototype 0x80105F4C) holds 20
records of 32 bytes (index = weapon id; `gWeaponState[id]` = `u16 reserve, u16 in clip`).
Same parameters as the SF2/SF3 `GLOBAL.DAT` table (SF2 MISC.md has the SF2 layout):

| Off | Type | Meaning |
|---|---|---|
| 0x00 | char * | model name (`M16.GMD`; NULL for empty slots) |
| 0x04 | u32 | 0 (runtime) |
| 0x08 | u8 | HUD icon / weapon slot (`InterfaceWeaponChange`) |
| 0x09 | u8 | clip size (rounds carried when there are no clips) |
| 0x0A | u8 | rounds per ammo pickup (`PickupObjectAddUseMsgs`) |
| 0x0B | u8 | rounds given with the weapon (`WeaponUpdate`) |
| 0x0C | u8 | bits 0-2 spare clips (max ammo = clip x (n + 1)); bits 3-5 weapon class (1: pistols, taser, flashlight, grenade launcher; 2: rifles, shotguns, sniper rifles, flamethrower; 4: grenade) - probably the hold pose |
| 0x0D | u8 | flags (not traced) |
| 0x0E, 0x0F | s8 x2 | fire sound ids (`WeaponSubRound`; -2 = same as 0x0E) |
| 0x10 | s16 | noise radius: silenced Glock, taser, sniper rifles, grenades 480, other guns 2400 |
| 0x12 | s16 | death action (`WeaponGetDeathAction`) |
| 0x14 | u32 | bits 0-5 accuracy, 6-15 near damage (< 961 units), 16-25 far damage, 26-30 frames between shots |
| 0x18 | s16 | pickup / use message index (`PickupObject*`) |
| 0x1A | s16 | not traced (negative, -0x1000..-0x700) |
| 0x1C | u8[3] | muzzle-flash colour (0x304050; 0x040608 for the silenced Glock) |

Examples (retail): M16 clip 30, 5 spare clips, damage 50 / 25, 2 frames; Colt .45 clip 10,
damage 150 / 75, 8 frames; Dragunov accuracy 60, damage 90 / 90, 20 frames; taser accuracy
35, damage 100; grenade damage 600.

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