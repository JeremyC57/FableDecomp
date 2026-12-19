# LF4_CPRESET_1: two CCountedPointer<T>::Reset instances become explicit instantiations of the shared header under their PDB spellings

LF4 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF4_CPRESET_1.tsv`, `logs/edits.patch`). Built at 0c86322494. Gated at 0c86322494: `KIT_LF4_CPRESET_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00695A00 `?Reset@?$CCountedPointer@VCActionEventBase@NCreatureAction@@@@QAEXPAVCActionEventBase@NCreatureAction@@@Z` (was `?Reset@CCountedPointer_00694ef0@@QAEXPAX@Z`), 0x006D6260 `?Reset@?$CCountedPointer@VCBrainOutput@@@@QAEXPAVCBrainOutput@@@Z` (was `?Reset@CCountedPointer_006d6210@@QAEXPAX@Z`).

**Headers.** None changed. Each row explicitly instantiates engine/CCountedPointer.h's default Reset (FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY; T only declared).

**Route (coordinator ruling 2026-12-19, option A).** A template instance is pick-any in retail. The target row is an explicit instantiation of the body the shared header already has, so this is not a rule 3 home change.
**Copies (comdat_cmp on the kit objects against the link-probe objects; all IDENTICAL: selection 2, 103 bytes, relocations ??3 / ??2 / DeleteData<T>).** Reset<CActionEventBase>: 0x006946C0. Reset<CBrainOutput>: 0x006D5D30. They are the only other definers in the link probe.
**Deleter.** Each row still stores the same ?DeleteData@?$CCountedPointer@...@@SIXPAX@Z its HEAD row stored (declared only), so no relocation target changes.
**Left out.** 0x008AB230 Reset<CScriptGameResourceObjectScriptedThingBase> (dropped at build, respell_batch LEFT): the instantiation also emits the inline ReleaseData<T> as a pick-any copy, and the retail ReleaseData of that family at 0x007E70E0 is still bound under another spelling, so pk_all counts the copy as new NEQ; it waits for 0x007E70E0's own fix. 0x00863090 Reset<NAnimationEntryBodge::CAnimEntryLite>: its deleter 0x0073CC90 does not yet define the DeleteData spelling, so the instantiation would gain an unbound reference. 0x00403E40 Reset<NGameText::CDataBank>: two of its three copies are 62-byte bodies (DIFFERENT), so it needs option B.
**Oracle name.** 0x006D6260's auto-re-candidates name moves to `CCountedPointer<CBrainOutput>::Reset` (ORACLE_EDITS.tsv), so the tracker reads agree_pdb rather than catalog_standin (the first gate stopped at step 8 on that).
**Tests.** Both rows keep their HEAD host-model tests.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x006D6260 (`CCountedPointer_006d6210::Reset` -> `CCountedPointer<CBrainOutput>::Reset`).

**Link items cleared (2).** the two rows now define the Reset<T> spellings their callers bind (group 2 wrong bindings W_nonrow_copy_pickany): 0x00695A00, 0x006D6260.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00695a00 split_fixable -> agree_pdb; 006d6260 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: two CCountedPointer<T>::Reset instances become explicit instantiations of the shared header under their PDB spellings, 2 rows, 2 tracker moves (LF4 kit LF4_CPRESET_1)`
- Body: `Link-first group 2: two CCountedPointer<T>::Reset rows defined local stand-ins, so their callers bound pick-any copies elsewhere. Each now explicitly instantiates the shared header's Reset under its PDB spelling; every caller copy is comdat_cmp IDENTICAL. Built at 0c86322494: 2 moves expected (split_fixable -> agree_pdb).`
