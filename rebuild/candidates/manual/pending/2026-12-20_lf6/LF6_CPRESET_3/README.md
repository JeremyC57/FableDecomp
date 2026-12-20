# LF6_CPRESET_3: two CCountedPointer<T>::Reset and two DeleteData instances become explicit instantiations of the shared header under their PDB spellings

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_CPRESET_3.tsv`, `logs/edits.patch`). Built at 1621355589. Gated at 1621355589: `KIT_LF6_CPRESET_3_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00A9A420 `?Reset@?$CCountedPointer@VC3DAnimFileRootChunk@@@@QAEXPAVC3DAnimFileRootChunk@@@Z` (was `?Reset@CCountedPointer_00a99fe0@@QAEXPAX@Z`), 0x00A9CED0 `?Reset@?$CCountedPointer@VC3DMeshFileRootChunk@@@@QAEXPAVC3DMeshFileRootChunk@@@Z` (was `?Reset@CCountedPointer_00a9cb20@@QAEXPAX@Z`), 0x00A7C0A0 `?DeleteData@?$CCountedPointer@VCNavRegionConnection@@@@SIXPAX@Z` (was `?OperatorDelete_thunk_00a7c0a0@@YIXPAX@Z`), 0x00A8CB70 `?DeleteData@?$CCountedPointer@VC3DBone2@@@@SIXPAX@Z` (was `?FreeSelf_00a8cb70@CClass_00a8cb70@@QAEXXZ`).

**Headers.** None changed. Each row explicitly instantiates engine/CCountedPointer.h: Reset with FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (T only declared), DeleteData with T from its shared header (engine/CNavRegionConnection.h, engine/C3DBone2.h; neither declares a destructor).

**Route A** (coordinator ruling 2026-12-19: an explicit instantiation of a body already in the shared header is not a home change; not rule 3). Each probe grades RELOCATION_MATCH (0 differing instructions).
**Deleters.** The two Resets store DeleteData 0x00A99FE0 / 0x00A9CB20, rows that already define their PDB spellings (agree_pdb), declared only here.
**Defined externals.** The Reset objects also emit the inline ReleaseData<T> and CCPPointerInfo constructor COMDATs (pick-any, unreferenced, as every Reset instance does); the DeleteData objects define DeleteData<T> only.
**Tests.** The rows keep their HEAD tests.
**Alignment debt (coordinator ruling A).** 0x00A7C0A0 keeps its HEAD `#pragma optimize("s",on)` (1-byte .text alignment): retail places the home 16-aligned with int3 padding, but gate R1c cannot prove 1 -> 16; to redo after the R1c extension lands.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 4); step 6b 4 row objects, 0 clashes, 0 HEAD debt, 4 new selves, 4 objects outside the kit define them, 4 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7d LEAFEQ PASS on 0x00A9A420, 0x00A9CED0; step 7b owner link 0 LNK2005 gained; step 8 moves 4 expected 4.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00A8CB70 (`_unattributed::FreeSelf_00a8cb70` -> `CCountedPointer<C3DBone2>::DeleteData`).

**Link items cleared (4).** the four rows now define the spellings their callers bind (group 2 wrong bindings W_nonrow_copy_pickany): 0x00A9A420, 0x00A9CED0 (copies in 0x00A999B0 / 0x00A9BBE0), 0x00A7C0A0 (0x00A786C0), 0x00A8CB70 (0x00A8B990).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 00a7c0a0 split_fixable -> agree_pdb; 00a8cb70 split_fixable -> agree_pdb; 00a9a420 split_fixable -> agree_pdb; 00a9ced0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: two CCountedPointer<T>::Reset and two DeleteData instances become explicit instantiations of the shared header under their PDB spellings, 4 rows, 4 tracker moves (LF6 kit LF6_CPRESET_3)`
- Body: `Link-first group 2: two CCountedPointer<T>::Reset rows (0x00A9A420, 0x00A9CED0) defined local count-block stand-ins and two DeleteData rows (0x00A7C0A0, 0x00A8CB70) free operator-delete stand-ins, so their callers bound pick-any copies elsewhere. Each is now an explicit instantiation of the shared header under its FableWin spelling. Built at 1621355589: 4 moves expected (split_fixable -> agree_pdb).`
