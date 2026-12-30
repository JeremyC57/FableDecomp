// std::_Rb_tree<ECombatCreatureType, pair<const ECombatCreatureType, long>, ..>::_M_erase(node) -- frees a node and everything below it
// Leaf: ?_M_erase@?$_Rb_tree@W4ECombatCreatureType@@U?$pair@$$CBW4ECombatCreatureType@@J@std@@U?$_Select1st@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@3@U?$less@W4ECombatCreatureType@@@3@V?$allocator@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@2@@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00450774, 45 bytes.
// Body: the shared template of stlport/fable_map.h, instantiated on the proven types.
#pragma optimize("s", on)
#include "stlport/fable_map.h"
enum ECombatCreatureType;
template void std::_Rb_tree<ECombatCreatureType, std::pair<ECombatCreatureType const, long>, std::_Select1st<std::pair<ECombatCreatureType const, long> >, std::less<ECombatCreatureType>, std::allocator<std::pair<ECombatCreatureType const, long> > >::_M_erase(std::_Rb_tree_node<std::pair<ECombatCreatureType const, long> > *);
