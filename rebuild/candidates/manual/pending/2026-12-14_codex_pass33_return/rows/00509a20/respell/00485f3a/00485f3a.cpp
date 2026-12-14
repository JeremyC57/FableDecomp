// Flags: /Gr
// Leaf: ?_M_fill_insert@?$vector@EV?$allocator@E@std@@@std@@QAEXPAEIABE@Z
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
#define FABLE_RETAIL_STLP_BYTE_GROWTH_PASS33
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_TRIVIAL_BACKWARD_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace std {template void vector<unsigned char>::_M_fill_insert(iterator,unsigned int,const unsigned char&);}
