# runs/uSF (agent BEH45, 2026-12-07): stale / made-up selves around the CCombatSequenceBase TU -- READY

3 rows, ACCEPT 3/3 strict headers + strict leaf, first attempt (MATCH 1, RELOCATION_MATCH 2; HEAD's registered standalone tests PASS, unchanged).

| address | change | grade |
|---|---|---|
| 0x008B3010 | port + respell the made-up free `?DestroyRange_CountedPointer_008b3010@@YIXPAUCCountedPointer@@0UCRetailAllocator@@@Z` (row-local CCountedPointer) -> `??$__destroy_aux@PAVCCombatAction@@@std@@YIXPAVCCombatAction@@0ABU__false_type@0@@Z`, the spelling its binder line (witness 0x008B3430) already gives: stlport/fable_containers.h FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL + engine/CCombatAction.h, emitted by explicit instantiation | RELOCATION_MATCH PASS |
| 0x008B25C0 | the same for `?Move_CountedPointer_008b25c0@@YIPAUCCountedPointer@@PAU1@00USIteratorTag@@1@Z` -> `??$__copy@PAVCCombatAction@@PAV1@H@std@@YIPAVCCombatAction@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z` (binder witness 0x008B0AB0); FABLE_RETAIL_STLP_COPY_NOINLINE | RELOCATION_MATCH PASS |
| 0x006926B0 | source unchanged: its `// Leaf:` is already `?IsPartOfComboChain@CCreatureActionBase@@UBE_NXZ` (Ego_r 0x00519010 + FableWin 0x01DB95A0; CCombatActionBase vftable 0x01259E44 slot 16) but self_symbols.tsv still holds the free stand-in `?CCreatureActionBase_IsPartOfComboChain@@YI_NXZ`; the re-grade's SELF_SYMBOLS line replaces it (BEH44 NAME_FIXES lead) | MATCH PASS |

- Plain std:: spellings (no DESCRIPTIVE line). No TABLE_CHANGES; no T3 line names a run row; no header.
- Gates: pk_all NEQ=0 x3; vtgate2 3/3 OK (no vtable); relocation symbols logs/relocs.txt; wsweep nothing missing; land_check pre (no-claim) PASS.
- EXPECTED_MOVES.tsv is for the stated landing order (after uLC): 0x008B25C0 and 0x008B3010 split_unknown -> agree_std (from the combined trksim2 over
  uLC + uSF + uCT, COMBINED_EXPECTED_MOVES.tsv at the workspace root). EXPECTED_MOVES_HEAD_ALONE.tsv: this run alone on HEAD (0x008B25C0 only;
  0x008B3010 keeps the made-up DestroyRange binder line until uLC's delete). Evidence: evidence/retail_<addr>.dis.
