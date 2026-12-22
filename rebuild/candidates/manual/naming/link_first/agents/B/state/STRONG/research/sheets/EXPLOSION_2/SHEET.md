# EXPLOSION_2: the file-local filters and functors of CTCDExplosion (four STLport / ForEachIf instances)

## Names
- 0080e2f0 ??$remove_if@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@VCIsFirstElementEqualTo@?A0x5e0655bb@@@std@@YIPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@0@PAU10@0VCIsFirstElementEqualTo@?A0x5e0655bb@@@Z (right at HEAD). Sources: Ego_r.pdb ?A0x41ace303 (CIsFirstElementEqualTo, CThingFilter_IsThrownByExplosion, CGetThingFromIntelligentPointer, all class key V) and the functor classes CApplyAdditionalExplosiveImpulseIfInsideRing / ..SmearedLine.
- 0080e530 ??$ForEachIf@PAPAVCThing@@VCThingFilter_IsThrownByExplosion@?A0xb7bcf38b@@VCApplyAdditionalExplosiveImpulseIfInsideRing@@@@YIXPAPAVCThing@@0VCThingFilter_IsThrownByExplosion@?A0xb7bcf38b@@VCApplyAdditionalExplosiveImpulseIfInsideRing@@@Z. Sources: Ego_r.pdb ?A0x41ace303 (CIsFirstElementEqualTo, CThingFilter_IsThrownByExplosion, CGetThingFromIntelligentPointer, all class key V) and the functor classes CApplyAdditionalExplosiveImpulseIfInsideRing / ..SmearedLine.
- 0080e5d0 ??$ForEachIf@PAPAVCThing@@VCThingFilter_IsThrownByExplosion@?A0x646e14a3@@VCApplyAdditionalExplosiveImpulseIfInsideSmearedLine@@@@YIXPAPAVCThing@@0VCThingFilter_IsThrownByExplosion@?A0x646e14a3@@VCApplyAdditionalExplosiveImpulseIfInsideSmearedLine@@@Z. Sources: Ego_r.pdb ?A0x41ace303 (CIsFirstElementEqualTo, CThingFilter_IsThrownByExplosion, CGetThingFromIntelligentPointer, all class key V) and the functor classes CApplyAdditionalExplosiveImpulseIfInsideRing / ..SmearedLine.
- 0080ebe0 ??$transform@PAV?$CIntelligentPointer@VCThing@@@@V?$back_insert_iterator@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@std@@VCGetThingFromIntelligentPointer@?A0x5917f49b@@@std@@YI?AV?$back_insert_iterator@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@0@PAV?$CIntelligentPointer@VCThing@@@@0V10@VCGetThingFromIntelligentPointer@?A0x5917f49b@@@Z. Sources: Ego_r.pdb ?A0x41ace303 (CIsFirstElementEqualTo, CThingFilter_IsThrownByExplosion, CGetThingFromIntelligentPointer, all class key V) and the functor classes CApplyAdditionalExplosiveImpulseIfInsideRing / ..SmearedLine.

## Rows to edit (5; symbols and opt-ins: rows.tsv)
- 0080e530 (draft, NOT compiled: /opt/fable_lane/sr/sheets/EXPLOSION_2/src/0080e530.cpp): name only: the filter is a class (V) in the PDB; "struct CThingFilter_IsThrownByExplosion {" becomes "class CThingFilter_IsThrownByExplosion { public:".
- 0080e5d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/EXPLOSION_2/src/0080e5d0.cpp): the same.
- 0080ebe0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/EXPLOSION_2/src/0080ebe0.cpp): name only: give the local vector its allocator parameter: "template <class T> class allocator { };  template <class T, class A = allocator<T> > class vector", and the same two parameters on the out-of-line _M_insert_overflow.
- 0080c590 (draft, NOT compiled: /opt/fable_lane/sr/sheets/EXPLOSION_2/src/0080c590.cpp): one edit binds three homes: (1) a local std::vector<CThing*> (allocator parameter as in 0080ebe0, inline ctor/dtor as CThingVector now) and std::back_insert_iterator, (2) namespace { class CGetThingFromIntelligentPointer { public: CThing* operator()(const CIntelligentPointer<CThing>&) const; }; class CThingFilter_IsThrownByExplosion { public: bool operator()(CThing*) const; }; }, (3) global classes CApplyAdditionalExplosiveImpulseIfInsideRing(const C3DVector&, float, float) and ..SmearedLine(const C3DVector&, const C3DVector&, float) in place of CRingImpulse / CLineImpulse, (4) declared templates std::transform and ForEachIf, all __fastcall; the iterators are CIntelligentPointer<CThing>* and CThing**.
- 0080d750 (draft, NOT compiled: /opt/fable_lane/sr/sheets/EXPLOSION_2/src/0080d750.cpp): SEmitter becomes std::pair<CIntelligentPointer<CThing>, long>, CEmitterThingIs becomes namespace { class CIsFirstElementEqualTo { public: CIntelligentPointer<CThing> Value; .. }; }, remove_if the declared STLport template in std.

## Settled: do not decide again
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- All homes and callers are one unit in retail (hash 41ace303); EXPLOSION_1 is its fourth caller row. The two sheets do not touch the same rows.
- 0080ebe0 is also a definer row of sheet HOLYSITE: whichever lands second takes the text of the first.
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Rows: 0080c190 0080c590 0080d0b0 0080d300 0080d750 0080e2f0 0080e530 0080e5d0 0080ebe0 0080e060 0080df90.

## Read or inferred
- Read: all six sources.
- Inferred: that the empty filter by value pushes the same byte slot as SIterTag did (the draft gives it a user constructor for that reason).

STATUS: READY TO TRY (0080c590 and 0080d750; the three self rows are name-only)
