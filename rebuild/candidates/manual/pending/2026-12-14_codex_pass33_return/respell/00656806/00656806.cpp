// Leaf: ?push_back@?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@QAEXABQAVCDrawBase@NPlayerGui@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
namespace NPlayerGui { class CDrawBase; }

template void std::vector<NPlayerGui::CDrawBase*>::push_back(NPlayerGui::CDrawBase* const&);
