// Leaf: ??4?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@QAEAAV01@ABV01@@Z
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
template vector<CCard*>& vector<CCard*>::operator=(const vector<CCard*>&);
}
