// std::vector<CCompositeBlendDesc>::operator= -- STLport 4.6: copy the elements of x, reusing the storage when it is large enough
// Leaf: ??4?$vector@VCCompositeBlendDesc@@V?$allocator@VCCompositeBlendDesc@@@std@@@std@@QAEAAV01@ABV01@@Z
// Flags: /Gr
// Layout: vector3 pointer words; oracle element stride16; trivial destruction, separately bound copy helpers.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CEngineTextureDecal_STLHelpers.h"
template std::vector<CCompositeBlendDesc>& std::vector<CCompositeBlendDesc>::operator=(const std::vector<CCompositeBlendDesc>&);
