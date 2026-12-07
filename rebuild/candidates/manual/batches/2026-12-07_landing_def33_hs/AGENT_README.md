# runs/hs (DEF33 scope 2): two CTCHeroExperience vftable slot owners ported onto engine/CTCHeroExperience.h (lands AFTER runs/he)

| row | old self (made-up) | new self (Ego_r.pdb + FableWin.pdb) | grade |
|---|---|---|---|
| 0x006D6330 (3 B, `ret 4`, slot 11) | ?DrawPreparePrimitivesForRendering@CTCHeroExperience@@QAEXH@Z (row-local class) | ?DrawPreparePrimitivesForRendering@CTCHeroExperience@@UAEXABVCEnginePrimitivePrepareInfo@@@Z | strict MATCH PASS |
| 0x006D8CA0 (82 B, slot 12) | ?Copy@CTCHeroExperience_Retail@@QAEXPBU1@@Z | ?Copy@CTCHeroExperience@@UAEXABVCTCBase@@@Z | strict RELOCATION_MATCH PASS |

- Header: HEADERS/engine/CTCHeroExperience.h is run he's file, unchanged (MEMBER_TYPES for Copy's members); no new opt-in. The retail branch
  already declares both overrides (public virtual, PDB signatures). Copy also uses fable_containers.h's existing FABLE_RETAIL_STLP_VECTOR_ASSIGN
  (vector<long>::operator= out of line, 0x00454886, STLport spelling bound by 0x00AFE660) and the header's UPGRADESTAT (private
  UpdateAbilitiesForStat / OnStatLevelChange, PDB spellings already bound by 0x006D8980).
- Gates (evidence/): HEAD strict HEADER_POLICY x2 (row-local models), new strict PASS x2, no warnings; relsym 0 problems; ppcheck same x2;
  pk_all 0 NEQ head and new x2; no ??_7 emitted (vtgate2 GATE2 OK). With run he landed, vtgate2 slots 11 / 12 of ??_7CTCHeroExperience
  are expected to become SELF (not measured: needs both runs applied; R32-3 then covers slot 6 only). Tests unchanged (self-contained; registered pass lines kept).
- TABLE_CHANGES: none (no line binds the old selves). EXPECTED_MOVES (alone v the worktree): 0x006D6330 agree_unverified -> agree_pdb,
  0x006D8CA0 standin -> agree_pdb. land_check pre PASS after the claim check.
