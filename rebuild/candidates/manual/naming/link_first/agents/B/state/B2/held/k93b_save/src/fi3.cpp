// std::vector<CCountedPointer<CEngineSceneGrid> >::_M_fill_insert -- insert n copies of x at pos (in place when capacity allows, else _M_insert_overflow)
// Leaf: x
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B97E90, 300 bytes, thiscall, `ret 0Ch`. RELOCATION_MATCH.
// Port (account B link-first, B_SCENEGRIDVEC_1; carried under A's batch-3 ruling (3)): the stand-in pointee CUnprovenPointee_00b97cb0 /
//   row-local CCountedPointer model replaced by engine/CCountedPointer.h (FABLE_RETAIL_CCOUNTEDPOINTER + _RELEASEDATA: ReleaseData 0x00B953E0 out
//   of line) + stlport/fable_containers.h. The pointee is CEngineSceneGrid: FableWin.pdb names vector<CCountedPointer<CEngineSceneGrid> > and
//   CEngineSceneMap::ResizeLevels 0x00B94540 / vector ctor 0x00B97AF0 / resize 0x00B98170 bind these instances under that spelling.
//   Explicit instantiation (pick-any); __fastcall helpers through the headers' existing opt-ins.
#include "rebuild_abi.h"
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CEngineSceneGrid;
template void std::vector<CCountedPointer<CEngineSceneGrid>, std::allocator<CCountedPointer<CEngineSceneGrid> > >::_M_fill_insert(CCountedPointer<CEngineSceneGrid> *, unsigned int, CCountedPointer<CEngineSceneGrid> const &);
