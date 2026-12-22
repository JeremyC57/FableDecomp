# COPY_INSTANCES: two std::__copy instances and one std::__copy_backward with stand-in names

## Names
- 00af0d00 ??$__copy@PAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCParticleSystem@NParticleEngine@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z. Sources: STLport 4.6; landed binder 00af0e10 (vector<CCountedPointer<CParticleSystem> >::erase).
- 008001f0 ??$__copy@PAU?$pair@VC2DVector@@E@std@@PAU12@H@std@@YIPAU?$pair@VC2DVector@@E@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z. Sources: STLport 4.6; landed binder 008008b0 (Route is vector<pair<C2DVector, unsigned char> >, Ego_r).
- 0086d5a0 ??$__copy_backward@PAV?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@PAV1@H@std@@YIPAV?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z. Sources: STLport 4.6; landed binder 0086d960; the forward twin 0086dc10.

## Rows to edit (5; symbols and opt-ins: rows.tsv)
- 00af0d00 (draft, NOT compiled: /opt/fable_lane/sr/sheets/COPY_INSTANCES/src/00af0d00.cpp): explicit instantiation of the shared __copy; strong -> pick-any; new self.
- 00aeefe0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/COPY_INSTANCES/src/00aeefe0.cpp): CParticleSystemPtr is CCountedPointer<NParticleEngine::CParticleSystem> of the shared header; the copy is std::__copy, still visible and noinline.
- 008001f0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/COPY_INSTANCES/src/008001f0.cpp): explicit instantiation of the shared __copy (C2DVector is byte-packed, so the pair is 9 bytes); strong -> pick-any; new self.
- 00800c60 (draft, NOT compiled: /opt/fable_lane/sr/sheets/COPY_INSTANCES/src/00800c60.cpp): vector<pair<C2DVector, unsigned char> >::erase(first, last): the stand-in types get their real names; new self.
- 0086d5a0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/COPY_INSTANCES/src/0086d5a0.cpp): the element and tag types of landed 0086dc10; explicit instantiation of __copy_backward; new self.

## Settled: do not decide again
- 0086d5a0 stays a row-local copy of the template (as 0086dc10 is) because the shared header's __copy_backward arm drags CVectorMap in; its symbol is a pick-any template instance like 0086d960's.
- 0086d570 on my list: self right, BODYPARTMESH and SR3's recipe settle its only wrong caller. Nothing here.
- desc lines for the four new names: basis one-source:caller-binding.

## Read or inferred
- Read: sources, binders, header text.
- Inferred: engine/CCountedPointer.h operator= equals the row's in 00aeefe0 (landed 00af0e10 calls through the same class).

STATUS: READY TO TRY (compile 00aeefe0, 00af0d00 and 008001f0)
