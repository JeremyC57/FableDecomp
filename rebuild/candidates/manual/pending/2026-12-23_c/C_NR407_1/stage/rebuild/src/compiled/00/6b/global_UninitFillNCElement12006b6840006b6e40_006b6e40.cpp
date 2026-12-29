// NEnvironmentInternal::CEnvironmentThemePriorityStack * std::__uninitialized_fill_n(CEnvironmentThemePriorityStack * first, unsigned int n, const CEnvironmentThemePriorityStack & x, const std::__false_type &) -- STLport 4.6 _uninitialized.h: n copies of x at first
// Leaf: ??$__uninitialized_fill_n@PAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@IV12@@std@@YIPAVCEnvironmentThemePriorityStack@NEnvironmentInternal@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B6E40, 42 bytes, __fastcall, `ret 8`.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
// Callee: vector<CEnvironmentThemePriorityStackEntry>::vector(const vector&) 0x006B6840; the element's copy constructor is the compiler's own and only calls it.
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_WRAPPER_EXPANSION_PASS27
#include "engine/CEnvironmentThemePriorityStack.h"

typedef NEnvironmentInternal::CEnvironmentThemePriorityStack Value;
template Value* __fastcall std::__uninitialized_fill_n(Value*, unsigned int, const Value&, const std::__false_type&);
