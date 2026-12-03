# HAN / UPR / LWR - character animations (SF1)

**Confidence:** high for the frame/key encoding (`EGSDisplayHAnimate`, prototype
0x800CB1D8; the decoder in `docs/formats/tools/anim.py` consumes every PCHAN.HOG block exactly
to its 4-byte padding); medium for the root-motion prefix fields.

## Where they live
- `COMMON\PCHAN.HOG` - player character (Gabe) animations, 151 blocks
  (`gPCHan`, loaded by `LoadPlayerAnimations(1)`).
- `DLF.RFF` level HAN HOG (header +0x04) - level-specific additions
  (`hanLvlHogFile`, `LoadPlayerAnimations(0)`); boss sets via `gHansAnimFiles` in level
  overlays.
- Extensions: `.HAN` whole body (part mask 0x7FFF), `.UPR` upper body (mask 0x2B2D),
  `.LWR` lower body (mask 0x54D2). Upper and lower tracks are played simultaneously on the
  same skeleton (anim object +0x28 = 0x8000 / 0x4000 selects which half is applied).
  Names encode the CAS action (`CW` crouch-walk, `RN` run, `WK` walk, `KN` kneel,
  `DETH` deaths, `RLD` reload, `DRW` draw weapon, `AIM`, ...).

Animations drive the 15-part HMD skeleton ([MODELS.md](MODELS.md)); bit `p` of a mask is
HMD part `p` (`Head`=0 ... `Hips`=14).

## Root-motion prefix (optional)
Present when the first byte is `0xEA`:

| Off | Size | Field |
|---|---|---|
| 0 | u8 | 0xEA |
| 1 | u16le | offset of the frame data |
| 3 | u8 | 0 |
| 4 | 4 x n | one record per frame: `s8 dx, u8 y, s8 dz, u8 0` - hip offset / height track (read by `CASGetHipMotion`) |
| ... | | `0xEF 0xEF`, then `u16be` frame-data offset again |

## Frame stream
```
frame := u8 0xF? ; u8 tag ; u16be part_mask ; key[popcount(mask)]
key   := rotation [translation]
```
- `tag` is the frame number (1, 2, 3, ...); `0xFC` marks the final/loop frame. The tag is
  also compared against the anim's event filter so the game can run per-frame callbacks
  (footsteps `PlayerRightFootCASAnimCB`, `SoundPlayXACASAnimCB`, weapon reload sound, ...).
- Keys appear in part order for every set mask bit.
- Rotation (angles 4096 = 360 degrees, applied with `EGSRotMatYXZ`, i.e. Y then X then Z):

| First byte | Length | Encoding |
|---|---|---|
| `0xxxxxxx` | 2 | delta: three signed 5-bit values in bits 14-10, 9-5, 4-0 |
| `100xxxxx` | 3 | delta: three signed 7-bit values (bits 20-14, 13-7, 6-0 of the 21-bit payload) |
| `11xxxxxx` | 4 | delta: three signed 10-bit values (bits 29-20, 19-10, 9-0) |
| `101xxxxx` | 6 | absolute: x = signed 13-bit (low 5 bits of byte 0, byte 1), y = s16be, z = s16be |

  Deltas are added to the previous frame's angles (the first frame uses the absolute form).
- Translation: 3 bytes `s8 x, s8 y, s8 z` (y is negated on load, matching the HMD joint
  convention). Present for part 0 in every frame and for **every** keyed part when
  `tag == 1`; otherwise the part keeps its joint offset.

## Tools
`python docs/formats/tools/anim.py COMMON/PCHAN.HOG [--frames]` lists / dumps the keys.

## Open questions
- Low nibble of the frame's first byte (always 0xA in SF1).
- Exact use of the root-motion record fields; NPC animation sets (`seq_*` tables in the
  executable, `gGabeAnimFiles`, `gLevelAnimFiles`) map CAS actions to these names - not
  tabulated yet.
