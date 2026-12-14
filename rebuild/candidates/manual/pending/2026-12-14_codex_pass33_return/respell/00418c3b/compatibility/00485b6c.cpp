// Flags: /Gr
// Leaf: ?_M_insert_overflow@?$vector@EV?$allocator@E@std@@@std@@IAEXPAEABEABU__true_type@2@I_N@Z
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#define FABLE_RETAIL_STLP_BYTE_GROWTH_PASS33
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace std {template void vector<unsigned char>::_M_insert_overflow(iterator,const unsigned char&,const __true_type&,size_type,bool);}
