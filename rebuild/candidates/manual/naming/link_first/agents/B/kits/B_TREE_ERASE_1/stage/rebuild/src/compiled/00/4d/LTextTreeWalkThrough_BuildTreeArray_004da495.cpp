// std::_Rb_tree<EQuakeStrength, pair<EQuakeStrength const, float> >::_M_erase(node) -- STLport 4.6: erase a subtree without rebalancing (recurse right, destroy and free the node, go left)
// Leaf: ?_M_erase@?$_Rb_tree@W4EQuakeStrength@@U?$pair@$$CBW4EQuakeStrength@@M@std@@U?$_Select1st@U?$pair@$$CBW4EQuakeStrength@@M@std@@@3@U?$less@W4EQuakeStrength@@@3@V?$allocator@U?$pair@$$CBW4EQuakeStrength@@M@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EQuakeStrength@@M@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DA495, 45 bytes, compiled for size.
// Identity (best evidence, one source): the landed clear() 0x004DBC87 calls it by this name with the root node; CRumbleDef::QuakeIntensities (Ego_r.pdb).
//   No PDB name set lists STLport instances. Was the stand-in ?BuildTreeArray@@YIXPAUAutoTinyTreeWalker@@UAutoTinyTreeNodeArgument@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#include "engine/NCreatureActionEvents.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<EQuakeStrength, std::pair<EQuakeStrength const, float>, std::_Select1st<std::pair<EQuakeStrength const, float> >, std::less<EQuakeStrength>, std::allocator<std::pair<EQuakeStrength const, float> > >::_M_erase(std::_Rb_tree_node<std::pair<EQuakeStrength const, float> >*);
