# THINGSEARCH_00617780

## Names
- 00617780 CThingSearchTools::GetAllLeafThings<CThingMarker, list<const CThingMarker*>, CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap> >: right at HEAD, no edit.
- 005fd1d0 CTCInventoryMap::FindTeleportsForActiveRegion (AAE): right at HEAD; only its callee's name changes.
- 006a80a0 CThingFilter_HasTC::operator()(const CThing&) const: right at HEAD (Ego_r), strong; stays as it is.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 005fd1d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THINGSEARCH_00617780/src/005fd1d0.cpp): use the draft in src/. It is the graded recipe without the 4-line inline definition of CThingFilter_HasTC::operator() at the end of the file. FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE is on, so the operator stays declared, the row emits no copy of it, and home 006a80a0 can stay strong. This replaces the hand-off's "turn 006a80a0 pick-any first".

## Headers
- No header edit.

## Settled: do not decide again
- Route 1 (first choice): the draft. The caller's own code should not change: retail calls 006a80a0 from the search function only, never from the row's function.
- Route 2, only if route 1 does not match: 006a80a0 becomes pick-any by rule 3 with the header body and an address-of helper. All nine landed emitters (compare.tsv) must then be IDENTICAL in the same kit; 00783850 has a row-local class, 00617780 and 005fc620 define the operator themselves with the header's words.
- 005fd1d0's own copy of 00617780 is pick-any and equal (0 differing copies in the trial); the home is an explicit instantiation.

## Read or inferred
- Read: sources, recipe, both headers, trial object, indexes.
- The recipe with the definition graded RELOCATION_MATCH, 0 differing copies (2 at HEAD). Inferred: that it still does without it (a declared operator may let the filter escape, as engine/CThingFilter_HasTC.h describes for 00501450).

STATUS: READY TO TRY (compile 005fd1d0 from src/)
