# Landing nfb11_tree6140 (2026-12-08): `PRIORITY nfb11`, 0x00AD6140's tree operator= self and the 0x00AD7050 port

Agent NFB11 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB11.md`, item 1), run tree6140; follows `batches/2026-12-08_landing_nfb10_quad`.
- 0x00AD6140: self respelt from map::operator= to the STLport map<ul,CCR> tree `??4?$_Rb_tree@K...QAEAAV01@ABV01@@Z` (the spelling 0x00ACA450 binds).
  map::operator= is the forwarder 0x00AD64A0 (FableWin: map op= 28 bytes, _Rb_tree op= 230). 0x00AD6140 now has one spelling (D-NFB10-2 closed).
- 0x00AD7050 COptimisedVertex::operator=: ported off its local STLport map / set models onto the shared headers (D-NFB10-3 closed). Its three
  local-model bindings are deleted (TABLE_CHANGES.tsv).
- F-NFB10-6 (leaf_given widening for 0x00AD1FC0 / 0x00AC6E80): already done in main.
- T3: `nf313 0x00AD6140` (0x00AD7050's local STL model tag port) is resolved and removed (T3_PULL.tsv).
- Tracker: exactly the 2 expected moves (0x00AD3E30 split_unknown -> agree_std, 0x00AD6140 split_fixable -> agree_std). pk, witness PASS.
- Derived witness add skipped: `??4?$_Rb_tree@KKU?$_Identity@K@std@@...` -> 0x00AD3720 (the set<ul> tree operator= 0x00AD7050 now calls by its
  STLport spelling). 0x00AD3720 has no landed self yet, so the line waits for that row (DERIVED_TABLE_CHANGES_skipped.tsv); its current bindings are a
  stand-in `??4STree_00ad3720@@...` (witness 0x00AD6360) and a short-form tree spelling (witness 0x00AD6B50).
