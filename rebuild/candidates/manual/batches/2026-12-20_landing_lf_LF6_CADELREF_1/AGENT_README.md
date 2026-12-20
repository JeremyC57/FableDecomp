# LF6_CADELREF_1: CAIStateGroupBase::AIAction_PerformActionTargetFace stores the CCreatureActionBase deleter under its PDB spelling

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_CADELREF_1.tsv`, `logs/edits.patch`). Built at b80d3a33b8. Gated at b80d3a33b8: `KIT_LF6_CADELREF_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00668610 `?DeleteData@?$CCountedPointer@VCCreatureActionBase@@@@SIXPAX@Z` (was `?`).

**Headers.** None changed. The row defines the existing opt-in FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY before engine/CCountedPointer.h (DeleteData declared only) and names CCountedPointer<CCreatureActionBase>::DeleteData in its local count block.

**Binding.** 0x00668610's one other spelling was 0x0097DF60's made-up free ?CountedDestroy@@YIXPAX@Z, which the local count block stored and no landed object defines.
**Edit.** The made-up declaration goes; the block's constructor stores CCountedPointer<CCreatureActionBase>::DeleteData, declared by the shared header. OBJEQ_RENAME PASS (1 map line, 23 sections, 34 symbols): the object is unchanged except for that relocation name. The row stays RELOCATION_MATCH.
**Kept HEAD debt.** The row's local view `struct CCountedPointer_CCreatureActionBase` (operator=(T*), the inline release and destructor) is a HEAD-local model of CCountedPointer<CCreatureActionBase>. It stays: engine/CCountedPointer.h has no operator=(T*), so the view cannot move onto the header in a binder respell. This kit neither adds nor changes it. It is on the coordinator's local-model follow-up list.
**Tests.** The row keeps its HEAD test.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 6, NOADDR 14); step 6b 1 row objects, 0 clashes, 2 HEAD debt, 0 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Link items cleared (1).** group 3: the made-up, unresolved ?CountedDestroy@@YIXPAX@Z leaves; 0x0097DF60 now binds the PDB spelling that the row 0x00668610 defines.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00668610 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CAIStateGroupBase::AIAction_PerformActionTargetFace stores the CCreatureActionBase deleter under its PDB spelling, 1 rows, 1 tracker moves (LF6 kit LF6_CADELREF_1)`
- Body: `Link-first: AIAction_PerformActionTargetFace 0x0097DF60 stored the CCreatureActionBase deleter 0x00668610 under a made-up, unresolved spelling. It now names the shared header's declaration; the object differs only in that relocation name. Built at b80d3a33b8: 1 moves expected (split_fixable -> agree_pdb).`
