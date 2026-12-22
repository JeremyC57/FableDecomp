// std::_Rb_tree<unsigned long, pair<unsigned long const, unsigned long> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@KU?$pair@$$CBKK@std@@U?$_Select1st@U?$pair@$$CBKK@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKK@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042FE07, 45 bytes, compiled for size.
// Identity (best evidence, one source): landed 0x004317D0, 0x005541E0, 0x009CDA70, 0x00A8B990 and 0x00ACA0C0 bind exactly this name.
//   No PDB name set lists STLport instances. Was the stand-in ?BuildTreeArray@Tree@@QAEXPAUNode@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<unsigned long, std::pair<unsigned long const, unsigned long>, std::_Select1st<std::pair<unsigned long const, unsigned long> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, unsigned long> > >::_M_erase(std::_Rb_tree_node<std::pair<unsigned long const, unsigned long> >*);
