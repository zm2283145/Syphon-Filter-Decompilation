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

## Coverage

| Format | SF1 | SF2 | SF3 |
|---|---|---|---|
| FOG container | high | - | - |
| HOG archive | high | - | - |
| RFF (SLF/VLF/DLF) | high / medium | - | - |
| VRAM pages / TIM | high | - | - |
| World sectors EMD | high (tables partly open) | - | - |
| Models GMD / HMD | high | - | - |
| Animations HAN/UPR/LWR | high | - | - |
| Level BIN / DAT | medium (header high, records partial) | - | - |
| Audio VH/VB/MMD/XA | medium (bank structure high, event fields open) | - | - |
| STR / XA | standard | - | - |

## Tools (`docs/formats/tools/`)

The tools live under `docs/formats/tools/` so that changing them never touches the
provenance digest of `tools/`. `tools/assets/` is a frozen first version kept only because
removing it would change that digest; use the copies here.
| Tool | Purpose |
|---|---|
| `psxdisc.py` | ISO9660 reader for raw/cooked PS1 images; list / extract |
| `fog.py` | list / extract FOG containers (SF1 16-char names, SF2/3 20-char) |
| `hog.py` | list / extract HOG archives |
| `models.py` | EMD / GMD / HMD parsing and OBJ export |
| `anim.py` | HAN/UPR/LWR animation decoder |
| `rff.py` | split DLF/SLF images, report VLF page mask |
| `tim.py` | TIM listing and PNG conversion |
| `vram.py` | rebuild level VRAM from VLF/VRAM HOG, render pages |
| `psximg.py` | shared colour / TIM / PNG helpers |



