// NParticleEngine::CPSCSplineBase::CSplinePosParamData::CSplinePosParamData(const CCardinalSpline&) -- stores the spline, constructs the empty parameter array and resizes it to one zeroed entry per spline control point
// Leaf: ??0CSplinePosParamData@CPSCSplineBase@NParticleEngine@@QAE@ABVCCardinalSpline@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B21A00, 73 bytes (+7 int3 padding). Callee: retail
// CArray<unsigned long>::resize(n, const unsigned long&) @ 0x00464931 (landed family shape; manifest label "push_back").
// Callers: 0x00B224F9 / 0x00B22606 (CPSCSplineBase).
// Layout (PDB CSplinePosParamData, retail-sized): PParentParticleSystem +0x0 and MaintainSplineShape +0x8 are left
// uninitialised; Spline +0x4; SplinePosParam +0xC is retail's three-pointer CArray (PDB 0x10). CCardinalSpline begins
// with its CArray<C3DVector> ControlPoints (12-byte elements: the 0x2AAAAAAB multiply + `sar edx,1` is /12).
// Shape: the init-list store of Spline is re-read through the member for the count, which is a NAMED local (passing
// the expression straight to resize schedules the zero temporary before the member load and colours the zero in eax
// instead of retail's hoisted `xor edx,edx`); CArray's inline constructor zeroes its three words from one zero register; the `unsigned long()` temporary bound to resize's const reference is homed in
// the constructor's dead argument slot (`mov [esp+8],edx ; lea edx,[esp+0Ch]`).
// Name: Ego_r.pdb and FableWin.pdb, the reference form; the callers bound a pointer form.
// Form: the shared engine/CPSCSplineBase.h inline constructor (FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29), so this home is the same pick-any COMDAT that DatabaseSerialise
//   0x00B22670 emits; resize(n, const unsigned long&) 0x00464931 is kept out of line.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CPSCSPLINEBASE_SERIAL_PASS29
#define FABLE_RETAIL_CPSCSPLINEBASE_PASS23
#include "engine/CPSCSplineBase.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline constructor, so that this object emits it; never called)
NParticleEngine::CPSCSplineBase::CSplinePosParamData* NewPosParamData(const CCardinalSpline& spline) { return new NParticleEngine::CPSCSplineBase::CSplinePosParamData(spline); }
}
