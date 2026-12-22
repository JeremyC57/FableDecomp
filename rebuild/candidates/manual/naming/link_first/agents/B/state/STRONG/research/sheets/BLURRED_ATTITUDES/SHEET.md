# BLURRED_ATTITUDES: vector<CBlurredAttitudesDef> unit

## Names
- 0067c720 ??$fill@PAVCBlurredAttitudesDef@@V1@@std@@YIXPAVCBlurredAttitudesDef@@0ABV1@@Z (right at HEAD). STLport header form (landed 0067c7e0, 0067c720 bind the same family); element proven by vtable 0125b8ac (RTTI) and Ego_r.pdb vector<CBlurredAttitudesDef>::resize.
- 0067c8b0 ??$__copy_backward@PAVCBlurredAttitudesDef@@PAV1@H@std@@YIPAVCBlurredAttitudesDef@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z (right at HEAD). STLport header form (landed 0067c7e0, 0067c720 bind the same family); element proven by vtable 0125b8ac (RTTI) and Ego_r.pdb vector<CBlurredAttitudesDef>::resize.
- 0067c9f0 ??$__uninitialized_copy@PAVCBlurredAttitudesDef@@PAV1@@std@@YIPAVCBlurredAttitudesDef@@PAV1@00ABU__false_type@0@@Z. STLport header form (landed 0067c7e0, 0067c720 bind the same family); element proven by vtable 0125b8ac (RTTI) and Ego_r.pdb vector<CBlurredAttitudesDef>::resize.
- 0067ca70 ??$__uninitialized_fill_n@PAVCBlurredAttitudesDef@@IV1@@std@@YIPAVCBlurredAttitudesDef@@PAV1@IABV1@ABU__false_type@0@@Z. STLport header form (landed 0067c7e0, 0067c720 bind the same family); element proven by vtable 0125b8ac (RTTI) and Ego_r.pdb vector<CBlurredAttitudesDef>::resize.

## Rows to edit (10; symbols and opt-ins: rows.tsv)
- 0067cb20 (recipe: /opt/fable_lane/sr/SR13/recipes/0067cb20.cpp): port to stlport/fable_containers.h + engine/CBlurredAttitudesDef.h; the row-local element, vector and two helper stand-ins go. Suggested owner of the unit.
- 0067cc50 (recipe: /opt/fable_lane/sr/SR13/recipes/0067cc50.cpp): same text; own struct model (PAU) and four stand-in helpers go.
- 0067c9f0 (recipe: /opt/fable_lane/sr/SR13/recipes/0067c9f0.cpp): same text; self gets the std template form.
- 0067ca70 (recipe: /opt/fable_lane/sr/SR13/recipes/0067ca70.cpp): same text; self gets the std template form.
- 0067c720 (recipe: /opt/fable_lane/sr/SR13/recipes/0067c720.cpp): same text; self stays.
- 0067c8b0 (recipe: /opt/fable_lane/sr/SR13/recipes/0067c8b0.cpp): same text; self stays.
- 0067c7e0 (recipe: /opt/fable_lane/sr/SR13/recipes/0067c7e0.cpp): same text; self stays.
- 0067c6d0 (recipe: /opt/fable_lane/sr/SR13/recipes/0067c6d0.cpp): same text; self stays, strong becomes pick-any (implicit copy constructor, ruled).
- 0046ee98 (recipe: /opt/fable_lane/sr/SR13/recipes/0046ee98.cpp): shared header body (FABLE_RETAIL_PARENTDEF_ORIGINAL_COPY_BODY_PASS33); strong becomes pick-any (ruled). The recipe keeps the row's `optimize("s", on)` in the place landed 0045896b has it (below the includes, above the harness).
- 006250b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/BLURRED_ATTITUDES/src/006250b0.cpp): local def-class model -> engine/NUISystem_CUIStateDef.h, so that its copy of 0046ee98 is the header body and its self is the name seven landed binders already use.

## Settled: do not decide again
- 0067c6d0 and 0046ee98 become pick-any as implicit copy constructors (BUILD_NOTES).
- The ??4CDefClassBase copy (102 bytes, equal to landed 0067c520) may stay; say so in the README.
- 006250b0 is in the same kit; if its draft does not match, 0046ee98 stays strong and the whole unit waits (BUILD_NOTES).
- Eight recipes are one text with a different Leaf line: owner 0067cb20, the other seven may be thin rows.

## Read or inferred
- SR13 compiled the nine recipes: RELOCATION_MATCH at every address, copies IDENTICAL to the homes. The rows have not changed since.
- 006250b0: draft only read, NOT compiled. Member order and initialisers are the landed ones.
- Binders 0067cdd0 (0067cc50), 0067d450 and 0067d5c0 (0067c6d0), 0067cad0 (0067c7e0) already use the new names.
- Not compared: 0067d6b0 (instantiates resize with the same opt-in set as 0067c520).

STATUS: READY TO TRY (006250b0 must be compiled; copy of 0046ee98 in it must be IDENTICAL). Claim all ten rows.
