// std::vector::push_back(value) -- Append an element, growing the buffer when full.
// Leaf: ?push_back@?$vector@VCEngineTextureDecal@@V?$allocator@VCEngineTextureDecal@@@std@@@std@@QAEXABVCEngineTextureDecal@@@Z
// Model: the shared engine/CEngineTextureDecal.h and the STLport model of stlport/fable_containers.h.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CEngineTextureDecal.h"
template void std::vector<CEngineTextureDecal>::push_back(const CEngineTextureDecal&);
