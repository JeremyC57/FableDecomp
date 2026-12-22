# FINDSTRING: std::__find<CCharString*> and vector<CCharString>::erase

## Names
- 004b8e40 ??$__find@PAVCCharString@@V1@@std@@YIPAVCCharString@@PAV1@0ABV1@ABUrandom_access_iterator_tag@0@@Z (right at HEAD). STLport header form; landed binders 004b2890 004b3a20 004b9e20 0076eb00 007fe990.
- 004b8770 ?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@@Z. STLport header form (allocator argument); landed binders 004b3810 004b3a20 00e245e0.

## Rows to edit (6; symbols and opt-ins: rows.tsv)
- 004b2fe0 (recipe: /opt/fable_lane/sr/SR13/recipes/004b2fe0.cpp): strong FindString -> std::find over engine/CQuestManager.h.
- 004b3810 (recipe: /opt/fable_lane/sr/SR13/recipes/004b3810.cpp): strong three stand-in bodies (FindString_004b8e40, push_back, erase) -> the headers.
- 004b0160 (recipe: /opt/fable_lane/sr/SR13/recipes/004b0160.cpp): FindString_004b8e40 and CCharStringVector::erase -> the headers.
- 00aebaf0 (recipe: /opt/fable_lane/sr/SR13/recipes/00aebaf0.cpp): strong FindString_004b8e40 and the row-local std vector -> the headers and engine/CArray.h; its two _M_insert_overflow bodies become the header ones.
- 00aebc90 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FINDSTRING/src/00aebc90.cpp): the copy that the link takes (??$FindString@..): port in the form of 00aebaf0, and give the self its PDB name. Retail calls names.push_back 0044bff0 but expands counts.push_back; if the header text expands both, put `#pragma inline_depth(0)` before and `#pragma inline_depth()` after the names.push_back statement (landed form: 007a0d90, 007a7d20, 007aa840). Not _PUSHBACK_NOINLINE: it would also take the long one out.
- 004b8770 (draft, NOT compiled: /opt/fable_lane/sr/sheets/FINDSTRING/src/004b8770.cpp): explicit instantiation from the header; the self gains the allocator argument.

## Settled: do not decide again
- No header edit.
- 004b8e40 itself is not edited: name, body and pick-any form are right.
- UNIT_00aeb060 and SET_CCHARSTRING_FIND share no row with this sheet.

## Read or inferred
- SR13 compiled 004b2fe0 and 004b3810, SR5 compiled 004b0160 and 00aebaf0: RELOCATION_MATCH. The rows have not changed since.
- 00aebc90 and 004b8770: drafts only read, NOT compiled.
- 00aebaf0 and 00aebc90 emit header copies of vector<long>::_M_insert_overflow 00440990 and vector<CCharString>::_M_insert_overflow 00433530 (at HEAD: own strong-shaped bodies under the same names): compare both, they are better than HEAD if IDENTICAL.
- Not compared: the copies of 004b8e40 in 004b1960, 004b2890, 007fe990 (not edited).

STATUS: READY TO TRY (00aebc90 and 004b8770 must be compiled). Claimed: 004b2fe0, 004b0160, 00aebc90; claim 004b3810, 00aebaf0, 004b8770. The six rows may be split: 00aebc90 alone can wait if its push_back shape does not come.
