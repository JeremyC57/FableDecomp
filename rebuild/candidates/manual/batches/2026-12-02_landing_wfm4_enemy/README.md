# wfm4 landing (2026-12-02): unit ENEMY, new row 0x0076CCE0 CTCEnemy::IsEnemyOf + co-row 0x0076D810

Owner order (2026-12-01): finish the closest unmatched rows so they match and land, with PDB names and engine headers and no new
naming work. Round brief: `pending/2026-12-01_wfm4_handback/BRIEF.md`; hand-back `pending/2026-12-01_wfm4_handback/ENEMY/`.

- New row 0x0076CCE0 `?IsEnemyOf@CTCEnemy@@ABE_NABVCThing@@@Z` (Ego_r + FableWin), flag /Gr: RELOCATION_MATCH strict and non-strict,
  test PASS. Its old hold (wfm2 P1: the test modelled every collaborator locally) is closed by R-WFM4-1: the new test pastes the row
  verbatim and drives it on the real engine classes with instrumented stubs (30 scenarios; three verifier mutants all fail it).
- Co-row 0x0076D810 (land_all run `2026-12-02_landing_wfm4_enemy_enemy`): respelled to the const-iterator
  `find_if<_List_iterator<CIntelligentPointer<const CThing>, _Const_traits<...>>, CIsIntelligentPointerToThing>` instance the new row
  binds (FableWin 0x02607A60); leaf raw-equal, 0 status moves, strict HEAD LEAF_MISMATCH -> PASS.
- Tracker: one move, 0x0137574F None -> agree_pdb (`?GTargetingFugitiveMakeThingsEnemies@NGlobalConsole@@3_NA`, Ego_d carved, one PDB).
  agree_pdb 32,880.
- Debt: name_gate FAIL (1) at 0x004365B0 is the pre-existing CVectorMap::LowerBound split (R-WFM4-4; the row binds the landed self;
  T3 nf435 line 3236). Pick-any GetPRegionDef / GetSubDef<CCreatureDef> copies beside NoDuplicates owners 0x00419650 / 0x00485815 are
  pairs HEAD already carries (R-WFM2-DUP debt, F-WM4E-2).
- Verifier (adversarial, independent re-grade, definer scan, mutants): landable, may_land 0x0076CCE0 0x0076D810.
