// Leaf: ??4?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEAAV01@ABV01@@Z
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal_STLHelpers.h"
template std::vector<CCompositeBlendDesc>& std::vector<CCompositeBlendDesc>::operator=(const std::vector<CCompositeBlendDesc>&);
