// std::_Rb_tree<EOpinionAttitudeType, pair<const EOpinionAttitudeType, bool>, ..>::_M_erase(node) -- frees a node and everything below it
// Leaf: ?_M_erase@?$_Rb_tree@W4EOpinionAttitudeType@@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@3@U?$less@W4EOpinionAttitudeType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EOpinionAttitudeType@@_N@std@@@2@@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0045087C, 45 bytes.
// Body: the shared template of stlport/fable_map.h, instantiated on the proven types.
#include "stlport/fable_map.h"
#include "engine/EOpinionAttitudeType.h"
#pragma optimize("s",on)
template void std::_Rb_tree<EOpinionAttitudeType, std::pair<EOpinionAttitudeType const, bool>, std::_Select1st<std::pair<EOpinionAttitudeType const, bool> >, std::less<EOpinionAttitudeType>, std::allocator<std::pair<EOpinionAttitudeType const, bool> > >::_M_erase(std::_Rb_tree_node<std::pair<EOpinionAttitudeType const, bool> > *);
