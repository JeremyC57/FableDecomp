# K6_DECAL HEAP PUSH OF THE TEXTURE DECALS (00bee420 00bee4e0 00beea00): READY, 3 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD after K1_15 (SR29), which makes 006cade0 a pick-any std name. 00bee420 is `std::__push_heap` and 00bee4e0 is `std::__copy_backward` of pair<pair<long, long>, CEngineTextureDecal>, the names that the landed callers 00beea00 and 00bef2b0 bind. Both rows are explicit instantiations of the shared templates now. 00beea00 (`std::__adjust_heap`, right name, text else unchanged) is in the kit because its object holds a used copy of __push_heap with 185 bytes; with the same four switches the copy is byte for byte the home's 179 bytes. 00bee420 closes. 006cade0 closes when K1_15, this kit and K3_10 (SR30, 00bee7b0) are all in.

What was missing for 00bee420: the body of vector::operator= has to be in view. With the declaration only, VC7.1 must assume that the call keeps the address of the by-value element and reloads key.first (185 bytes); with the body in view it holds it in ebp over the loop as retail does (179 bytes). The switch FABLE_RETAIL_STLP_VECTOR_C is the one of the home row 006cade0. The rewritten form of the landed text (_Key0, the comparator with three arguments, _Dst) goes.

Closes by OPEN.tsv: 00bee420 (1).

## Rows (3)

- 00bee420 `<plans>/src_K6_DECAL/00bee420.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self becomes `??$__push_heap@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@HU12@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@std@@YIXPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@HHU10@V?$CKeyPairCompareLess@U?$pair@JJ@std@@VCEngineTextureDecal@@@@@Z`
  - call 006cade0: `??4?$CRetailVector@UCCompositeBlendDesc@N00bee420@@@N00bee420@@QAEAAU01@ABU01@@Z` becomes `??4?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEAAV01@ABV01@@Z`
  - the Shape and Register lines describe the rewritten form; the new Shape line replaces them.
- 00bee4e0 `<plans>/src_K6_DECAL/00bee4e0.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self becomes `??$__copy_backward@PAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@std@@PAU12@H@std@@YIPAU?$pair@U?$pair@JJ@std@@VCEngineTextureDecal@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z`
  - call 006cade0: `??4?$CRetailVector@VCCompositeBlendDesc@@@@QAEAAU0@ABU0@@Z` becomes `??4?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEAAV01@ABV01@@Z`
  - the local models CRetailVector, SLongPair, PairLongPairTextureDecal and SRandomAccessIteratorTag are gone.
- 00beea00 `<plans>/src_K6_DECAL/00beea00.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - FABLE_RETAIL_STLP_VECTOR_ASSIGN (declaration only) becomes FABLE_RETAIL_STLP_VECTOR_C (body), the reason stands in the row.

Lines table: `<plans>/K6_DECAL_lines.tsv` (3 self, 3 source, 3 test, 2 call, 3 kind, 2 binding, 1 stays_open, 2 move).

## Names that stay open after this kit

- 006cade0: stays: 00bee7b0 binds ??4?$CRetailVector@VCCompositeBlendDesc@@@@QAEAAU0@ABU0@@Z own self binds ??4?$vector@UCCompositeBlendDesc@FableAssign_006cade0@@@Fabl. 00bee7b0 is in K3_10 (SR30)

## Checks

- lmpre: 0 new models, OK. selpick: 0 STOP, 0 LOOK. split.py: no name that is right today becomes split.
- 00bee4e0 goes from strong to pick-any; no landed object outside the kit defines the name. The only other definer of 00bee420's name is 00beea00, in the kit and equal.
- Newly emitted copies (nk): 005baf28 (`__uninitialized_copy`) and 006cab60 (`__copy_ptrs`), both equal to retail instruction for instruction, both homes explicit instantiations (pick-any); `operator new(size_t, void*)` 00405c10, home pick-any (243 landed copies). No strong home, no differing copy.
- **Order: not before K1_15.** Both heap rows emit `vector<CCompositeBlendDesc>::operator=` (home 006cade0, equal to retail); at HEAD that home is strong under a private name, K1_15 makes it pick-any under this one.
- The test texts are unchanged.
