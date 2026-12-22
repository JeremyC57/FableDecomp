// std::_Rb_tree<EObjectAugmentationType, pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> >::clear() -- STLport 4.6: erase every node from the root and reset the header
// Leaf: ?clear@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB9EC, 41 bytes, compiled for size.
// Identity (best evidence, one source): landed 0x004E9156 binds exactly this name.
//   No PDB name set lists STLport instances. Was the stand-in ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWEAPONDEF_WEAPONTRAILS
#define FABLE_RETAIL_CWEAPONTRAILGRAPHICSET_CLASS
#include "engine/CWeaponDef.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet>, std::_Select1st<std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> >, std::less<EObjectAugmentationType>, std::allocator<std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> > >::clear();
