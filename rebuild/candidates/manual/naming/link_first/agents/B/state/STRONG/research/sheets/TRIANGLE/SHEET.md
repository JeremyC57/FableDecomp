# TRIANGLE

## Names
- 00764bc0 std::__copy<CCountedPointer<NShape::CSubdivisionTriangle>*, CCountedPointer<NShape::CSubdivisionTriangle>*, int>: landed 007634e0 binds this spelling (UpdateSubdivisions erases from Subdivisions).
- 00764ee0 std::__destroy_aux<CCountedPointer<NShape::CSubdivisionTriangle>*>: right at HEAD.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00764bc0 (recipe that graded: /opt/fable_lane/p9_b5/handoff_TRIANGLE/src/00764bc0.cpp): use the recipe.
- 007634e0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/TRIANGLE/src/007634e0.cpp): use the draft: HEAD plus FABLE_RETAIL_NSHAPE_COPY_PICKANY (new).

## Headers
- engine/NShape_STLHelpers.h: new opt-in FABLE_RETAIL_NSHAPE_COPY_PICKANY, `inline` on the __copy specialisation (text in src/HEADER_NShape_STLHelpers.txt). Only 007634e0 and 00763060 include this header.

## Settled: do not decide again
- The rule "no `inline` on a copy whose home is strong" is kept: the home turns pick-any in the same kit, and both landed copies have its bytes.
- The strong copies of today are LNK2005 pairs once 00764bc0 takes its real name, so the header edit must be in this kit, not later.

## Read or inferred
- Read: sources, header, indexes. 00764bc0 graded RELOCATION_MATCH (SR4/RECHECK.tsv, same code). Not compiled: the header opt-in and the two drafts; that `inline` changes only the selection, not the code, is inferred from the __destroy_aux opt-in beside it.

STATUS: READY TO TRY (header opt-in; compile 007634e0 and 00763060 from src/)
