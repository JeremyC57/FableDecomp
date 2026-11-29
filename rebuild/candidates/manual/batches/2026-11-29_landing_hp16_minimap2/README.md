# HP16 landing (2026-11-29): MiniMap unit 2, 0x00437800 AddGuildSealMessage and 0x00437930 AddMoralityChange

The checks are in `2026-11-29_landing_hp16_ctcps/README.md`, and the hand-back is in `pending/2026-11-29_hp16_handback/`.

- **0x00437800 `?AddGuildSealMessage@CPlayerGui@@QAEXABVCCharString@@J_N@Z`:**
  - Now on engine/CPlayerGui.h plus the drawer's HP16_DECLS.
  - Leaf raw-equal (11 B); strict RELOCATION_MATCH on both sides.
  - Catalog relabel applied first: `_global::Forward_AddMessage_via0x1d0_00437800` -> `CPlayerGui::AddGuildSealMessage`.
  - The tracker narrows it 3 -> 2 spellings. 0x008918C0's `ShowGuildMasterMessage` stand-in is what remains.
  - DEBT `header_port_field_no_exact_map` closes (the row no longer models CPlayerGui locally).
- **0x00437930 `?AddMoralityChange@CPlayerGui@@QAEXJ@Z`:**
  - Strict goes HEADER_POLICY -> MATCH; leaf raw-equal (16 B).
  - Tracker: split_fixable -> agree_pdb.
  - CDrawStatUpdates stays a row-local model (RHP16-2).
- **Copies:** each row adds one pick-any `??C CCountedPointer` copy, NOADDR and not leaf-referenced.
- **Table:** no change.
- **`??_7` / `??_R` / `??_G`:** 0 in both lander objects.
- **Open:** 0x00437920 is `?AddRenownChange@CPlayerGui@@QAEXJ@Z` by donor order (HP16 NAME_FIXES). It is relabelled only together
  with its unit (HOLDS).
