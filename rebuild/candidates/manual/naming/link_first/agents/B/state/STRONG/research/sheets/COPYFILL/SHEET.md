# COPYFILL: copy and allocate helpers under stand-in names
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 005f847f ??$__copy@PBV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PAV1@H@std@@YIPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z. Name already bound by landed 005F9F5A (read).
- 005f8c0a ??$__copy_ptrs@PBV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PAV1@@std@@YIPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PBV1@0PAV1@ABU__false_type@0@@Z. 21 bytes, calls only 005F847F with a tag and 0; name form of landed 009F63B0 (read). No caller.
- 00672210 enum ENavigatorType * __fastcall std::__copy_backward_ptrs<enum ENavigatorType *, enum ENavigatorType *>(enum ENavigatorType *, enum ENavigatorType *, enum ENavigatorType *, struct std::__false_type const &). Name already bound by landed 006721C0, its only caller (read).
- 009b4650 ??$__linear_insert@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@U12@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@0U10@V?$CKeyPairCompareLess. Its callee 009B18E0 and the insertion sort 009B5670 of the same sort are landed under this element (read).
- 009b1a30 ??$__unguarded_linear_insert@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@U12@V?$CKeyPairCompareLess@KVCSubDefInfo@CDefClassBase@@@@@std@@YIXPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@U10@V?$CKeyPairCo. Name already bound by landed 009B5670 (read).
- 009b18e0 ??$__copy_backward@PAU?$pair@KVCSubDefInfo@CDefClassBase@@@std@@PAU12@H@std@@YIPAU?$pair@KVCSubDefInfo@CDefClassBase@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z. THE HOME: right at HEAD; only its binder 009B4650 is wrong.
- 00a53650 ??$_M_allocate_and_copy@PBVC3DVectorWord@C3DAnimationSequenceData@@@?$vector@VC3DVectorWord@C3DAnimationSequenceData@@V?$allocator@VC3DVectorWord@C3DAnimationSequenceData@@@std@@@std@@IAEPAVC3DVectorW. Name already bound by landed 00A54CB0, its only caller (read).
- 00adc120 ??$__copy@PBVCVertexGroupBlock@@PAV1@H@std@@YIPAVCVertexGroupBlock@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z. Name already bound by landed 00ADCA30 (read).
- 00673f90 ??$_M_allocate_and_copy@PBU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@@?$vector@U?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@V?$allocator@U?$pair@KVCTextureMorph@CRandomAppearanceMo. NOT here: edited in UNINIT_1.
## Rows to edit (8; symbols, drafts and opt-ins: rows.tsv)
- 005f847f (home): name only: instantiate __copy<const TAbilityDefPointer*, TAbilityDefPointer*, int>(const TAbilityDefPointer*, const TAbilityDefPointer*, TAbilityDefPointer*, ...); body unchanged
- 005f8c0a (home): NOT in the list, claim it: this is __copy_ptrs(first, last, result, const __false_type&) of the same copy: `return __copy(first, last, result, random_access_iterator_tag(), (int*)0);` as an STLport template with explicit instantiation, both optimize pragmas and the class text of 005F847F kept (first and last pass through in ecx / edx)
- 00672210 (home): name only: long -> ENavigatorType, function into std as `template <class _BI1, class _BI2> _BI2 __copy_backward_ptrs(_BI1, _BI1, _BI2, const __false_type&)` with explicit instantiation <ENavigatorType*, ENavigatorType*>; the inline __copy_backward stays. Shared-header alternative: form of landed 00A95A70. Enum: `enum ENavigatorType { NAVIGATOR_TYPE_0 };` as landed 006721C0 has it
- 009b4650 (home): the wrong binder of 009B18E0: SValue8 is CDefClassBase::CSubDefInfo. Name only: replace SValue8 by the type from engine/CDefClassBase.h (define set of landed 009B18E0), nothing else; both callee names become right
- 009b1a30 (home): NOT in the list, claim it: SValue8 -> CDefClassBase::CSubDefInfo, as 009B4650
- 00a53650 (home): explicit instantiation of the shared member template (draft in src/, form of landed 00433DB5). Fallback: keep the text, make _M_allocate_and_copy a member template on the iterator and replace C3DTriangle2 by C3DAnimationSequenceData::C3DVectorWord (three shorts, as landed 00A52040 has it)
- 00adc120 (home): explicit instantiation of the shared __copy (draft in src/, form of landed 0051CAE0, same 79 bytes; element headers as landed 00ADCC80). Fallback: keep the text and replace the two invented structs by CVertexGroupBlock
- 005f9f5a: optional, name only: its own self lacks the allocator (landed 005F4B30 binds the full form): `template <class T, class A = allocator<T> > class vector`; claim it if done
## Settled, do not decide again
- Independent rows; 009B4650 and 009B1A30 go together.
## Read or inferred, other groups
- Read: call sites, landed names. Inferred: name-only edits keep the bytes; 00A53650 and 00ADC120 are uncompiled drafts.

STATUS: READY TO TRY (compile 00A53650 and 00ADC120; the rest is name-only)
