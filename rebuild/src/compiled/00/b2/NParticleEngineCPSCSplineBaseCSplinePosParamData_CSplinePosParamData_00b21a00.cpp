// NParticleEngine::CPSCSplineBase::CSplinePosParamData::CSplinePosParamData(const CCardinalSpline&) -- one parameter per control point.
// Leaf: ??0CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B21A00.
// Evidence: Ego_r.pdb + FableWin.pdb ??0CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z; callers 0x00B224F9
// (InterpolateTo) and 0x00B22606 (DatabaseCopy). vector<unsigned long>::resize is 0x00464931.
// TU: psc_spline_base.obj holds this constructor (FableWin.pdb, number 15, among the ordinary functions), DatabaseSerialise 0x00B22670 and ReadBinary
//   0x00B22B40, which both expand it; InterpolateTo 0x00B22310 and DatabaseCopy 0x00B22530 call it. This row is an Option S thin row of the unit
//   0x00B22670, which defines the constructor as an ordinary member before its users: one strong definition, equal to retail. Included below with no
//   code of its own.
#include "../src/compiled/00/b2/NParticleEngineCPSCSplineBase_DatabaseSerialise_00b22670.cpp"
