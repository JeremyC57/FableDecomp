# BACKINS

## Names
- 009e9900 std::__copy<const unsigned char*, std::back_insert_iterator<CArray<unsigned char> >, int>: landed 009e9760 and 00a5b650 bind this spelling; CMemoryFile::DataBuffer is CArray<unsigned char> in Ego_r.
- 009e99c0 CMemoryFile copy constructor and 00415c10 CAFile::CAFile(): right at HEAD.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 009e9900 (recipe that graded: /opt/fable_lane/p9_b5/handoff_BACKINS/src/009e9900.cpp): use the recipe.
- 009e99c0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/BACKINS/src/009e99c0.cpp): use the draft: the recipe plus FABLE_RETAIL_CAFILE_DEFAULT_CTOR_FORCEINLINE (new).

## Headers
- engine/CAFile.h: new opt-in FABLE_RETAIL_CAFILE_DEFAULT_CTOR_FORCEINLINE (text in src/HEADER_CAFile.txt). Header kit first, or in this kit if the coordinator allows it.

## Settled: do not decide again
- Home 009e9900 becomes pick-any by explicit instantiation, so both landed copies must be equal in the same kit: the two drafts.
- ??0CAFile, route 1 (first choice): the base constructor is expanded at its only use, so a force-inlined body should leave no copy, and 00415c10 stays strong. CAFile() is user-declared in both PDBs, so the implicit form of today's header is not what the PDB says, and the owner's decisions on compiler-generated functions do not cover it.
- ??0CAFile, route 2: 00415c10 pick-any by rule 3 (header body), all 27 emitters compared. This would settle every kit that builds a CAFile subclass; worth its own kit if route 1 fails.

## Read or inferred
- Read: sources, headers, trial object of 009e99c0 (emits ??0CAFile, pick-any), type records.
- 009e99c0 graded RELOCATION_MATCH without the new opt-in. 009e9900 graded RELOCATION_MATCH (SR4/RECHECK.tsv, same code). The header's implicit ??0CAFile is byte-equal to retail 00415c10 in the objects of 009e99c0 and landed 004fe2a0 (18 bytes), so route 2 looks sound too. Not compiled: the three drafts, the header text.

STATUS: READY TO TRY (header opt-in; compile 009e99c0 009e9760 00a5b650 from src/)
