// Leaf: ?push_back@?$vector@V?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@V?$allocator@V?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@@2@@std@@QAEXABV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@2@@Z
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR_C
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"

class CCard;
namespace std {
template void vector<vector<CCard*> >::push_back(const vector<CCard*>&);
}
