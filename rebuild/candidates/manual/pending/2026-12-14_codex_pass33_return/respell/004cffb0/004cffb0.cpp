// Leaf: ??1?$_Rb_tree_base@KV?$allocator@K@std@@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
// The original DebugCycleThroughSpeech Main owns a std::set<unsigned long>.
#pragma optimize("s",on)
#define FABLE_RETAIL_STLP_SET
#include "fable_compiler.h"
#include "stlport/fable_map.h"

template std::_Rb_tree_base<unsigned long, std::allocator<unsigned long> >::~_Rb_tree_base();
