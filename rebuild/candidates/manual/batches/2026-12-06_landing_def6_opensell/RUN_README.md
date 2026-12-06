# runs/opensell (agent DEF, 2026-12-06, round six): 0x005AC0EE respelt to CTCInventoryTrade::OpenActualSellInventoryPC (NAME_FIXES PRIORITY def5)

land_scripted run dir, 1 row, worktree 478e3f6186.
- **0x005AC0EE:** HEAD's free stand-in `?Dest_val@@YIXPAX@Z` (dv_h1 + dv_h2_005a4cdd) re-authored as the twin of the landed 0x005AC0FE:
  `DeleteComponents(); ConstructActualSellInventoryPC();` on engine/CTCInventoryTrade.h (FABLE_RETAIL_CTCINVENTORYTRADE + _CLOSEINVENTORY +
  _PCINVENTORY + the new add-only _OPENACTUALSELLINVENTORYPC), `#pragma optimize("s", on)`. Name: Ego_r.pdb 0x0061BCA4 + FableWin.pdb
  0x02330ADF `?OpenActualSellInventoryPC@CTCInventoryTrade@@QAEXXZ`.
- **Header:** headers/engine/CTCInventoryTrade.h = repo HEAD + the declaration-only opt-in (HEADERS.txt). hdrcheck2 on the overlay:
  `FABLE_RETAIL_CTCINVENTORYTRADE_OPENACTUALSELLINVENTORYPC=same[172]`, 0 DIFF (evidence/hdrcheck2_overlay.txt).
- **Table:** add `?ConstructActualSellInventoryPC@CTCInventoryTrade@@AAEXXZ 005a4cdd` (witness 0x005AC0EE). DeleteComponents is already
  bound (witness 0x005AE972). HEAD's dv_h1 / dv_h2 had no lines.
- **Binders:** the one caller CWorld::EAOpenPCSellTradingMenu 0x0062C840 already binds the new spelling (table line, witness 0x0062C840).
- **Tests:** tests/005ac0ee_test.cpp (behaviour test, as 0x005AC0FE's; keeps the PassPattern). **Catalog:** relabel.tsv.
- **Tracker:** 0x005AC0EE split_fixable -> agree_pdb (EXPECTED_MOVES.tsv). **land_check pre:** PASS (lc/r6_opensell).
