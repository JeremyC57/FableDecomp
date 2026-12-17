// CCountedPointer<C3DQuadricBasedMeshOptimiser>::~CCountedPointer() -- release one counted pointer
// Leaf: ??1?$CCountedPointer@VC3DQuadricBasedMeshOptimiser@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A29870, 53 bytes, no retail caller (the unreferenced out-of-line COMDAT copy the lib_mesh_data_bank TU emits).
//   Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
//
// The shared count block's RefCount drops by one; at zero its DeleteFunc runs on the block's Data and the block is
// freed. Data and then Info are cleared (the destructor's Data-first order, engine/CCountedPointer.h: retail emits one
// ~CCountedPointer COMDAT per T). The catalog's "Release" placeholder and the earlier _Dest_val label name this body; the
// order of the two stores is the destructor's, not ReleaseData's (Info first).
// Identity: PLACEMENT GUESS (rebuild/oracles/placement_guesses.tsv, basis module-order). FableWin.pdb's .\Debug\lib_mesh_data_bank.obj module stream (one PDB)
//   lists exactly 4 unplaced ~CCountedPointer<T> between the ordinals of the proven anchors 0x00A29800 (ordinal 257, CCountedPointer<C3DAnimationManager>::Reset) and 0x00A299C0 (ordinal 282, CCountedPointer<C3DMesh2>::Reset),
//   and the retail gap between those anchors holds exactly 4 placeholder copies (count-equal gap of 4). Copy 1 of 4 in address order takes
//   candidate 1 of 4 in module order: ~CCountedPointer<C3DQuadricBasedMeshOptimiser> (ordinal 264). That order disagrees with retail in 3 of 19 modules on the 96 placed copies.
//   Was a generated stand-in pointee class (EXTRA_RULES 2026-10-28).
// Matching: `this` in ecx; DeleteFunc is __fastcall (Data in ecx); the block goes back through operator delete.
#include "engine/CCountedPointer.h"
class C3DQuadricBasedMeshOptimiser;
template CCountedPointer<C3DQuadricBasedMeshOptimiser>::~CCountedPointer();
