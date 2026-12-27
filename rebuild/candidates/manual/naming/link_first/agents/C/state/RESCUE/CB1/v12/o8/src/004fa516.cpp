// std::uninitialized_fill_n(CCardDef*, unsigned int, const CCardDef&) -- STLport 4.6 _uninitialized.h: n copies of a definition in raw storage
// Leaf: ??$uninitialized_fill_n@PAVCCardDef@@IV1@@std@@YIPAVCCardDef@@PAV1@IABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x004FA516, 34 bytes, the first two arguments in ecx and edx, `ret 4`, compiled for size; one call, at 0x004FA354 in _M_fill_insert 0x004FA277.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Callee: _Construct 0x004EC08A for each element.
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
#include "engine/CCardDef.h"

template CCardDef* std::uninitialized_fill_n<CCardDef*, unsigned int, CCardDef>(CCardDef*, unsigned int, const CCardDef&);
