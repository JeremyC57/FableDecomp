# BEH64 run u8G (land_scripted): 0x00848730 CCreatureAction_PickUpGoods::PerformAction, binder of the uCG ctor (1 row) -- HELD for a ruling
- Respell: the row-local mode class moves into NCreatureMode and its ctor takes CThing&, so the call relocates to ??0CModeCarryingGoodsStand@NCreatureMode@@QAE@AAVCThing@@@Z
  (= 0x0073FCE0's uCG self); the owner pointer is dereferenced at the call. Leaf EQ 275; the only relocation change is that one undefined symbol.
- TABLE_CHANGES (1): replace the made-up ctor binding line (witness 00848730) by the PDB spelling.
- Grade: non-strict RELOCATION_MATCH + PASS (logs/vland_n1.log); strict headers HEADER_POLICY with the same four SHARED_HEADER_AVAILABLE warnings as HEAD's own
  source (logs/vland_head_strict.log; R57-3 parity).
- **Blocker (why held):** pk_all keeps one leaf-referenced, reachable NEQ copy, ??$GetSubDef@VCCarryableDef@@@CDefClassBase@@... (0x005CC10E, 182 v 162 bytes),
  identical at HEAD (the reason BEH round five held u3 under RN-W2B-1). Retail's kept copy is /Os; this /O2 TU needs the visible noinline body (without it the
  leaf DIFFERs: 295 v 275), and VC7.1 instantiates it at end of TU under the final pragma state: a trailing `optimize("s")` makes it EQ but turns the
  CCountedPointer<CModeBase> ctor 0x00718A00 and CVectorMap::LowerBound 0x0040F020 copies NEQ; an explicit instantiation under a scoped pragma (before or
  after the leaf) changes nothing. symeq: the same copy (da6d75b94975) is emitted by landed 0x00848500 and 0x00848B70 and by HEAD's 0x00848730.
- pk (worktree and main HEAD bindings): EQ 3 / NEQ 1 (that copy) / NOADDR 23.
- land_check pre (no-claim copy): PASS.
- Not run: wsweep / evidence/LINK_R52.txt (context). The new-row witness sims printed NOPRECHECK for the new rows (no precheck entry in the shadow): the new rows were not witnessed.
