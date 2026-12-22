# B_SPEECH_1: CGlobal_DebugCycleThroughSpeechScript::Main 0x00EE91E0 + 8 owner replacements

Producer: account B, on the owner's direct request (2026-12-21, "Land the nine functions"). The addresses are outside B_LIST; they are claimed in
COORDINATION_CLAIMS.tsv. B does not land: this kit is for A's queue.

Owner decision (2026-12-21): the factory-address helper (`TrophyFactoryAddress`, the address of another class's factory) is allowed for this function
and its companion rows, as it was for the arena group of kit MC2_CF_1. Background and trials: `docs/journal/2026-12/2026-12-21_00ee91e0_unblock.md`.

## Row (new)
- 0x00EE91E0 `?Main@CGlobal_DebugCycleThroughSpeechScript@NScript@@UAEXXZ`, 613 B, slot 2 of vftable 0x012F54B4. Source and test: Codex pass 33
  `rows/00ee91e0`. The body is the in-class Main of `engine/CGlobal_DebugCycleThroughSpeechScript.h`, landed with the pass 33 headers. No header changes here.

## Why a group
The unit matches only with the two registered factories referenced (565 B without the Trophy Dealer's). That makes it emit pick-any copies of landed
functions whose rows defined them strongly. Those rows now use the same in-class headers, so each copy is one identical pick-any body.

## Owners replaced
| address | self | source |
|---|---|---|
| 0x00EE9450 | CGlobal_DebugCycleThroughSpeechScript::Alloc | the 0x00EE91E0 text; without the Trophy helper its copy of Main is 565 B |
| 0x00EE80A0 | CV_TrophyDealerScript::Alloc | the same text without the speech class; new test (below) |
| 0x00EE6D30 | CV_TrophyDealerScript constructor | same |
| 0x00EE80E0 | CV_TrophyDealerScript deleting destructor | same |
| 0x00EE6E90 | CV_TrophyDealerScript::Main | same |
| 0x00EE71A0 | CV_TrophyDealerScript::HilightGuildTeleporter | same |
| 0x004D0740 | `_Rb_tree<unsigned long,...>::~_Rb_tree` | `stlport/fable_map.h`, the form of the landed 0x004AC140 |
| 0x004D0E20 | `set<unsigned long>::~set` | `stlport/fable_map.h`, the form of the landed 0x004AC8A0 |

- Tests: the landed tests are kept, except 0x00EE80A0, whose unit now also holds Main and the marker thread. Its new test is the pass 33 fixture
  without the speech half and links the row object. A copy with one expected value broken fails.
- The evidence comments of each replaced row are carried over. Lines about the old local class models are replaced by a `Model:` line.

## Names
- 0x004D0740 and 0x004D0E20 were the made-up `??1CRetailTree_erase004cf810@@QAE@XZ`. Only this order gives 613 bytes in 0x00EE91E0 (exchanged: 622).
- 0x00AE7150, the third byte-identical copy, keeps the made-up name: it has no caller and no evidence names it.
- TABLE_CHANGES binds five landed functions of the Trophy vftables (0x00EE76A0, 0x00EE6E80, 0x00EE7190, 0x00EE6E90, 0x00EE80E0). Each symbol is the
  row's landed Leaf, and retail's vftable slot holds the address.

## Vftables
The script classes have no RTTI, so vtgate2 finds no retail table. `vtnortti` reads every slot OK in all seven objects (`logs/vtnortti_*.txt`).

## Gate facts
- `logs/land_check.log`: KIT_B_SPEECH_1_GATES_PASS at the A tip in `logs/GATED_AT.txt`. A's later commits up to the final sync touch no file or table line of the kit.
- Link: row 0 LNK2005; owners 0 (their HEAD objects: 5 LNK2005 / LNK1169 lines). Tracker: 3 moves, all from `standin` (0x004D0740 agree_std, 0x004D0E20 agree_pdb, 0x00AE7150 agree_unverified).
- Step 6b reads 76 definers of the new selves, 75 identical. **The other one needs `SHIP_DIFFCOPY_OK=1` after your review:** landed 0x00ACD0E0 already holds a
  differing, unreferenced pick-any copy of `??1?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAE@XZ` at HEAD. Its includes hold no kit file, so the kit neither
  makes nor changes it. Its home 0x004D0E20 comes first in catalog order.
- The step 6b cache was filled on B's side by batched cl calls (many sources a call, same flags, orphan_check.py's own key and symbol code). 300 of 300
  sampled entries were identical to the gate's own. The gate scripts are unchanged.
- No home change in the rule 3 sense.

## Landing
- Queue subject: `land: CGlobal_DebugCycleThroughSpeechScript::Main 0x00EE91E0, the last needed function without a row, with its eight companion rows on the shared headers`
- Body: `The owner allowed its factory-address helper (2026-12-21). The two unsigned long set destructors 0x004D0740 / 0x004D0E20 get their STLport names; the Trophy Dealer rows and the speech Alloc move to the pass 33 shared headers so every pick-any copy is one body.`
- For A at landing (B may not edit these files):
  - `EXTRA_RULES.md`: record the owner decision above. The 2026-12-08 rule against helpers that take a different function's address stands for every other row.
  - `docs/HANDOFF.md`, `docs/journal/2026-12/2026-12-21_needed_code_audit.md` and `2026-12-21_00ee91e0_unblock.md` still say 0x00EE91E0 is held.
