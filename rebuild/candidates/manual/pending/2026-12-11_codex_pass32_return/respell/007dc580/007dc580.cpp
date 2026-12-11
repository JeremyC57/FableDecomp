// Leaf: ??$__uninitialized_fill_n@PAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@IV12@@std@@YIPAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@0@PAV10@IABV10@ABU__false_type@0@@Z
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
template vector<CCard*>* __fastcall __uninitialized_fill_n(vector<CCard*>*, unsigned int, const vector<CCard*>&, const __false_type&);
}
