# Landing def67_hover8 (2026-12-09): UpdateHoverAnim re-ported on the shared headers (beh71 last row)

Agent DEF67 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF67.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- Row 0x008EA9F0 `?UpdateHoverAnim@CModeHoverBase@NCreatureMode@@AAEXXZ`: self unchanged, strict HEADER_POLICY -> RELOCATION_MATCH on the shared
  headers (the held row of `pending/2026-12-09_def66_held`).
- Table: 2 deletes (the made-up CAnimQueue erase / push_back spellings at 0x008EBF30 / 0x008EBF90) and 2 adds (the STLport self spellings those
  rows landed with in def66_hover6).
- Header `engine/CAnimSet.h`: add-only opt-in `FABLE_RETAIL_CANIMSET_ISLOOPING` (IsLooping: FableWin only, one PDB, used as proven per the
  2026-11-30 rule). Coordinator ppid over 167 includers: differ_raw=0.
- Gates: pre PASS; lander 1 landed, 0 held; multi-target 21 -> 21; tracker exactly the 2 expected moves (008ebf30, 008ebf90: split_unknown ->
  agree_std); re-witness 1 of 1 (control 5 of 5).
- pk: one finding, waived under NF532-4 (identity): gained `??0CAnimInit@@QAE@EKJW4EAnimUpdateMode@@_NKJ@Z` (bound at 0x005B33F4, 59 v 49 bytes,
  `n n`). Coordinator check on the landed tree: `symeq.py` gives d31c11b6c493, 24 instructions, for both this row's copy and the copy in the
  landed row 0x008EACB0 (OnActivate), so the row adds no new inline body, only another copy of an existing T3 symeq debt.
