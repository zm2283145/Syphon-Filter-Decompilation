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

## Open questions
- Exact SF1 addresses/layout of the letter-coordinate tables (port from SF2's matched data).