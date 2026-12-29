// std::vector<CBlurredAttitudesDef>::_M_clear() -- STLport 4.6: destroys every element, then frees the block.
// Leaf: ?_M_clear@?$vector@VCBlurredAttitudesDef@@V?$allocator@VCBlurredAttitudesDef@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0067B7E0, 50 bytes, thiscall, plain `ret`. Element: 0x48 bytes, destructor in slot 0. Callee: free 0x00BFEA14.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_BLURRED_ATTITUDES_PASS29
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBlurredAttitudesDef.h"
template void std::vector<CBlurredAttitudesDef>::_M_clear();
