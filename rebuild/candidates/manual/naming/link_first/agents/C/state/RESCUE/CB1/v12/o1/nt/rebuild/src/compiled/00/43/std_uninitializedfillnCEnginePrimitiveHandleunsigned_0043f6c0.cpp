// std::__uninitialized_fill_n<CEnginePrimitiveHandle*, unsigned int, CEnginePrimitiveHandle> -- copies one primitive handle into n places, returns the end
// Leaf: ??$__uninitialized_fill_n@PAVCEnginePrimitiveHandle@@IV1@@std@@YIPAVCEnginePrimitiveHandle@@PAV1@IABV1@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043F6C0, __fastcall, `ret 8`; callers 0x00441459 and 0x00485D66.
// The element is CEnginePrimitiveHandle: its copy constructor is expanded (class table 0x0122F598, then the counted pointer with its count).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"

template CEnginePrimitiveHandle* std::__uninitialized_fill_n<CEnginePrimitiveHandle*,unsigned int,CEnginePrimitiveHandle>(CEnginePrimitiveHandle*, unsigned int, const CEnginePrimitiveHandle&, const std::__false_type&);
