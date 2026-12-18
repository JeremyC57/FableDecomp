# Kit P1_GD_BH_1: the CQ_BountyHuntScript paired pilot, 7 homes drop a stray destructor line and 7 ??_G rows become Option S thin rows of them, 7 strong duplicates cleared, 0 tracker moves

Gated at d3a0c2a282: `KIT_P1_GD_BH_1_GATES_PASS`, 94 s (`logs/gate_P1_GD_BH_1.log`). Built by pipeline5 `pl_decl.sh` (header-only DECL.tsv plus GTHIN.tsv; respell_batch `build --decl --gthin`, pl_gthin.py).

**Symbols cleared: 7** (gate step 7b owner link: HEAD owner objects LNK2005/LNK1169 lines 8, kit owner objects 0; LNK2005 symbols or definers gained 0). The 8 HEAD lines are 7 LNK2005 plus the LNK1169 summary; the 7 symbols are the Alloc of CBH_GangDeputy1, CBH_GangDeputy2, CBH_GangGrunt, CBH_GangGruntSpawn, CBH_GangLeader, CBH_Hostage1 and CBH_Hostage2: each ??_G row carried its own strong copy of its home's Alloc and now includes the home instead (Option S), so the Alloc has one definer.

**P1_DECL_BH_1 copies.** All 20 copies of P1_DECL_BH_1 are landed at the base (722e5ac471), so none is in this kit.

Rows proven: 14; lines left: 0 (LEFT.tsv); predicted moves: 0; tracker check: matches (0 moves).

**??_G thin rows (coordinator ruling 2026-12-18).** 7 ??_G rows become Option S thin rows of 7 homes (the 0x004FB310 form, OPTION_S.tsv). Each home drops its local model's user-declared virtual destructor (no shared header declares it): its leaf is leafeq-equal, the rest of its object is unchanged apart from the ??_G COMDAT, and that ??_G is comdat_cmp IDENTICAL to the ??_G row's HEAD copy (GTHIN.tsv); each thin row's ??_G leaf is leafeq-equal. The home's ??_G copy is booked at the ??_G row's address (NOHOME_BOOK.tsv) so gate step 5 grades it against retail.

**Rows.** Homes (destructor line deleted): 0x00D15FC0 0x00D161A0 0x00D15940 0x00D153F0 0x00D16380 0x00D160B0 0x00D16290. ??_G thin rows: 0x00D16090 0x00D16270 0x00D15A20 0x00D154E0 0x00D16440 0x00D16180 0x00D16360 (OPTION_S.tsv, GTHIN.tsv, NOHOME_BOOK.tsv). Gate step 5 books each home's ??_G copy at its ??_G row's address and grades it EQ.

**Name fix.** NAME_FIXES.tsv: 0x00B2AF50 is CEngineSurfaceCompositionManager::CalcColourDifference (?CalcColourDifference@CEngineSurfaceCompositionManager@@AAEMABVCRGBColour@@0@Z; Ego_r.pdb, FableWin.pdb and Ego_d agree, as does the landed row); the labels CMorphManager::ColourDistance_00b2af50 in ghidra_out/labels_chunk200_corrections_2026-10-19.tsv and ghidra_out/labels_callee_canon_2026-10-24.tsv are a descriptive chunk-200 label found in no PDB (coordinator ruling 2026-12-18).

**Addresses taken.** None claimed (no rename, no move). No producer owns the 14 rows (plan6/queue, plan5/assign) and none is in the pause list.

## Landing
- Queue subject: `land: CQ_BountyHuntScript paired pilot, 7 homes drop a stray destructor line and 7 ??_G rows become Option S thin rows of them, leaves unchanged, 7 strong duplicates cleared, 0 tracker moves (pipeline kit P1_GD_BH_1)`
- Body: `Coordinator ruling 2026-12-18 on the ??_G rows: each home drops the user-declared virtual destructor of its local class model (no shared engine header declares it); the home leaf is leafeq-equal and its ??_G COMDAT is comdat_cmp IDENTICAL to the ??_G row copy; each ??_G row includes its home with no code of its own (the 0x004FB310 form) and its leaf is leafeq-equal. Gate 7b owner link LNK2005/LNK1169 lines 8 -> 0 (7 Alloc symbols cleared). NAME_FIXES: 0x00B2AF50 is CEngineSurfaceCompositionManager::CalcColourDifference, the CMorphManager::ColourDistance labels respelled.`
