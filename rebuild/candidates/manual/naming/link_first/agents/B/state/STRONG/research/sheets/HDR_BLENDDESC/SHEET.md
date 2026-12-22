# HDR_BLENDDESC
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 005bb346 (size, 55 bytes): `public: __thiscall std::vector<CCompositeBlendDesc, std::allocator<CCompositeBlendDesc>>::vector<CCompositeBlendDesc, std::allocator<CCompositeBlendDesc>>(std::vector<CCompositeBlendDesc, std::allocator<CCompositeBlendDesc>> co...`. Sources: Ego_r/FableWin; 13 landed binders. Self right. 
- 00bee420 (speed, 179 bytes): `void __fastcall std::__push_heap<std::pair<std::pair<long, long>, CEngineTextureDecal> *, int, std::pair<std::pair<long, long>, CEngineTextureDecal>, CKeyPairCompareLess<std::pair<long, long>, CEngineTextureDecal>>(std::pair<st...`. Sources: STLport form, callers only (no PDB); 1 landed binders. std::__push_heap over pair<pair<long,long>, CEngineTextureDecal>; claimed, holds a clash; the declaration-only form is at fable_containers.h 3238 under FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
## Order
- 00beea00 settles two names (005bb346 and 00bee420). Eight binders are speed rows, the home is a 55-byte size body: declaration only is the fix, no compare needed.
- 00beeda0 and 00bef2b0 went to sheet BLEND_ASSIGN (coordinator, 2026-12-22): its drafts replace the two declaration-only edits that stood here. They still change copies of 005bb346: land the two sheets together, or BLEND_ASSIGN after this one. 00bee420 stays here; respell its call of 006cade0 too: `std::vector<CCompositeBlendDesc>::operator=`.
## Rows: 14 at most to edit (13 certain, 0 only if the compare differs, 1 mode mismatch)
- certain: 006ca8c0 006cb390 006cb470 0070a570 0070b240 00b2ef70 00b2f5e0 00bee280 00bee420 00beea00 00bef830 00bef9c0 00befbc0
- mode mismatch, edit: 0070aea0
- measured equal, NO edit: 00becde0
- switches used: FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY (stlport/fable_containers.h). Define before the first include of that header.
- have a claim line, ask first: 0070a570 00bee420
- also named in a kit or older sheet: 006ca8c0 (CTCHEROMORPH), 006cb390 (CTCHEROMORPH), 006cb470 (CTCHEROMORPH), 0070a570 (TEXTUREDECAL), 0070aea0 (CTCHEROMORPH), 0070b240 (TEXTUREDECAL), 00beea00 (CTCHEROMORPH), 00bef830 (CTCHEROMORPH)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
- 9 further definers are measured DIFFERENT and are not in this sheet (compare.tsv): 005bb346>006cb0d0 005bb346>0070aa50 005bb346>0077b700 005bb346>00bee660 005bb346>00bee840 005bb346>00beee40 005bb346>00bef640 005bb346>00bef700 ...
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 1 homes and the edited binders)
