# Asset formats - Syphon Filter 1-3

Documentation of the non-code data formats, derived from the loader code (prototype
`SIPHON.MAP` names, retail executable / INIT overlay) plus inspection of the retail files.
Assets are **not** part of ByteMatch tracking. Nothing in this directory or in
`docs/formats/tools/` contains game data: the tools read a disc image you supply and write only
where you point them (use an ignored `local/` folder).

Quick start (SF1 US v1.0 raw image):
```
python docs/formats/tools/psxdisc.py "Syphon Filter (v1.0).bin" extract local/assets/sf1
python docs/formats/tools/fog.py local/assets/sf1/FOG/*.FOG -x local/assets/sf1/fogx
python docs/formats/tools/hog.py local/assets/sf1/fogx/PARK/WLDEMD.HOG
python docs/formats/tools/rff.py local/assets/sf1/fogx/PARK/DLF.RFF -x local/assets/sf1/rffx
```

## SF1 disc inventory (US v1.0, SCUS-94240)

| Path | Format | Doc | Status |
|---|---|---|---|
| `SYSTEM.CNF`, `SCUS_942.40` | boot config, PS-X EXE | - | standard |
| `BIN\*.OVL` | code overlays (header word = overlay id) | `docs/OVERLAY_SCOPES.md` | code |
| `BIN\LOG.BAK`, `*\LOG.BAK` | CD-burner log text | - | junk |
| `FOG\<LEVEL>.FOG` | level container | [FOG.md](FOG.md) | done |
| - `SLF.RFF` | sound bank chain (VB / VH / MIDI) | [RFF.md](RFF.md), [AUDIO.md](AUDIO.md) | container done |
| - `VLF.RFF` | resident VRAM pages | [RFF.md](RFF.md), [VRAM.md](VRAM.md) | done |
| - `DLF.RFF` | level data image (overlay, levdata, world BIN, models, anims, terrain cache) | [RFF.md](RFF.md) | header done |
| - `WLDEMD.HOG` | world sectors `*.EMD` | [HOG.md](HOG.md), [EMD.md](EMD.md) | done |
| - `VRAM.HOG`, `VRAM1.HOG` | streamed texture pages | [VRAM.md](VRAM.md) | done |
| - `<LEVEL>.BIN`, `<LEVEL>.DAT` | world/object tables, level parameters | [LEVEL.md](LEVEL.md) | partial |
| - `MENU.HOG` | TIMs + `WEAPDESC.TXT` | [HOG.md](HOG.md), [TIM.md](TIM.md) | done |
| - `*.OVL` | code overlays | - | code |
| `COMMON\INTRFACE.HOG`, `SPFX.HOG`, `TITLE.HOG` | TIM archives | [TIM.md](TIM.md) | done |
| `COMMON\PCHAN.HOG` | player animations `*.HAN/*.UPR/*.LWR` | [ANIM.md](ANIM.md) | done |
| `COMMON\BEEPSX.VH/.VB` | menu sound bank (Eidetic VH + SPU ADPCM VB) | [AUDIO.md](AUDIO.md) | done (events open) |
| `COMMON\*.DEM` | attract-mode demo input recordings (3960 bytes) | [AUDIO.md](AUDIO.md) (misc) | identified |
| `COMMON\INGAME.XH` | XA index for `XA\INGAME.XA` | [AUDIO.md](AUDIO.md) | identified |
| `XA\INGAME.XA` | interleaved XA-ADPCM (Form 2) | Sony XA | standard |
| `CUT\*.STR`, `SOL\*.STR`, `EOL\*.STR` | MDEC video (start / end of level, cut-scenes) | Sony STR v2 | standard |
| `*\BUFFERn.DUM` | copies of a VRAM HOG, disc filler | [VRAM.md](VRAM.md) | junk |
| `DUMMY1-3.DAT` | STR video sectors, disc filler | - | junk |

## One-command extraction
```
python docs/formats/tools/extract_all.py "Syphon Filter (v1.0).bin" -o local/export [--levels A,B] [--all-anims]
```
Detects the game from the executable, unpacks the disc, every FOG / RFF / HOG, and writes an
organised tree: `common/png` (all TIMs, including the HOGs embedded in the executable),
`common/sound`, and per level `world.gltf` (textured), `models/*.gltf`, `characters/*.gltf`
(skinned; the player with every animation), `sound/<bank>/*.wav`, `music/*.mid`, `png/menu`,
`level.json` (and SF1 `mission.json`), plus `mplayer/` characters for SF2/SF3.
Each step is logged to `extract_log.txt`; a failing step is logged and skipped. STR movies and
XA audio stay in `disc/` (standard Sony formats). Checked on the extracted retail discs (PARK: world 40 783 triangles / 40 textures, 52 objects, 5 characters (GABE with all 151 player animations), 4 sound banks + 2 MIDI sets, level.json, mission.json).
Give an already extracted disc folder instead of the image to skip the ISO step. Output goes
only to `-o` - keep it in an ignored folder such as `local/`.

