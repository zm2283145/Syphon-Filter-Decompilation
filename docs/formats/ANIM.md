# HAN / UPR / LWR - character animations (SF1)

**Confidence:** high for the frame/key encoding and its application to the skeleton (`EGSDisplayHAnimate`, prototype
0x800CB1D8; the decoder in `docs/formats/tools/anim.py` consumes every PCHAN.HOG block exactly
to its 4-byte padding); high for the root-motion height, medium for the step fields.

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
| 4 | 4 x n | one record per displayed frame: `s8 dx, u8 y, s8 dz, u8 0` (read by `CASGetHipMotion`) |
| ... | | `0xEF 0xEF`, then `u16be` frame-data offset again |

Record fields (checked against the posed mesh of all 29 PCHAN blocks that have a prefix):
- `y` = **hip height above the ground** (standing 101-108, kneeling ~56, lying 9-20): it
  equals the lowest point of the mesh posed with that frame within 1-3 units.
- `dx`, `dz` = the frame's sideways / forward step (`dz > 0` = forward, the character faces
  +Z; `STEPL0` sums dx = -41, `STEPR0` +47; walk/run cycles only dz).
- Record index = **frame tag mod n**: record 1 belongs to the first frame (tag 1) and
  record 0 to the last one (its height matches the final pose, e.g. `STKN0` 57 = kneeling).

## Frame stream
```
frame := u8 0xF? ; u8 tag ; u16be part_mask ; key[popcount(mask)]
key   := rotation [translation]
```
- `tag` is the frame number (1, 2, 3, ...); `0xFC` marks the end. The `0xFC` frame is
  **never displayed**: `EGSDisplayHAnimate` (retail 0x800D0F08) rewinds to the first frame
  when it reads tag 0xFC on a looping animation, and a non-looping one is stopped
  (`EGSDisplayHAStop`) as soon as the *next* tag is 0xFC. The tag is
  also compared against the anim's event filter so the game can run per-frame callbacks
  (footsteps `PlayerRightFootCASAnimCB`, `SoundPlayXACASAnimCB`, weapon reload sound, ...).
- Keys appear in part order for every set mask bit.
- Rotation (angles 4096 = 360 degrees): the part's matrix is rebuilt as
  `R = Ry(y) * Rx(x) * Rz(z)` (`sub_800D1608`, standard right-handed matrices, sin/cos table
  at 0x801103F8) and **replaces** the part's local rotation (the HMD file matrix is not
  combined with it - see [MODELS.md](MODELS.md)). Angles persist in the anim object between
  frames (and between animations), so deltas accumulate; every PCHAN block starts with an
  absolute key.

| First byte | Length | Encoding |
|---|---|---|
| `0xxxxxxx` | 2 | delta: three signed 5-bit values in bits 14-10, 9-5, 4-0 |
| `100xxxxx` | 3 | delta: three signed 7-bit values (bits 20-14, 13-7, 6-0 of the 21-bit payload) |
| `11xxxxxx` | 4 | delta: three signed 10-bit values (bits 29-20, 19-10, 9-0) |
| `101xxxxx` | 6 | absolute: x = signed 13-bit (low 5 bits of byte 0, byte 1), y = s16be, z = s16be |

  Deltas are added to the previous frame's angles (the first frame uses the absolute form).
- Translation: 3 bytes `s8 x, s8 y, s8 z`, stored to the frame as `(x, -y, z)` (the
  HMD file offsets are +Y up, the engine +Y down). Present for **every** keyed part when
  `tag == 1` - those offsets replace the HMD joint offsets - and for part 0 in every other
  frame, where the engine skips the 3 bytes and keeps the previous translation. The root
  (`Hips`) gets `(0, 0, 0)`; its height / travel comes from the root-motion prefix.

## Tools
`python docs/formats/tools/anim.py COMMON/PCHAN.HOG [--frames]` lists / dumps the keys.
`python docs/formats/tools/gltf.py char GABE.HMD --anims COMMON/PCHAN.HOG [--combine RN0.UPR+RN0.LWR]
[--root-motion] -o gabe.gltf` writes every block as a glTF animation (one key per game frame,
`--fps`, default 30 - the frame rate is an assumption), the 0xFC frame dropped, the hip height
of the prefix on the root joint (blocks without a prefix: the height that puts the lowest
vertex on the ground, a heuristic; `--no-ground` keeps the bind height). Upper and lower
halves can be exported separately or combined.

## Open questions
- Low nibble of the frame's first byte (always 0xA in SF1).
- Root-motion records resolved (above); how CAS uses `dx`/`dz` (scaling by speed?) is
  not checked. NPC animation sets (`seq_*` tables in the
  executable, `gGabeAnimFiles`, `gLevelAnimFiles`) map CAS actions to these names - not
  tabulated yet.
