// std::set<long>::set() -- STLport default constructor: a head node of 0x14 bytes from malloc (colour, parent, left, right, one long), its colour and parent cleared, left and right linked to itself, size 0
// Leaf: ??0?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005157F0, 54 bytes.
#define FABLE_RETAIL_STLP_SET
#include "stlport/fable_map.h"
template std::set<long>::set();
