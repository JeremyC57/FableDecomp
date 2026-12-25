// std::vector<CEngineTextureDecal>::push_back(const CEngineTextureDecal&) -- append an element, growing the buffer when it is full
// Leaf: ?push_back@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@QAEXABVCEngineTextureDecal@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070B350.
// Callees: the copy constructor of std::vector<CCompositeBlendDesc> 0x005BB346, _M_insert_overflow 0x0070B240.
// Model: the shared headers; the element type is engine/CEngineTextureDecal.h.
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal.h"

extern template std::vector<CCompositeBlendDesc>::vector(const std::vector<CCompositeBlendDesc>&);   // 0x005BB346
extern template void std::vector<CEngineTextureDecal>::_M_insert_overflow(CEngineTextureDecal*, const CEngineTextureDecal&, const std::__false_type&, unsigned int, bool);   // 0x0070B240
template void std::vector<CEngineTextureDecal>::push_back(const CEngineTextureDecal&);
