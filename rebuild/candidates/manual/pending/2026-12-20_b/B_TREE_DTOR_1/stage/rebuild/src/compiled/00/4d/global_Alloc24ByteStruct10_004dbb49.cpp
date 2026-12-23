// std::_Rb_tree_base<pair<CDefString const, long>, allocator<..> >::_Rb_tree_base(const allocator&) -- STLport 4.6: allocate the 0x18-byte header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBVCDefString@@J@std@@V?$allocator@U?$pair@$$CBVCDefString@@J@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBVCDefString@@J@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBB49, 22 bytes, compiled for size.
// Identity: called by the tree constructor 0x004DD446 only; `and [esi],0 ; push 18h ; call malloc ; mov [esi],eax`. Was the free function
//   Alloc_24ByteStruct_10.
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#include "engine/CFireEffectCreationSet.h"
#pragma optimize("s", on)
template std::_Rb_tree_base<std::pair<CDefString const, long>, std::allocator<std::pair<CDefString const, long> > >::_Rb_tree_base(const std::allocator<std::pair<CDefString const, long> >&);
