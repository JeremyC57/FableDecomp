// NParticleEngine::CPSCSplineBase::ReadBinary(CDataInputStream& in) -- load a spline component: the control-point count and points into the cardinal spline, then the optional random-offset data and the optional position-parameter data (each re-created bound to the spline and read by itself, or left released)
// Leaf: ?ReadBinary@CPSCSplineBase@NParticleEngine@@UAEXAAVCDataInputStream@@@Z
// Name: FableWin.pdb / Ego_r.pdb ?ReadBinary@CPSCSplineBase@NParticleEngine@@UAEXAAVCDataInputStream@@@Z; slot 15 of the CPSCSplineBase
//   vtable 0x012A0B14 (rtti-vtables.tsv); called non-virtually by 0x00B068F0 / 0x00B1B1B0. The two nested readers are the FableWin
//   ?ReadBinary@CSplineRandomOffsetData@...@QAEXAAVCDataInputStream@@@Z / ?ReadBinary@CSplinePosParamData@...@QAEXAAVCDataInputStream@@@Z
//   (reference, as their landed definitions 0x00B22100 / 0x00B21C90 spell them).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B22B40, 594 bytes, `ret 4` (virtual).
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (slow path of the inlined Read) / Read3DVector 0x009950F0,
//   STLport vector<C3DVector>(size_type) 0x007C2AB0 / vector<C3DVector>::operator= 0x0075B8D0, operator new 0x00BFEA1A, free 0x00BFEA14,
//   operator delete 0x00BFE9BC, CSplineRandomOffsetData(const CCardinalSpline&) 0x00B21DD0 / ReadBinary 0x00B22100,
//   CSplinePosParamData::ReadBinary 0x00B21C90 (its constructor is inline here), vector<unsigned long>::resize(size_type, const unsigned long&) 0x00464931,
//   CCountedPointer<..>::Reset(T*) 0x00B23240 / 0x00B23170.
// TU: psc_spline_base.obj holds this function behind CPSCSplineBase::DatabaseSerialise 0x00B22670 (FableWin.pdb, numbers 44 and 45). This row is an
//   Option S thin row of the unit 0x00B22670, where the constructor 0x00B21A00 stands before both users and is expanded in both. Included below with
//   no code of its own.
#include "../src/compiled/00/b2/NParticleEngineCPSCSplineBase_DatabaseSerialise_00b22670.cpp"
