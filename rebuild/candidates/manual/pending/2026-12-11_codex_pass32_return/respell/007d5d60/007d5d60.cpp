// Leaf: ?_M_insert_overflow@?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@IAEXPAPAVCCard@@ABQAV3@ABU__true_type@2@I_N@Z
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
template void vector<CCard*>::_M_insert_overflow(CCard**, CCard* const&, const __true_type&, unsigned int, bool);
}
