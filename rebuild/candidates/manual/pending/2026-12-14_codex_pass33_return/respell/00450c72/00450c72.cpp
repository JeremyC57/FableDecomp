// Leaf: ??0?$vector@KV?$allocator@K@std@@@std@@QAE@ABV?$allocator@K@1@@Z
// Flags: /O2 /Oy /W3
// The Bandit quest constructs its empty KilledCreatures vector with a temporary allocator.
#include "stlport/fable_containers.h"

template std::vector<unsigned long>::vector(const std::allocator<unsigned long>&);
