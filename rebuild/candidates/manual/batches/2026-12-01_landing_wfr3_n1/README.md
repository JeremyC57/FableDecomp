# wfr3 landing (2026-12-01): batch N1, 8 rows (wfn4 pool 1)

- 0x0042DA10 / 0x0042DA50 / 0x0042DA60 / 0x0042DA70 / 0x0042DAA0: the CDefClassBase slot methods (GetInstantiationName, both
  GetPSubDefInfo, IsParentDef, GetPSubDefInfoMap) on `engine/CDefClassBase.h`; 0x00454993 `CHitLocationsDef::Copy` on its header with the
  PDB parameter. All six rtti_identified -> agree_pdb. Their six `??_7CHitLocationsDef@@6B@` slot pairs are tabled (HAND, witness
  0x0045264E; R527-1 / RN-WN3A-4).
- 0x004EABC2 / 0x004EAF10: STLport `vector<T>::_M_clear` for CPrizeScoreDef / CShoveHaPennyRegionDef (std-scoped selves); their two
  `?AutoTinyFinishRead_` table lines are deleted after a full census.
- Gates: land_all pre / land / hand / relabel / tracker (exactly the 6 expected moves; agree_pdb 32,831 -> 32,837) / pk / witness OK.
  Verifier: 0 blocks. Purity genuine on all 8.
- Debt: the HEAD tests of 0x00454993, 0x004EABC2, 0x004EAF10 do not link the row (R-WFB1-TEST). Follow-ups: F-WN4A-1 (header lane,
  0x004EDAB7 / 0x004EAAD0 / 0x004EAE1E), F-WN4A-2; the four F-WH4B-AF-2 destructors are held (RN-WN4A-1).
- Hand-back: `pending/2026-12-01_wfr3_handback/N1/`; T3 closes in `naming/T3_CLOSED_WFR3.tsv`.
