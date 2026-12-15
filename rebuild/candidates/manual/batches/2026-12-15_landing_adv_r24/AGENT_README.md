# Advisor work kit r24: the two ImeUi behaviour tests include the real unit (Codex Q7, 2026-12-15)

Codex's Q7 answer (`pending/2026-12-15_codex_answers/q7/`, read as text, nothing run from it) is used here. The behaviour tests of
0x00CB48A0 ImeUi_ProcessMessage and of its thin row 0x00CB2590 ComposeCandidateLine now include the row's actual translation unit once,
instead of a pasted copy (RULINGS A4.4). Nothing is landed. Gated by `land_check.sh` on origin/FullDecomp 88ef04724c. A passing run ends with
`ADV_R24_GATES_PASS` (`logs/land_check.log`).

## Changes (in-place replacements; no new rows, no renames, no table change)
| file | change |
|---|---|
| `src/compiled/00/cb/global_ImeUiProcessMessage_00cb48a0.cpp` | Codex's text plus a kit comment. A test-only switch, FABLE_TEST_IMEUI_PLATFORM, sets FABLE_IMEUI_IMPORT to empty. Without it, which is every production build, FABLE_IMEUI_IMPORT is `__declspec(dllimport)` as before. |
| `tests/00/cb/global_ImeUiProcessMessage_00cb48a0_test.cpp` | Codex's test plus a header line: defines the switch, includes the unit, and uses typed __stdcall platform fixtures |
| `tests/00/cb/global_ComposeCandidateLine_00cb2590_test.cpp` | the same for the thin row; it checks the file static directly |

The thin 0x00CB2590 production file is unchanged.

## Gates (`logs/land_check.log`)
- Strict headers + strict leaf: 2 / 2 MATCH or RELOCATION_MATCH with test PASS. Both new tests pass.
- **Production objects unchanged:** whole-object equality v HEAD (`objeq_rename`, empty RENAME.tsv) passes for both rows.
  - 00cb48a0: OBJEQ_RENAME PASS (0 map lines, 18 sections, 96 symbols).
  - 00cb2590: OBJEQ_RENAME PASS (0 map lines, 18 sections, 96 symbols). Option S: its object is the 00cb48a0 unit.
- pk_all: 0 NEQ.
- vtgate2: no vftables.
- Owner link: 0 LNK2005 symbols gained. The link uses one object per TU (OPTION_S); the HEAD-objects control shows 4 lines only because the two HEAD objects are the same unit.
- Tracker: 0 moves, expected 0.
- `reloc_bindings.tsv` is unchanged.

## Landing
Independent of the other kits. `KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv`, kit r24.
