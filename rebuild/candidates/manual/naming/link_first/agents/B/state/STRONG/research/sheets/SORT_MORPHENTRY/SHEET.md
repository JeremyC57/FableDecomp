# SORT_MORPHENTRY: the std::sort chain of CVectorMap<EHeroMorphType, CTextureMorphEntry> (CTextureMorphs)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0081bda0 ??$__linear_insert@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@. Element: landed 0081D340 and 0081DB70 in the same chain and landed 0081D920 all say pair<EHeroMorphType, CTextureMorphEntry> (read); Ego_r layout CTextureMorphs.Morphs.
- 0081c490 ??$__insertion_sort@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@. Name already bound by landed 0081D340 (read).
- 0081e030 ??$sort@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@0V?$CKeyPair. Calls 0081DB70 and 0081D340 (read).
- 00819940 ??$__unguarded_linear_insert@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCTextureMo. NOT in the 586 list, claim it: called by 0081BDA0 and 0081A8B0 only (read). Same body as today with the real types.
- 0081a8b0 ??$__unguarded_insertion_sort_aux@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@U12@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCTextureMorphEntry@@@@@std@@YIXPAU?$pair@W4EHeroMorphType@@VCText. NOT in the 586 list, claim it: name already bound by landed 0081D340 (read).
- 00819670 ??$__copy_backward@PAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@PAU12@H@std@@YIPAU?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z. HELD BY A: no edit here. This is its right name (std::__copy_backward of the element, already bound by landed 0081CBB0); the respell goes to A or to a later kit. 0081BDA0 may bind it now: the alias table maps it.
## Rows to edit (8; symbols, drafts and opt-ins: rows.tsv)
- 0081bda0 (home): explicit instantiation of the shared __linear_insert (draft in src/, form of landed 0077E960); strong -> pick-any
- 0081c490 (home): explicit instantiation of the shared __insertion_sort (draft in src/, form of landed 0077ECB0); strong -> pick-any
- 0081e030 (home): explicit instantiation of the shared std::sort with __final_insertion_sort out of line (draft in src/, form of landed 00CB7780); strong -> pick-any
- 00819940 (home): explicit instantiation of the shared __unguarded_linear_insert (draft in src/, form of landed 0077E6A0); strong -> pick-any
- 0081a8b0 (home): explicit instantiation of the shared __unguarded_insertion_sort_aux (draft in src/, form of landed 004DFD60); strong -> pick-any
- 0081e150: this is CVectorMap<EHeroMorphType, CTextureMorphEntry>::Sort (its callee sorts only this element; landed twin 009B89B0): `template void CVectorMap<EHeroMorphType, CTextureMorphEntry>::Sort();` with FABLE_RETAIL_STLP_SORT_FASTCALL and FABLE_RETAIL_CVECTORMAP_SORT; new self
- 0081b300 (certain): draft in src/, NOT compiled. Port to CTextureMorphs of engine/CTCHeroMorph.h (new declaration-only opt-in, tables.tsv); the stream model stays. Its calls then name std::sort 0081E030 and vector::resize 0081D920 rightly. If the port does not match, keep the row text and change only the names of the two calls, but do not drop the row: 0081D920 needs it
- 0081b2a0: local CMorphPairVector20 / CKeyPairCompareLess go; member CVectorMap<EHeroMorphType, CTextureMorphEntry> from engine/CTCHeroMorph.h (define set of the drafts, plus FABLE_RETAIL_CVECTORMAP_INSERT and FABLE_RETAIL_STLP_SORT_FASTCALL): insert, then sort. Own name and 0081D620 (push_back) stay as they are. If it does not match, leave the row: the alias table covers the old spelling
## Settled, do not decide again
- 0081D340 and 0081DB70 are right already: nothing.
- The comparator is empty; /Gr algorithm templates are __fastcall.
- Order inside the kit does not matter, the five edited homes together.
- 0081B2A0 may be dropped if it fails. 0081B300 may not (coordinator, 2026-12-22): the made-up `resize` name it shares with 0086F680 must lose one of its two targets, 0081D920 and 00870040.
## Read or inferred, other groups
- Read: retail calls and landed names. Inferred: that engine/CTCHeroMorph.h compiles with the define set taken from SR7's graded 00720CB0 (same header, other element).

STATUS: READY TO TRY (compile the 5 home drafts, 0081E150 and 0081B300; 0081B2A0 is optional)
