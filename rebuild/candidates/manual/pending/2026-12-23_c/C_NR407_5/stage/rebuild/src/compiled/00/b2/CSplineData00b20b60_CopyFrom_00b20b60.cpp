// NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData::Copy(const CSplineRandomOffsetData& other) -- copies the two flags and the two offset arrays.
// Leaf: ?Copy@CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAEXABV123@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B20B60, 49 bytes.
// Evidence: Ego_r.pdb + FableWin.pdb; caller 0x00B22467 (InterpolateTo). vector<C3DVector>::operator= is 0x0075B8D0.
// TU: psc_spline_base.obj holds this member and CPSCSplineBase::DatabaseCopy 0x00B22530, which expands it. This row is an Option S thin row of the
//   unit 0x00B22530, which defines the member as an ordinary one before its user. Included below with no code of its own.
#include "../src/compiled/00/b2/NParticleEngineCPSCSplineBase_DatabaseCopy_00b22530.cpp"
