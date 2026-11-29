// 009b4a20 std::vector<unsigned short>::push_back
// Flags: default
// Leaf: ?push_back@?$vector@GV?$allocator@G@std@@@std@@QAEXABG@Z
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
template void std::vector<unsigned short>::push_back(const unsigned short&);
