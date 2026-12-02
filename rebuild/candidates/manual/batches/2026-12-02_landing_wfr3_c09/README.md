# wfr3 landing (2026-12-02): closure pool C09, 8 binder rows, 13 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C09/` (28 units: 8 ported, 4 header_lane, 16 held; VERDICTS one reason each).

## Rows

- 0x00F33B90, 0x00F349F0, 0x00F351F0, 0x00F27EA0, 0x00F28610 (CPersistContext::TransferVectorOfSubComponents rows) now spell their calls through STLport `std::vector<...>::resize`.
- 0x00F27EA0 and 0x00F28610 also take the PDB wrapper vftables `??_7?$CPersistContext_TransferableVectorOfSubComponents@V...@@6B@` (Ego_d only, one PDB set).
- 0x00F25C60 and 0x00F25F60 (CArenaWaveDef copy ctor / operator=) now call the PDB `std::vector<CArenaCreatureDef>` copy ctor and operator=.
- 0x00A373B0 now calls the PDB `std::vector<CClassTypeInfo>::resize` (engine/CClassFactory.h).
- relabel: 0x00F27EA0 / 0x00F28610 catalog labels -> CPersistContext TransferVectorOfSubComponents.

## Moves

- 11 split_fixable -> agree_pdb.
- 0x012FB598 and 0x012FB5AC agree_std -> agree_pdb.
- agree_pdb is now 32,936.

## Coordinator hand fix (verifier C09 fix items)

- The verifier found that landed 0x00F25F50 and 0x00F25CA0 still emit `??0CArenaCreatureDefVector@@QAE@ABU0@@Z` and `??4CArenaCreatureDefVector@@QAEAAU0@ABU0@@Z`.
  - The references come from their own strong NoDuplicates copies of ??0 / ??4CArenaWaveDef, a pre-existing duplicate; HEAD has the same pair.
  - Under NF514 / R522-6 those two lines are kept and rewitnessed (HAND_TABLE_CHANGES: 2 rewitness + 1 add of the PDB ??4 pair) instead of deleted / replaced.
  - 0x00F25D20 and 0x00F25F90 stay split_fixable (13 moves, not 15).
  - T3 lines 923 and 924 are pulled and restored instead of closed.
- DEBT C09-D2 was rewritten to name the duplicates. Follow-up C09-F7 ports both objects.
- land_all's witness control printed NOT_REPRODUCED for exactly those two rewitnessed lines. witness501s reads leaf pairs only, and these references sit outside the leaves.
- `census_nm_rewitness.txt` (llvm-nm, `U` lines) proves both objects still reference the symbols. Judged in `witness_judged.log`; recorded in GOTCHAS.

## Debt

- C09-D1: the HEAD tests are standalone models (R-WFB1-TEST).
- C09-D3 / D4: ??_GCClassFactory and ??0CClassFactory are NEQ / strong in the owner 0x00A38080; HEAD has the same.

## Rulings

- C09-R2: answered by the hand fix above.
- C09-R1 (u23 0x006D50C0, held): a gained NEQ pick-any copy at a table address stays held under NF532-4 (RN559-1), as does C07-1; it is queued as a header item.

## Gates

- land_all: lander 8/8, hand lines 3/3, tracker exactly 13 moves.
- pk: 1 NEQ debt line, also NEQ in HEAD.
- witness: 10 rows with no missing pair; control 14 of 16, with the 2 judged above.
- purity: genuine.
- multi-target lines: 21 -> 21.
