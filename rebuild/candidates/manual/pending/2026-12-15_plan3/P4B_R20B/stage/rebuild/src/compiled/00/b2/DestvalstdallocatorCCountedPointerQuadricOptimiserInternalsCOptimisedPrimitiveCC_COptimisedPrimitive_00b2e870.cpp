// CCountedPointer<CCompositeSurfaceCache>::~CCountedPointer() -- release one counted pointer
// Leaf: ??1?$CCountedPointer@VCCompositeSurfaceCache@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B2E870, 53 bytes, no retail caller (the unreferenced out-of-line COMDAT copy the engine_surface_composition_manager TU emits).
//   Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
//
// The shared count block's RefCount drops by one; at zero its DeleteFunc runs on the block's Data and the block is
// freed. Data and then Info are cleared (the destructor's Data-first order, engine/CCountedPointer.h: retail emits one
// ~CCountedPointer COMDAT per T). The catalog's "Release" placeholder and the earlier _Dest_val label name this body; the
// order of the two stores is the destructor's, not ReleaseData's (Info first).
// Identity: PLACEMENT GUESS (rebuild/oracles/placement_guesses.tsv, basis module-order). FableWin.pdb's Debug\engine_surface_composition_manager.obj module stream (one PDB)
//   lists exactly 2 unplaced ~CCountedPointer<T> between the ordinals of the proven anchors 0x00B2E290 (ordinal 77, CCountedPointer<CCompositeSurfaceCache>::Reset) and 0x00B2ED60 (ordinal 324, ??_GCGraphicFrame@@QAEPAXI@Z),
//   and the retail gap between those anchors holds exactly 2 placeholder copies (count-equal gap of 2). Copy 2 of 2 in address order takes
//   candidate 2 of 2 in module order: ~CCountedPointer<CCompositeSurfaceCache> (ordinal 305). That order disagrees with retail in 3 of 19 modules on the 96 placed copies.
//   Was a generated stand-in pointee class (EXTRA_RULES 2026-10-28).
// Matching: `this` in ecx; DeleteFunc is __fastcall (Data in ecx); the block goes back through operator delete.
#include "engine/CCountedPointer.h"
class CCompositeSurfaceCache;
template CCountedPointer<CCompositeSurfaceCache>::~CCountedPointer();
