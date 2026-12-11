// Leaf: ??$__copy_backward@PAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@std@@PAV12@H@std@@YIPAV?$vector@PAVCCard@@V?$allocator@PAVCCard@@@std@@@0@PAV10@00ABUrandom_access_iterator_tag@0@PAH@Z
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
template vector<CCard*>* __fastcall __copy_backward(vector<CCard*>*, vector<CCard*>*, vector<CCard*>*, const random_access_iterator_tag&, int*);
}
