// Leaf: ??0?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAE@ABU?$less@K@1@ABV?$allocator@K@1@@Z
// Flags: /O2 /Oy /W3
// The original DebugCycleThroughSpeech Main owns a std::set<unsigned long>.
#define FABLE_RETAIL_STLP_SET
#include "fable_compiler.h"
#include "stlport/fable_map.h"

template std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator<unsigned long> >::_Rb_tree(const std::less<unsigned long>&, const std::allocator<unsigned long>&);
