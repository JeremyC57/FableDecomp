// Leaf: ??0?$_STLP_alloc_proxy@PAKKV?$allocator@K@std@@@std@@QAE@ABV?$allocator@K@1@PAK@Z
// Flags: /O2 /Oy /W3
#include "stlport/fable_containers.h"

template std::_STLP_alloc_proxy<unsigned long*, unsigned long, std::allocator<unsigned long> >::
    _STLP_alloc_proxy(const std::allocator<unsigned long>&, unsigned long*);
