# T1B11 held rows (2026-12-08)

Agent T1B11 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B11.md`) landed b1, 0x00E06440 (`batches/2026-12-08_landing_t1b11_b1`). It held two
rows. Drafts are in `drafts/`, and HELD.tsv / NOTES.md give the diagnosis.

## Held
- **0x00D27D20 CQ_EndGameScript::DoTheCoolEffects** (frame_slot_residue).
  - Size 4683 EQ and code EQ except 36 [esp+X] pairs.
  - Shape fixes found:
    - the loop head `for (;;) { do { if (IsActiveThreadTerminating()) return; } while (0); ... }`;
    - the `>= UpperBarLimit ... else if (> Stage3FX)` cascade.
  - What remains is c2's slot ranking: effect1 / teleporter_effect swap, effect4 / temp swap, and the tier-block temporary order.
  - Not tried: TRetVoid.
- **0x00D109F0 CQ_BanditCampBossBattleScript::BanditKingMissionProcess** (inline_split_residue), 3860 v 3890.
  - Retail expands the implicit ~MovieBase at the Theresa cut-scene block; ours calls the 25-byte COMDAT. This is the same family as the held
    0x00D0FE80.
  - The frame is 0xAC v 0xA4.

## Tools
- `drafts/fas.sh <src> [func]`: one function's /FAs frame map, so one compile shows c2's slot ranking.
- `drafts/gname.py`: names the indirect Game-interface calls.

## Left (queue `PRIORITY t1b12`, `T1B12_ROWS.tsv`)
- Never attempted: 0x00F1CCE0, 0x00CE1C90, 0x00D45DD0.
- Held with drafts: 0x00D27D20, 0x00D109F0, 0x00E8D2D0, 0x00D0FE80, 0x00D767F0.
- The seven T1B3 rows stay held.
