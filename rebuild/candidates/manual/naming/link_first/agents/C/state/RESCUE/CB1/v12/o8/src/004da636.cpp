// std::__destroy_aux(CCardDef*, CCardDef*, const __false_type&) -- STLport 4.6 _construct.h: destroys each definition of the range
// Leaf: ??$__destroy_aux@PAVCCardDef@@@std@@YIXPAVCCardDef@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DA636, 28 bytes, the range in ecx and edx, `ret 4`, compiled for size; six calls, one of them at 0x004EC02A in _M_clear 0x004EC01C.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Each element is destroyed through slot 0 of its class table 0x01243A44; an element has 0x44 bytes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardDef.h"

template void std::__destroy_aux<CCardDef*>(CCardDef*, CCardDef*, const std::__false_type&);
