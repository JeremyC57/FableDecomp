# HP31 landing (2026-11-30): 11 virtual overrides ported onto six header opt-ins

The hand-back is in `pending/2026-11-30_hp31_handback/`, and rulings HP31-1 / HP31-2 are in BRIEF_NF_BATCH.md. The headers landed
first (`../2026-11-30_landing_hp31_headers/`).
- **Batches:** `_tc_overrides/` (this one), `_cmap_sizes/`, `_clickable_guard/`, `_door_onserialise/` and
  `_stockitem_oncreate_held/`.
- **Result:** agree_pdb 32,081 -> 32,092. HP31 attempted 11 rows and all 11 landed.
- This was the first landing run with `coordinator/land_all.sh`.

## The rows
- **tc_overrides:**
  - 0x00730580 `?OnCreate@CTCDoor@@UAEXXZ`;
  - 0x007F4ED0 `?OnSerialise@CTCStockItem@@MAEXAAVCPersistContext@@_N@Z`;
  - 0x007F5050 `?OnInitialActivate@CTCStockItem@@UAEXXZ`. It deletes `?Check@CTCStockItem_Methods@@QAEHXZ 007f4fc0`: 0x007F4FC0
    narrows from 4 spellings to 3.
- **cmap_sizes:** 0x00827850 / 0x00827860, `?DrawGetHeightMapSizeX` / `Y@CMap@@UBEJXZ`. They answer T3 nf324 lines 2429 / 2430.
- **clickable_guard:**
  - 0x0053D130 / 0x0053D140: CMenuEntry OnLeftClicked / OnRightUnclicked;
  - 0x0054DB40: CFrontEndButton OnRightUnclicked (`MAE`);
  - 0x007B5010: `?HasFrameUpdate@CTCGuard@@UBE_NXZ`, FableWin only (one PDB). It is relabelled from `vfunc_8`.
- **door_onserialise (HP31-2):** 0x00731170 `?OnSerialise@CTCDoor@@UAEXAAVCPersistContext@@_N@Z`.
  - Its callee is now the PDB `?Open@CTCDoor@@IAEX_N@Z`, already in the table under 0x007310C0.
  - It deletes `?Open@CTCDoor_Methods@@QAEX_N@Z 00730c00`. 0x00730C00's self respell goes to NF529.
  - It answers T3 nf309 on its own text: the binder moves onto the retail model view.
- **stockitem_oncreate_held (HP31-1):** 0x007F4E80 `?OnCreate@CTCStockItem@@UAEXXZ`, with HEAD's `GetSubDef<CStockItemDef>` stand-in
  copy kept as debt.

## The coordinator's checks
- **Names:** all 11 selves are in a PDB set: 10 in Ego_r + FableWin, and `HasFrameUpdate` (const) in FableWin only.
- **Census of the two deletes:**
  - the slot reader on fresh 0x007306C0 (which also calls Open) binds no `CTCDoor_Methods` symbol;
  - 0x007F5070 binds only `?GetStockHolder@CTCStockItem_Methods`;
  - no other source calls the stand-in Check.
- **T3:** nf324 2429 / 2430 and nf309 were pulled before pre and closed after the tracker, on their own text. They are in
  `../2026-11-30_landing_hp31_cmap_sizes/T3_CLOSED.tsv`.
- **land_all.sh:** pre OK x5; land 3 + 2 + 4 + 1 + 1, 0 held; multi-target 21 -> 21; relabel 1.
- **Tracker:** against the post-P0c rec dump. Exactly 11 expected moves, giving agree_pdb 32,092. The expectation came from HP31's
  tracker compare plus 0x007F4E80 standin -> agree_pdb.
- **pk:** 0 NEQ on the 10 rows. 0x007F4E80 stopped at pk by design (HP31-1). The coordinator checked by hand:
  - the whole object HEAD v new differs only in the self's name and in a 4-byte pick-any helper;
  - that helper changed from `?GetThing@CTCStockItem_Methods` to `?GetParentThing@CTCBase`, a COMDAT move, `leafref n` / `reach n` on
    both sides;
  - the `GetSubDef` COMDAT's bytes and relocations are identical (NEQ 25 v 162 on both sides).
  - Witness was then run by hand: 0 missing.
- **Re-witness:** 0 missing pairs in all five runs.
  - The controls are 0 of 0. The pre-landing table held exactly two lines witnessed by these 11 rows, the two deleted ones, so there
    was nothing to reproduce.
