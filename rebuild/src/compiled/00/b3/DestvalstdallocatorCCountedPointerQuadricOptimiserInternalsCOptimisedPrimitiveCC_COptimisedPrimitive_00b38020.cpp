// CCountedPointer<CEnginePrimitiveManagerParticleSpriteTrailGroup>::~CCountedPointer() -- release one counted pointer
// Leaf: ??1?$CCountedPointer@VCEnginePrimitiveManagerParticleSpriteTrailGroup@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B38020, 53 bytes, no retail caller (the unreferenced out-of-line COMDAT copy the Engine_Primitive_Renderer TU emits).
//   Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
//
// The shared count block's RefCount drops by one; at zero its DeleteFunc runs on the block's Data and the block is
// freed. Data and then Info are cleared (the destructor's Data-first order, engine/CCountedPointer.h: retail emits one
// ~CCountedPointer COMDAT per T). The catalog's "Release" placeholder and the earlier _Dest_val label name this body; the
// order of the two stores is the destructor's, not ReleaseData's (Info first).
// Identity (one PDB, owner rule 2026-11-30; PLAN5 D5b, round-15 ruling 2): T from FableWin.pdb's Debug\Engine_Primitive_Renderer.obj module stream:
//   the module lists exactly 23 ~CCountedPointer<T> copies whose T has no placed retail copy and the retail TU holds exactly 23 placeholder copies (count-equal). This copy sits between the proven anchors 0x00B37FB0 (ordinal 134, CCountedPointer<CEnginePrimitiveManagerParticleSpriteGroup>::Reset) and 0x00B38060 (ordinal 137, CCountedPointer<CEnginePrimitiveManagerParticleSpriteTrailGroup>::Reset);
//   that gap holds exactly this copy, and exactly one candidate ordinal lies between the two: ~CCountedPointer<CEnginePrimitiveManagerParticleSpriteTrailGroup> (ordinal 136).
//   As in the module stream, the copy comes right before its own T's Reset. Was a generated stand-in pointee class (EXTRA_RULES 2026-10-28).
// Matching: `this` in ecx; DeleteFunc is __fastcall (Data in ecx); the block goes back through operator delete.
#include "engine/CCountedPointer.h"
class CEnginePrimitiveManagerParticleSpriteTrailGroup;
template CCountedPointer<CEnginePrimitiveManagerParticleSpriteTrailGroup>::~CCountedPointer();
