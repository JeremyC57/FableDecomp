# SEARCH_PERCEIVETC: 0084BA50 GetAllTCsInRoughArea<CTCPerceiveThing, ..>: caller AlertAllNearby 0084A720
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0084ba50 ??$GetAllTCsInRoughArea@VCTCPerceiveThing@@V?$CFilter_Bind2@VCThingFilter_IsPerceivingThing@@VCThingFilter_IsNot@@@@V?$vector@PAVCTCPerceiveThing@@V?$allocator@PAVCTCPerceiveThing@@@std@@@std@@@CThing. Self right (both PDBs) and an instantiation of the shared header.
## Rows to edit (1; symbols, drafts and opt-ins: rows.tsv)
- 0084a720: drop the stand-in vector, filters and search tool with its stand-in body; the define set of the home, std::vector and std::mem_fun (draft in src/)
## Header edits
- none
## Settled, do not decide again
- mem_fun_t is a class: 0084AD60 gets its landed name by the same edit.
## Read or inferred, other groups
- The visible header body makes the row emit a copy of 0084BA50 (and of _M_insert_overflow 0084B6E0 if visible): compare both. Declaration only (leave out ..._TCSINROUGHAREA_EGOD) is the second try.
- The landed row builds the box by corner arithmetic; the draft uses C2DBoxI(point, radius). If the order of the stores differs, use the landed arithmetic with the four-coordinate constructor.

STATUS: READY TO TRY (compile 1 row)
