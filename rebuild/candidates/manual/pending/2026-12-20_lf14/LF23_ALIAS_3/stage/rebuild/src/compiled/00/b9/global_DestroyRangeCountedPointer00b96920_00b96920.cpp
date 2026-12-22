// void __fastcall std::__destroy_aux<class CCountedPointer<class CEngineSceneGrid> *>(class CCountedPointer<class CEngineSceneGrid> *, class CCountedPointer<class CEngineSceneGrid> *, struct std::__fals
// Leaf: ??$__destroy_aux@PAV?$CCountedPointer@VCEngineSceneGrid@@@@@std@@YIXPAV?$CCountedPointer@VCEngineSceneGrid@@@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B96920; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_3; best evidence, one source): the retail caller 0x00B94540 (CEngineSceneMap::ResizeLevels) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?DestroyRange_CountedPointer_00b96920@@YIXPAUCCountedPointer@@0UCRetailAllocator@@@Z.
// Model: the caller 0x00B94540's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 6ddb236f0f).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x00B97CB0 binds this address as ??$__destroy_aux@PAV?$CCountedPointer@VCUnprovenPointee_00b97cb0@@@@@std@@YIXPAV?$CCountedPointer@VCUnprovenPointee_00b97cb0@@@@0ABU__false_type@0@@Z
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CENGINESCENEMAP_RESIZELEVELS
#include "engine/CEngineSceneMap.h"

template void __fastcall std::__destroy_aux<CCountedPointer<CEngineSceneGrid> *>(CCountedPointer<CEngineSceneGrid> *, CCountedPointer<CEngineSceneGrid> *, std::__false_type const &);
