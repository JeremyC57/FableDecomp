// std::vector<CEngineTextureDecal>::push_back(const CEngineTextureDecal& x) -- STLport 4.6: append an element, growing the block when it is full
// Leaf: ?push_back@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@QAEXABVCEngineTextureDecal@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070B350, `ret 4`.
// Callees: vector<CCompositeBlendDesc>::vector(const vector&) 0x005BB346 (the element's implicit copy constructor), _M_insert_overflow 0x0070B240.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal.h"
template void std::vector<CEngineTextureDecal>::push_back(const CEngineTextureDecal&);
