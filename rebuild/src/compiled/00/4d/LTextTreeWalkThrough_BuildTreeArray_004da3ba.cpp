// std::_Rb_tree<CDefString, pair<CDefString const, long> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@VCDefString@@U?$pair@$$CBVCDefString@@J@std@@U?$_Select1st@U?$pair@$$CBVCDefString@@J@std@@@3@V?$CCompareDefString@J@@V?$allocator@U?$pair@$$CBVCDefString@@J@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCDefString@@J@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DA3BA, 45 bytes, compiled for size.
// Identity (best evidence, one source): the landed clear() 0x004DBB20 calls it by this name with the root node; map<CDefString, long, CCompareDefString<long> > = CFireEffectCreationSet::ContainmentMap (Ego_r.pdb).
//   No PDB name set lists STLport instances. Was the stand-in ?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#include "engine/CFireEffectCreationSet.h"   // CCompareDefString<long> and the map
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<CDefString, std::pair<CDefString const, long>, std::_Select1st<std::pair<CDefString const, long> >, CCompareDefString<long>, std::allocator<std::pair<CDefString const, long> > >::_M_erase(std::_Rb_tree_node<std::pair<CDefString const, long> >*);
