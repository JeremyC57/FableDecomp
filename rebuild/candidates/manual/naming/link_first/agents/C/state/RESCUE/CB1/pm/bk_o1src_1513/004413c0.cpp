// std::vector<CEnginePrimitiveHandle>::_M_insert_overflow -- STLport 4.6: moves the handles to larger storage and puts the new ones at the position
// Leaf: ?_M_insert_overflow@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@IAEXPAVCEnginePrimitiveHandle@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004413C0. Callees: __uninitialized_copy 0x004400C0 (two sites), __uninitialized_fill_n 0x0043F6C0, malloc 0x00BFEA0E, free 0x00BFEA14.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CEnginePrimitiveHandle.h"

template void std::vector<CEnginePrimitiveHandle>::_M_insert_overflow(CEnginePrimitiveHandle*, const CEnginePrimitiveHandle&, const std::__false_type&, unsigned int, bool);