## Coverage

"Extractor-ready" = the layout is known well enough to convert the data without running the
game, and a tool in `docs/formats/tools/` does it (or the format is a Sony standard).

| Format | Doc | SF1 confidence | Extractor-ready | Tool |
|---|---|---|---|---|
| FOG container | [FOG.md](FOG.md) | high | yes | `fog.py` |
| HOG archive | [HOG.md](HOG.md) | high | yes | `hog.py` |
| SLF / VLF / DLF images | [RFF.md](RFF.md) | high | yes | `rff.py` |
| VRAM pages, VLF, ZCLUT | [VRAM.md](VRAM.md) | high | yes | `vram.py` |
| TIM | [TIM.md](TIM.md) | high (Sony) | yes | `tim.py` |
| EMD world sectors | [EMD.md](EMD.md) | high (light/rot-box entries, poly word 3 open) | yes: textured glTF / OBJ+MTL (per-sector VRAM pages, vertex colours) | `gltf.py`, `models.py` |
| GMD / HMD models | [MODELS.md](MODELS.md) | high (skeleton / part matrices resolved) | yes: skinned glTF with skeleton + textures; GMD glTF | `gltf.py`, `models.py` |
| HAN / UPR / LWR animations | [ANIM.md](ANIM.md) | high (root-motion steps medium) | yes: glTF animations on the HMD skeleton | `gltf.py`, `anim.py` |
| Level BIN / DAT | [LEVEL.md](LEVEL.md) | high (object parameter words medium; SF1 levdata header traced, 0x0C-0x4B open) | yes (JSON: objects, paths, generators, activation, visibility) | `ovltext.py` | SF1 briefings / objectives from the level-spec overlays |
| `level.py` |
| VH / VB / MMD / XH audio | [AUDIO.md](AUDIO.md) | high for VAB/SEQ/SEP (sound-event fields and XH low) | yes: WAV per sample (loops, unity note), MIDI per sequence; XA/STR standard | `rff.py` (split), `sound.py` |
| Text / fonts | [TEXT.md](TEXT.md) | medium | yes (plain text, font TIMs) | `hog.py`, `tim.py` |
| Mission text (briefings, objectives) in level overlays | [LEVEL.md](LEVEL.md#sf1-mission-text-briefings-objectives) | high | yes (JSON) | `ovltext.py` |
| Weapon table (`gWeaponInfo` in the EXE) | [MISC.md](MISC.md#weapon-table-in-the-executable) | high (a few flags open) | documented (32-byte records) | - |
| DEM demo input | [MISC.md](MISC.md) | high (reader traced) | yes (6-byte pad records, trivial) | - |
| STR / XA | - | Sony standard | yes (standard tools) | `psxdisc.py --raw-xa` |

Level scripts (`.SS`) exist only in SF2/SF3 and are documented by the data agents
(SF2/SF3 `docs/LEVEL_SCRIPTS.md`).
## Tools (`docs/formats/tools/`)

The tools live under `docs/formats/tools/` so that changing them never touches the
provenance digest of `tools/`. `tools/assets/` is a frozen first version kept only because
removing it would change that digest; use the copies here.
| Tool | Purpose |
|---|---|
| `psxdisc.py` | ISO9660 reader for raw/cooked PS1 images; list / extract |
| `fog.py` | list / extract FOG containers (SF1 16-char names, SF2/3 20-char) |
| `hog.py` | list / extract HOG archives; `--scan` finds HOGs embedded in other files |
| `models.py` | EMD / GMD / HMD parsing and OBJ export |
| `gltf.py` | glTF 2.0 export: skinned characters + animations, GMD objects, textured world; `check` re-parses an export |
| `anim.py` | HAN/UPR/LWR animation decoder |
| `rff.py` | split DLF/SLF images, report VLF page mask |
| `tim.py` | TIM listing and PNG conversion |
| `vram.py` | rebuild level VRAM from VLF/VRAM HOG, render pages |
| `psximg.py` | shared colour / TIM / PNG helpers |
| `ovltext.py` | SF1 briefings / objectives from the level-spec overlays |
| `extract_all.py` | one-command extraction of a whole disc (see above) |
| `level.py` | level BIN / DAT and common table files (DISK*.INF, GLOBAL.DAT) to JSON |
| `sound.py` | sound banks to WAV + JSON (SF1 VAB, SF2/SF3 SBNK), SEQ/SEP/MMID to standard MIDI |



