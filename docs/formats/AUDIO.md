# Audio - VH/VB sound banks, MIDI blocks, XA index, movies (SF1)

**Confidence:** VH header/patching high (`SoundRegisterVABPartly` prototype 0x800BA524),
MIDI block high (`SoundRegisterMIDI` 0x800BA8E0), XA index medium, sound-event entry
fields low. Engine source file: `s/sound.c` (Eidetic sound layer over libsnd).

## Files
| Where | Content |
|---|---|
| `SLF.RFF` (each FOG) | level sound banks, chained HOGs - layout in [RFF.md](RFF.md) |
| `COMMON\BEEPSX.VH` + `BEEPSX.VB` | menu/UI bank (`SysInitMenuSoundBank`) |
| `COMMON\INGAME.XH` | index of `XA\INGAME.XA` |
| `XA\INGAME.XA` | XA-ADPCM speech/music, Mode 2 Form 2, multi-channel interleave (standard) |
| `CUT\*.STR`, `SOL\*.STR`, `EOL\*.STR` | MDEC video with XA audio (standard STR v2, `MOVIE.OVL`); SOL = start of level, EOL = end of level, CUT = cut-scenes |
| `COMMON\*.DEM` | attract-mode demo recordings (controller input, 3960 bytes each) - not audio |

Bank names inside SLF: `AM` (ambient), `MUSIC`, `PL` (player), `RC` (radio/comms?),
plus level-specific ones; `SysInitSound` puts `PL/AM/RC/MUSIC` into slots 0/1/2/3.

## .VB
Plain VAB body (SPU ADPCM sample data, 16-byte blocks), uploaded with
`SsVabTransBody` / `SsVabTransBodyPartly`. Standard - not re-derived.

## .VH - VAB header with an Eidetic prefix and event table
A standard Sony VAB header (`pBAV`, 0x20 bytes + programs + tones + VAG size table) whose
first 16 bytes are re-used:

| Off | On disc | Patched before `SsVabOpenHeadSticky` |
|---|---|---|
| 0x00 | 4-char bank tag (`AM03`, `PL03`, `RC03`, `BEEP`, level name for MUSIC e.g. `park`) | `'pBAV'` (0x56414270) |
| 0x04 | offset of the sound-event table (from VH start) | 7 (VAB version) |
| 0x08 | VAB id, -1 = take a free slot 8..15 | VAB id returned by libsnd |
| 0x0C | u8 number of sound events | (VAB `fsize`, unused) |
| 0x10.. | standard VAB header (`0xEEEE`, ps, ts, vs, mvol, pan, ...) | unchanged |

Sound-event table: `count` entries of 24 bytes, stored in the unused tail of the 128-slot program table (e.g. `RC.VH` +0x410), saved and restored around the libsnd
call. Fields as read by `PlaySoundVolPan` (prototype 0x800BB3F0) - **confidence low**:

| Off | Size | Use |
|---|---|---|
| 0x00 | u16 | bits 0-4 event type; after registration types other than 2 and 7-10 get byte 3 = byte 7 |
| 0x02 | u8 | VAB slot (filled in by `SoundRegisterVABPartly`) |
| 0x05 | u8 | VAB program (`SsVoKeyOn` / `SsVoiceCheck`) |
| 0x07 | u8 | tone / key |
| 0x08 | u8 | note (pitch) |
| 0x09 | u8 | current volume |
| 0x0A | s16 | current pan |
| 0x0C | u8 | default volume (copied to 0x09) |
| 0x0E | u16 | default pan (copied to 0x0A) |
| 0x12 | u8 | pan / volume curve parameter (`GetVolumesFromPan`) |
| 0x14 | u32 | SPU voice bit field (`GetVoiceFromField`) |
| 0x10-0x17 | | further fields (0xFF at +0x10 in all PARK entries); an entry is 24 bytes, so nothing lies at +0x18 |
## .MMD / MIDI section - sequence block
Used for `MI.MMD` in the VH HOG and for the third section of `SLF.RFF`
(`SoundRegisterMIDI`):

| Off | Field |
|---|---|
| 0x00 | 4-char tag (`MI03`, `park`) |
| 0x04 | s16: 0 = single SEQ (`SsSeqOpen`), else SEP (`SsSepOpen`) |
| 0x06 | s16 number of sequences in the SEP |
| 0x08 | 4-char tag of the VAB bank the sequences play on (`FindSoundBlockByID`) |
| 0x0C | runtime: libsnd access number |
| 0x10 | standard Sony SEQ/SEP data (`pQES`) |

Every sequence gets `SoundSeqCallback` as libsnd mark callback (music excite levels,
`SysSetMusicExciteLevel`).

## INGAME.XH - XA index
| Off | Field |
|---|---|
| 0x00 | u32 tag (`MGNI` on disc = "INGM") |
| 0x04 | char[] path of the XA file (`\XA\INGAME.XA;1`), resolved by `WhereIsThisFilePlease` |
| 0x84 | runtime: CD position of the XA file - written by `SoundRegisterXA` (`WhereIsThisFilePlease(header + 4)`), which also files the header in a 6-slot XA registry (0x8012FBF0, `NextFreeXA`) |
| 0x88 | u32[34] ascending sector offsets into the XA file (0x1F0 ... 0xC900), multiples of 16 sectors - one per clip group |

Clip selection uses `xaLevelStartIndex` (per-level base) plus channel numbers
(`SysPlayXA`, `PlayXA`, `NPCPlayRandXA`); exact clip/channel table not decoded.

## SEQ / SEP layout (for conversion)
`pQES` then, for a SEP, u16 version 0 and per sequence `u16 id; u16 resolution; u24 tempo
(us per quarter); u8 rhythm[2]; u32 data size` + events, all big-endian; a single SEQ has
`u32 version 1; u16 resolution; u24 tempo; u8 rhythm[2]` + events up to `FF 2F 00`. The
events are standard MIDI with running status (note-off as note-on velocity 0) and Sony
NRPN loop/marker controllers (`CC 99/98/6`).

## Extraction - `docs/formats/tools/sound.py`
* `sound.py bank NAME.VH NAME.VB -o DIR`: one WAV per VAG (VAG sizes from the VAB size table)
  with a `smpl` chunk (unity note = centre note of the first tone using it, loop points from
  the ADPCM loop flags); the sample rate is 44.1 kHz shifted from the centre note to the key
  when the tone maps a single key (sound effects). A JSON lists programs, tones and the
  sound-event table.
* `sound.py midi MI.MMD -o DIR` (also the SLF music section): one standard MIDI file per
  sequence (SEQ or SEP), tempo from the SEQ header. Checked on every PARK bank / sequence.

## Open questions
- Sound-event entry fields; mapping of `PlaySoundVolPanByID` IDs to events.
- XH table semantics (sector start per channel group?) and the 0x80-byte gap.
- Resolved: DEM record layout ([MISC.md](MISC.md)).

