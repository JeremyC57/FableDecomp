# B_STDHELP_2: three STLport helper stand-ins take their callers' spellings on the shared headers (CInputEvent / CLipSyncPhoneme uninitialized copies, CArray<long> copy_backward)

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_STDHELP_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 854ee944f2. Gated at 98e7f8020a: `KIT_B_STDHELP_2_GATES_PASS` (`logs/land_check.log`).
No header edit, no binder port, no new row-local model.

**Problem.** Each self was a row-local stand-in (or an off-spelling) while its caller binds the STLport 4.6 helper spelling and emits its own pick-any copy
(group 2 split_unknown). Each self is now that explicit instantiation on the shared headers, and its object's copy is comdat_cmp IDENTICAL to the caller's.

**Rows (3).**
- 0x009F64A0 `??$__uninitialized_copy@PAVCInputEvent@@PAV1@@std@@YIPAVCInputEvent@@PAV1@00ABU__false_type@0@@Z`: fable_containers.h + engine/CInputEvent.h with the
  sibling row 0x009F65B0's existing opt-ins (STLP_VECTOR_C, FABLE_STLP_OUTOFLINE_UNINIT_COPY, FABLE_RETAIL_CINPUTEVENT_COPY ...); caller
  vector<CInputEvent>::_M_insert_overflow 0x009F6AC0. Proof leafeq (the HEAD object was a size-only model).
- 0x00A48670 `??$__uninitialized_copy@PAVCLipSyncPhoneme@@PAV1@@std@@YIPAVCLipSyncPhoneme@@PAV1@00ABU__false_type@0@@Z`: fable_containers.h + fable_string.h +
  engine/CLipSyncPhoneme.h, `__fastcall` through FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26; caller vector<CLipSyncPhoneme>::_M_insert_overflow 0x00A4A710.
- 0x00AFE530 `??$__copy_backward@PAV?$CArray@J@@PAV1@H@std@@YIPAV?$CArray@J@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z`: fable_containers.h + engine/CArray.h
  (FABLE_RETAIL_STLP_VECTOR_ASSIGN, as the landed sibling 0x00AF72D0); caller vector<CArray<long> >::_M_fill_insert 0x00AFE7C0 (/Gr row). Its element assignment now
  relocates to the proven `std::vector<long>::operator=` 0x00454886 (`??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z`; HAND.tsv callee pair from the
  stand-in `??4CElement12_00454886@@QAEAAU0@ABU0@@Z`, whose only binder this was: TABLE_CHANGES deletes that line).

**Names.** No self spelling is in a PDB name set (grep -F of the full mangled name in egor / fablewin / egod_carved: 0 each). DESCRIPTIVE.tsv adds all three, basis
`one-source:caller-binding`. ORACLE_EDITS.tsv respells the two stand-in catalog names (0x009F64A0, 0x00AFE530).

**Not taken (found while building).** 0x00BCD850 / 0x00BCD950 (__copy_backward / __copy<CArray<C3DVector>*>, RELOCATION_MATCH, IDENTICAL to callers 0x00BCDCA0 /
0x00BCDB10): their objects emit `??4?$CArray@VC3DVector@@@@QAEAAV0@ABV0@@Z`, which the HEAD table binds at 0x0075B8D0 (vector<C3DVector>::operator=), and pk_all reads
that copy NEQ (HEAD debt: needs its own fix or a coordinator call).

**Link items cleared (group 2 wrong binding).** 0x009F64A0, 0x00A48670, 0x00AFE530.

**Home changes.** Each self becomes the pick-any home of its instance; the callers' copies stay (IDENTICAL). No copy retired.

**Rows touched that are in band, not on B_LIST / out of band.** None.

**Moves.** EXPECTED_MOVES.tsv: the three selves split_unknown -> agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: three STLport helper stand-ins (0x009F64A0, 0x00A48670, 0x00AFE530) take their callers' spellings on the shared headers, 3 rows, 3 tracker moves`
