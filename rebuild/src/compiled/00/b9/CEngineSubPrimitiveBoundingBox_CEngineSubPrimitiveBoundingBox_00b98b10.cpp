// CEngineSubPrimitiveBoundingBox::CEngineSubPrimitiveBoundingBox(CEngineInternalPrimitiveOcclusionBase* parent) -- the sub-primitive base (parent kept, no next sub-primitive) and this class's vtable
// Leaf: ??0CEngineSubPrimitiveBoundingBox@@QAE@PAVCEngineInternalPrimitiveOcclusionBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B98B10, 34 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): stores vtable 0x012A3E84 (RTTI .?AVCEngineSubPrimitiveBoundingBox@@ : CEngineSubPrimitiveBase : CBaseClassNonCopyable : CBaseClass);
//   FableWin.pdb ??0CEngineSubPrimitiveBoundingBox@@QAE@PAVCEngineInternalPrimitiveOcclusionBase@@@Z; callers the RenderPrimitive members 0x00B9A4A0 / 0x00BA1140 / 0x00BABF70 (frame-local sub-primitives).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
// Shape (family K056, representative 0x00B98B10): CEngineSubPrimitiveBase's inline constructor (Ego_r.pdb members: Parent +0x0C,
//   NextSubPrimitive +0x10 cleared; RenderFlags / Alpha / Manager left for the renderer); the base's own vptr store is dead
//   and dropped, leaving only the derived one.
// TU: an inline constructor of engine/CEngineSubPrimitiveBoundingBox.h, so a pick-any COMDAT of every object that uses it (Fable.exe calls it at 0x00B9A5BE, 0x00BA12C4,
//   0x00BAC062 and 0x00BD7373). The file of the class's deleting destructor 0x00B9C130 uses it and stores the class table; that file is included with no code of its own.
#include "../src/compiled/00/b9/CEngineSubPrimitiveBoundingBox_scalardeletingdestructor_00b9c130.cpp"
