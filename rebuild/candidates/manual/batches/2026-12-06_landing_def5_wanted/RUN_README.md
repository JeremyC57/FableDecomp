# runs/wanted (agent DEF, 2026-12-06): 0x005AC0FE respelt to CTCInventoryTrade::OpenActualWantedInventoryPC (agent DEF NAME_FIXES)

land_scripted run dir, 1 row. Worktree 3006a707b0 for compiles.
- **Row:** HEAD defined the free stand-in `?Dest_val@@YIXPAX@Z` (dv_h1 + dv_h2_005a5b31). rows/005ac0fe.cpp defines
  `?OpenActualWantedInventoryPC@CTCInventoryTrade@@QAEXXZ` (Ego_r.pdb S_GPROC32 16 bytes + FableWin.pdb 0x02330AFE) on
  engine/CTCInventoryTrade.h: FABLE_RETAIL_CTCINVENTORYTRADE + _CLOSEINVENTORY (DeleteComponents 0x0059C8AE) + _PCINVENTORY
  (the private ConstructActualWantedInventoryPC 0x005A5B31) + the new add-only `_OPENACTUALWANTEDINVENTORYPC` (declaration only; the
  header ships in headers/, HEADERS.txt). Size TU: `#pragma optimize("s", on)` after the includes (unaligned entry, as the sibling
  OpenActualBuyInventoryPC 0x005AE972). tests/005ac0fe_test.cpp: behaviour test, PassPattern kept.
- **Table:** one add, `?ConstructActualWantedInventoryPC@CTCInventoryTrade@@AAEXXZ` 0x005A5B31 witnessed by this row (no line bound
  0x005A5B31 before; HEAD's stand-ins had no lines). DeleteComponents is already bound (witness 0x005AE972).
- **Binders:** none landed; the one caller EAOpenPCWantedTradingMenu 0x0062C890 is in batches/b14 (WAITS on this run).
- **Census:** `?Dest_val@@YIXPAX@Z` is still defined by six other landed rows (0x005AC0EE, 0x00744F80, 0x00856B10, 0x005FE830,
  0x00692910, 0x007FB230 per source grep); it has no table line, so nothing to keep or delete.
- **Catalog:** relabel.tsv 0x005AC0FE -> CTCInventoryTrade / OpenActualWantedInventoryPC. **Tracker:** EXPECTED_MOVES.tsv standin -> agree_pdb.
- Found on the way (agent NAME_FIXES.tsv): 0x005AC0EE is the 16-byte twin OpenActualSellInventoryPC; 0x0059C8AE's self is a
  CTCInventoryTrade_Retail stand-in scope.
- **.drectve:** head and new equal (evidence/drectve_*.txt).
- apply_table --dry on the repo root: 0 misses, 0 new multi-target (evidence/apply_table_dry.txt).
