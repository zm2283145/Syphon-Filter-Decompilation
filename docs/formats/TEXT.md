# Text, menus and fonts (SF1)

**Confidence:** medium (locations verified in the files; renderer names from SIPHON.MAP).

## Where strings live
SF1 has no separate string database: all text is compiled into code/data.
| Place | Content |
|---|---|
| `SCUS_942.40` .data/.rdata | HUD/pick-up messages (`String*Msg` functions, `gStringFillerText`, `gLevelPrettyNames`, `gLoadingStringFmt`) |
| level overlay `<level>.OVL` (also embedded in `DLF.RFF`) | mission briefing / radio text, right after the overlay's 0x18-byte header (`Terrorist resistance is heavy...`) |
| `MENU.OVL`, `TITLE.OVL` | menu captions (`Briefing\nOptions\nWeapons...`, memory-card messages) |
| `MENU.HOG` `WEAPDESC.TXT` | inventory weapon descriptions: plain CRLF text, one block per weapon starting with its upper-case name (`SILENCED 9MM`), tab-separated stat lines (`Fire rate\tIII`), `*` separators |
| `MENU.HOG` `ZZZZZZZZ.PAD` | literal text "This file is needed to prevent the much despised last-sector bug." + zeros - CD padding, not data |

Strings are 8-bit ASCII with `\n` line breaks; `%s`/`%d` placeholders are formatted with
`sprintf` before `TextAddString*`.

## Fonts
`COMMON\INTRFACE.HOG` holds `FONTA.TIM`, `FONTB.TIM` (4640 bytes each) and `FONTC.TIM`
(10876 bytes): 8-bit TIMs uploaded to fixed VRAM positions. Glyphs are not described by a
file - the per-character UV rectangles are tables in the executable (SF2's matched data:
`mCapitalLetterCoords`, `mLowerLetterCoords`, `mNumberCoords`, `mMiniLetterCoords`,
SF2 `src/data/text_letter_coords.c`; SF1 has the same scheme). Text is drawn as sprites by
the `Text*` system (`TextInitialize`, `TextSpriteInitialize`, `TextAddWindow`,
`TextAddString`, `TextStringRect`; `s/text.c`).

## String handles and records

US 1.0 uses the low byte of a handle as a slot and the high byte as a generation.
The lookup at `0x80083584` reads the generation at record offset 21, compares
it with the handle, then checks that the slot is below 40. The table starts at
`0x80120A98` and its records are 28 bytes apart. In the November prototype,
`TextStringMakeNoise`, `TextSetStringSpeed`, and `TextStringLength` select
one of 50 records at `0x80120BE0` by slot alone. Other text APIs can apply
different validation rules.

| Record offset | Observed use |
| --- | --- |
| 12 | Unsigned 16-bit string length. Chain mode sums this field across records. |
| 20 | Flags byte. `TextStringMakeNoise` sets or clears bit 2. |
| 21 | Generation used by the retail lookup. |
| 22 | Unsigned 16-bit speed. `TextSetStringSpeed` returns the previous value. |
| 24 | Address of the next string record, with zero ending the chain. |

The SF1 prototype map names all three public routines. The SF2 prototype map
also names a corresponding lookup `iGetString` at `0x800A39FC` and its table
`mStringCache` at `0x801390A4`. That lookup uses the same 28-byte stride,
generation offset, and order of checks, with a limit of 64 slots. These two
spellings are cross-game evidence. The SF1 lookup and table currently have
authored identifiers in the matching source.

## Open questions
- Exact SF1 addresses/layout of the letter-coordinate tables (port from SF2's matched data).