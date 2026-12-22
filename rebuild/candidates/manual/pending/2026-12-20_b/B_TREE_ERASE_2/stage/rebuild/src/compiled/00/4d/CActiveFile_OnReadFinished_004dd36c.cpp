// std::_Rb_tree<EObjectAugmentationType, pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> >::~_Rb_tree() -- STLport 4.6: clear the tree and free the header node
// Leaf: ??1?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DD36C, 23 bytes, compiled for size.
// Identity (best evidence, one source): calls this tree's clear() 0x004DB9EC; ~CWeaponDef 0x004E3D4A calls it on member WeaponTrails +0x84 (Ego_r.pdb).
//   No PDB name set lists STLport instances. Was the stand-in ?OnReadFinished_7@@YIXPAUCActiveFile@@@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWEAPONDEF_WEAPONTRAILS
#define FABLE_RETAIL_CWEAPONTRAILGRAPHICSET_CLASS
#include "engine/CWeaponDef.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet>, std::_Select1st<std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> >, std::less<EObjectAugmentationType>, std::allocator<std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> > >::~_Rb_tree();
