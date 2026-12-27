// std::uninitialized_fill_n(CCardPositionsDef*, unsigned int, const CCardPositionsDef&) -- STLport 4.6 _uninitialized.h: n copies of a definition in raw storage
// Leaf: ??$uninitialized_fill_n@PAVCCardPositionsDef@@IV1@@std@@YIPAVCCardPositionsDef@@PAV1@IABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FA087, 34 bytes, the first two arguments in ecx and edx, `ret 4`, compiled for size; one call, at 0x004F9ED2 in _M_fill_insert 0x004F9DF8.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callee: _Construct 0x004EBDF1 for each element.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_FALSE_TAG_POD
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardPositionsDef.h"

template CCardPositionsDef* std::uninitialized_fill_n<CCardPositionsDef*, unsigned int, CCardPositionsDef>(CCardPositionsDef*, unsigned int, const CCardPositionsDef&);
