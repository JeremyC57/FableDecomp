// std::__destroy_aux(CCardPositionsDef*, CCardPositionsDef*, const __false_type&) -- STLport 4.6 _construct.h: destroys each definition of the range
// Leaf: ??$__destroy_aux@PAVCCardPositionsDef@@@std@@YIXPAVCCardPositionsDef@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DA61A, 28 bytes, the range in ecx and edx, `ret 4`, compiled for size; six calls, one of them at 0x004EBD9B in _M_clear 0x004EBD8D.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// Each element is destroyed through slot 0 of its class table 0x012439DC; an element has 0x48 bytes.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
#include "engine/CCardPositionsDef.h"

template void std::__destroy_aux<CCardPositionsDef*>(CCardPositionsDef*, CCardPositionsDef*, const std::__false_type&);
