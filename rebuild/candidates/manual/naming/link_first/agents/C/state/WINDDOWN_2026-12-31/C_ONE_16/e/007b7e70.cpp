// std::list<pair<long, float> >::~list() -- STLport 4.6: free every node and the head node
// Leaf: ??1?$list@U?$pair@JM@std@@V?$allocator@U?$pair@JM@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B7E70, 100 bytes.
// Callee: free 0x00BFEA14.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST
#include "stlport/fable_containers.h"
template std::list<std::pair<long, float>, std::allocator<std::pair<long, float> > >::~list();
