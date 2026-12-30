// Leaf: ?push_back@?$list@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEXABU?$pair@JJ@2@@Z

#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif
#pragma optimize("s", on)
extern template std::list<std::pair<long, long> >::iterator std::list<std::pair<long, long> >::insert(std::list<std::pair<long, long> >::iterator, const std::pair<long, long>&);   // 0x0053CA7B
template void std::list<std::pair<long, long> >::push_back(const std::pair<long, long>&);
