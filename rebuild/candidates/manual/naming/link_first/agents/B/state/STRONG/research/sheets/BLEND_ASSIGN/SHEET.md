# BLEND_ASSIGN: vector<CCompositeBlendDesc>::operator= and its helpers

## Names
- 006cab60 ??$__copy_ptrs@PBVCCompositeBlendDesc@@PAV1@@std@@YIPAVCCompositeBlendDesc@@PBV1@0PAV1@ABU__false_type@0@@Z (right at HEAD). STLport header form; the only caller is 006cade0, vector<CCompositeBlendDesc>::operator= (Ego_r.pdb).

## Rows to edit (4; symbols and opt-ins: rows.tsv)
- 006cade0 (recipe: /opt/fable_lane/sr/SR13/recipes/006cade0.cpp): from the header; namespace FableAssign_006cade0 and its strong __copy / __uninitialized_copy go.
- 00728830 (draft, NOT compiled: /opt/fable_lane/sr/sheets/BLEND_ASSIGN/src/00728830.cpp): its copy of 006cade0 is 257 v 253 bytes (row-local std). Port to engine/CEngineTextureMorph.h; the blend operator= is declared only, by a new shared opt-in, because __copy_ptrs must stay expanded in this row and be a call in 006cade0.
- 00bef2b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/BLEND_ASSIGN/src/00bef2b0.cpp): its operator= (90 v 253) and copy constructor 005bb346 (87 v 55) are stand-in bodies. Explicit instantiation with the bodies of the two homes visible, as the landed shape note asks; form of landed 00bef350.
- 00beeda0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/BLEND_ASSIGN/src/00beeda0.cpp): its operator= copy has __copy_ptrs expanded, so it differs from the new 006cade0; its copy constructor is 92 v 55 bytes. Same four opt-ins; the row-local blend and decal classes give way to the headers.

## Settled: do not decide again
- Ruling: 006cade0 waits until 00728830 and 00bef2b0 are re-ported in the same kit and 00beeda0 is compared (BUILD_NOTES). This sheet is that kit.
- 006cb170 and 00bef350 have landed (B_STRONG_14).
- HDR_BLENDDESC (kit B_SH_HDR_UITREE) plans 00bef2b0 and 00beeda0 as "copy constructor declared only"; UNINIT_2 plans 00728830 as "__uninitialized_copy declared only". The drafts here contain what both want: build this with or after them and let the drafts replace their three lines.
- CTCHEROMORPH joins 00beeda0 with the SR7 recipe (its copy of 005ba48a): the draft here takes the same headers; use this one and compare 005ba48a too.

## Read or inferred
- SR13 compiled 006cade0: RELOCATION_MATCH; its landed text is unchanged. The three other drafts are only read, NOT compiled.
- 00bef2b0 and 00beeda0: landed notes say that both bodies must be visible, so declaration only (HDR_BLENDDESC) is the doubtful route, not this one. If VC7.1 expands the visible copy constructor, take FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY instead.
- 00bef2b0 now also emits __copy_backward: compare it with 00bee4e0 (DECAL_COPY should land first).

STATUS: READY TO TRY (three drafts must be compiled), in one kit with HDR_BLENDDESC or right after it; DECAL_COPY first. Claimed: 006cade0, 00bef2b0, 00beeda0; claim 00728830.
