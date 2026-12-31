// std::vector<CCompositeBlendDesc>::operator=(const vector&) -- STLport 4.6: a new block when the capacity is too small, else assign over the live elements and copy the rest
// Leaf: ??4?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEAAV01@ABV01@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CADE0, 547 bytes.
// Callees: __uninitialized_copy 0x005BAF28, __copy_ptrs 0x006CAB60, malloc 0x00BFEA0E, free 0x00BFEA14.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CCompositeBlendDesc.h"
extern template CCompositeBlendDesc* __fastcall std::__uninitialized_copy<const CCompositeBlendDesc*, CCompositeBlendDesc*>(const CCompositeBlendDesc*, const CCompositeBlendDesc*, CCompositeBlendDesc*, const std::__false_type&);   // 0x005BAF28, called
template std::vector<CCompositeBlendDesc>& std::vector<CCompositeBlendDesc>::operator=(const std::vector<CCompositeBlendDesc>&);
