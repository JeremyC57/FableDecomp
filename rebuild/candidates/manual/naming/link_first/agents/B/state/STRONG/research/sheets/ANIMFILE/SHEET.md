# ANIMFILE

## Names
- 00aafe50 std::vector<CMatrix3x4>::_M_insert_overflow(..., const __false_type&, ...): right at HEAD, no edit.
- 00aafd90 vector<CMatrix3x4>::reserve and 00aafca0 vector<CMatrix3x4>::_M_allocate_and_copy<const CMatrix3x4*> (IAE): right at HEAD, no edit. This corrects the hand-off note, which wanted both respelt.
- 00aaf800 C3DAnimFileSequenceChunk::AddMatrix(const CMatrix3x4&). Sources: Ego_r 0x00C43DB0; landed caller 00a4fd70 already binds this spelling.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00aaf850 (draft, NOT compiled: /opt/fable_lane/sr/sheets/ANIMFILE/src/00aaf850.cpp): use the draft in src/: the graded recipe plus one opt-in, FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22. Without it the shared vector declares _M_allocate_and_copy public (QAE), so the row's copy of reserve names a symbol that differs from home 00aafca0 (IAE) in that one letter.
- 00aaf800 (draft, NOT compiled: /opt/fable_lane/sr/sheets/ANIMFILE/src/00aaf800.cpp): use the draft in src/: SR6's graded recipe plus the same opt-in. Replaces the made-up CRecordOwner_00aaf800 / CRetailVector_00aaf800. [no claim line yet: claim it]

## Settled: do not decide again
- Do not respell 00aafd90 or 00aafca0 to the CMatrix3x4* or the QAE form. STLport 4.6.2 _vector.h has the member protected, and the homes already say so.
- The const source range is kept (FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33 in both recipes).

## Read or inferred
- Read: the trial object of 00aaf850 (names and relocations), fable_containers.h lines 1117-1126 and 1516-1523, sources of the three homes.
- Recipes 00aaf850 and 00aaf800 graded RELOCATION_MATCH without the extra opt-in. Inferred: that they still do with it (same body, only its place in the class changes).

STATUS: READY TO TRY (compile 00aaf850 and 00aaf800 from src/, then compare the three homes)
