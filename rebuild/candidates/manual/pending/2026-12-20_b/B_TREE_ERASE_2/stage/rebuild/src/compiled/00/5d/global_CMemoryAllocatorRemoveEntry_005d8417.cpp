// std::_Rb_tree<unsigned long, pair<unsigned long const, long> >::erase(iterator) -- STLport 4.6: unlink one node, destroy and free it
// Leaf: ?erase@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBKJ@std@@U?$_Nonconst_traits@U?$pair@$$CBKJ@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005D8417, 47 bytes, compiled for size.
// Identity (best evidence, one source): landed 0x005D8561 binds exactly this name.
//   No PDB name set lists STLport instances. Was the stand-in ?CMemoryAllocator_RemoveEntry@MapEraseState@@QAEXK@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<unsigned long, std::pair<unsigned long const, long>, std::_Select1st<std::pair<unsigned long const, long> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, long> > >::erase(std::_Rb_tree_iterator<std::pair<unsigned long const, long>, std::_Nonconst_traits<std::pair<unsigned long const, long> > >);
