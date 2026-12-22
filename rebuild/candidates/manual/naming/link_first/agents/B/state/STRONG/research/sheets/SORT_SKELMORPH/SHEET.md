# SORT_SKELMORPH: the std::sort chain of CVectorMap<long, CRandomAppearanceMorph::CSkeletalMorph> and its _M_insert_overflow
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0086c620 ??$__linear_insert@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@U12@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceM. Its two callees are landed under this element (0086A4A0, 0086A6E0) (read).
- 0086c830 ??$__insertion_sort@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorp. Called by the sort 0086DD80 and the unlanded final insertion sort (read).
- 0086dd80 ??$sort@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@0V?$CK. NOT in the 586 list, claim it: name already bound by landed 0086BB60 (read).
- 0086cc50 ?_M_insert_overflow@?$vector@U?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@V?$allocator@U?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@@2@@std@@IAEXPAU?$pair@JVCSkeletalMorph@CRandomA. Name already bound by landed 0086CD70 (read).
## Rows to edit (7; symbols, drafts and opt-ins: rows.tsv)
- 0086c620 (home): explicit instantiation of the shared __linear_insert (draft in src/, form of landed 0077E960); strong -> pick-any
- 0086c830 (home): explicit instantiation of the shared __insertion_sort (draft in src/, form of landed 0077ECB0); strong -> pick-any
- 0086dd80 (home): explicit instantiation of the shared sort (draft in src/, form of landed 00A84160); strong -> pick-any
- 0086cc50 (home): self gains the allocator and the letter I (protected): explicit instantiation of the shared _M_insert_overflow (draft in src/); strong -> pick-any
- 0086bb60: AddSkeletalMorph: Morphs.push_back expanded: own vector -> engine/CVectorMap.h with engine/CRandomAppearanceMorph.h (as VECOVF_MORPHS does for the sibling 0086BC10), FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE; its own _M_insert_overflow body goes. Fallback, name only: the local vector gains `class _Alloc = allocator<_Tp>`, _M_insert_overflow protected and only declared
- 0086de90: this is CVectorMap<long, CSkeletalMorph>::Sort (landed twin 009B89B0): one-line explicit instantiation as for 0081E150 in SORT_MORPHENTRY; new self. Not in the list: claim it, or leave it out
- 0086d740: CVectorMap<long, CSkeletalMorph>::Insert(const K&, const V&), name right: one-line instantiation on engine/CVectorMap.h (form of landed 009B7A50), headers as the drafts here; its own _M_insert_overflow body goes
## Settled, do not decide again
- 0086A4A0, 0086A6E0, 0086AF60, 0086DB30 are right already: nothing.
- In 0086DD80 retail expands __final_insertion_sort; do not add the FINAL_INSERTION_OUTOFLINE opt-in.
## Read or inferred, other groups
- Read: retail calls, landed names. Inferred: the headers compile with the define set of landed 0086D4E0.

STATUS: READY TO TRY (compile the 4 home drafts, 0086BB60 and 0086D740; 0086BFB0 holds a differing copy of 0086CC50: compare first)
