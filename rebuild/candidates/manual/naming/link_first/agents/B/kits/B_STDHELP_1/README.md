# B_STDHELP_1: two const counted-pointer __copy helpers and a pointer __find move onto the shared STLport headers with their callers' spellings

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_STDHELP_1.tsv`, `logs/edits.patch`). Built at 4294e9d769. Gated at 4294e9d769: `KIT_B_STDHELP_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Each row was a row-local stand-in (`Move_CountedPointer_<addr>` over a local CCountedPointer / tag model; `Find_00a14ac0` over
long*), so it defined a stand-in spelling while its caller spells the STLport instance (vector<CCountedPointer<T> >::operator= the
const-source `std::__copy<const CCountedPointer<T>*, CCountedPointer<T>*, int>`; 0x00A14930 `std::__find<CAsyncLoadingProcessCallback**, ...>`)
and emits it as a pick-any COMDAT of its own: the caller resolved to
its own copy (group 2 split_unknown, W_nonrow_copy_pickany) and the row was dead.

**Rows (3).** Self respells onto the shared headers, one explicit instantiation each (pick-any). The two __copy rows: engine/CCountedPointer.h
(FABLE_RETAIL_CCOUNTEDPOINTER, as the callers' TUs) + stlport/fable_containers.h. No row-local class model left; no helper, no header edit, no flag.
- 0x00AA8FC0 `??$__copy@PBV?$CCountedPointer@VCChunkedFileChunk@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCChunkedFileChunk@@@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z`:
  RELOCATION_MATCH; 4 / 4 shared COMDATs IDENTICAL to caller 0x00AA9330.
- 0x00AB2A80 `??$__copy@PBV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z`:
  RELOCATION_MATCH; 4 / 4 shared COMDATs IDENTICAL to caller 0x00AB30A0 and to 0x00AB2160 (/Gr).
- 0x00A14AC0 `??$__find@PAPAVCAsyncLoadingProcessCallback@@PAV1@@std@@YIPAPAVCAsyncLoadingProcessCallback@@PAPAV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z`:
  stlport/fable_containers.h + fable_algorithm.h with FABLE_RETAIL_STLP_FIND_NOINLINE_BODY / _FIND_RANDOM_DISPATCH (precedent B_STDFIND_1).
  MATCH; 1 / 1 shared COMDAT IDENTICAL to caller 0x00A14930.
- Not taken: 0x00A95D90 (the C3DGroup2 twin): its two callers emit different ?ReleaseData COMDATs (0x00A90D60 with
  FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, 0x00A97690 without), so either self form would differ from one caller's copy.

**Names.** No self spelling is in a PDB name set (grep -F on the full mangled name: 0 each). DESCRIPTIVE.tsv adds all three with basis
`one-source:caller-binding` (STLport 4.6 _algobase.h / _algo.c; caller named). ORACLE_EDITS.tsv respells the stand-in catalog names
`_global::Move_CountedPointer_<addr>` -> `std::__copy` (precedent B_STDAUX_1 0x00A95C00) and `_global::Find_00a14ac0` -> `std::__find` (precedent B_STDFIND_1). Old self spellings: no binder, no other definer.

**Headers.** None changed.

**Link items cleared (group 2 wrong binding).** 0x00AA8FC0, 0x00AB2A80, 0x00A14AC0.

**Home changes.** Each row becomes the pick-any home of its instance; the callers' copies stay (IDENTICAL). No copy retired.

**Rows touched that are in band, not on B_LIST / out of band.** None.

**Moves.** EXPECTED_MOVES.tsv: all three rows split_unknown -> agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: two const counted-pointer __copy helpers (0x00AA8FC0, 0x00AB2A80) and the CAsyncLoadingProcessCallback* __find 0x00A14AC0 move onto the shared STLport headers with their callers' spellings as pick-any homes, 3 rows, 3 tracker moves`
- Body: `Link-first group 2 (account B, B2): each row was a stand-in (Move_CountedPointer / Find) while its caller spelt the STLport __copy / __find instance and resolved to its own pick-any copy. Each row now explicitly instantiates the shared header template (RELOCATION_MATCH, leafeq), comdat_cmp IDENTICAL to the callers' copies; no header, no flag; descriptive one-source:caller-binding names, three catalog stand-in names respelt. Built at 4294e9d769.`
