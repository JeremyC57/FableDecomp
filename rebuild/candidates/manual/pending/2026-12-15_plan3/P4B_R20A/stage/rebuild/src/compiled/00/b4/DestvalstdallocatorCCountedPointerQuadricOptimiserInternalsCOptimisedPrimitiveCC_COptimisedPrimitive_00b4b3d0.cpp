// CCountedPointer<CEnginePrimitiveManager2DAnimatedMeshes>::~CCountedPointer() -- release one counted pointer
// Leaf: ??1?$CCountedPointer@VCEnginePrimitiveManager2DAnimatedMeshes@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B4B3D0, 53 bytes, no retail caller (the unreferenced out-of-line COMDAT copy the Engine_Primitive_Renderer_2D TU emits).
//   Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
//
// The shared count block's RefCount drops by one; at zero its DeleteFunc runs on the block's Data and the block is
// freed. Data and then Info are cleared (the destructor's Data-first order, engine/CCountedPointer.h: retail emits one
// ~CCountedPointer COMDAT per T). The catalog's "Release" placeholder and the earlier _Dest_val label name this body; the
// order of the two stores is the destructor's, not ReleaseData's (Info first).
// Identity (one PDB, owner rule 2026-11-30; PLAN5 D5b, round-15 ruling 2): T from FableWin.pdb's Debug\Engine_Primitive_Renderer_2D.obj module stream:
//   the module lists 6 ~CCountedPointer<T> copies whose T has no placed retail copy; the retail TU holds 10 placeholder copies, so the pin below decides this one. This copy sits between the proven anchors 0x00B4B360 (ordinal 31, CCountedPointer<CEnginePrimitiveManager2DStaticMeshes>::Reset) and 0x00B4B410 (ordinal 34, CCountedPointer<CEnginePrimitiveManager2DAnimatedMeshes>::Reset);
//   that gap holds exactly this copy, and exactly one candidate ordinal lies between the two: ~CCountedPointer<CEnginePrimitiveManager2DAnimatedMeshes> (ordinal 33).
//   As in the module stream, the copy comes right before its own T's Reset. Was a generated stand-in pointee class (EXTRA_RULES 2026-10-28).
// Matching: `this` in ecx; DeleteFunc is __fastcall (Data in ecx); the block goes back through operator delete.
#include "engine/CCountedPointer.h"
class CEnginePrimitiveManager2DAnimatedMeshes;
template CCountedPointer<CEnginePrimitiveManager2DAnimatedMeshes>::~CCountedPointer();
