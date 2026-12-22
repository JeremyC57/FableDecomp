// std::_Rb_tree<EObjectAugmentationType, pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> >::_M_copy(node, parent) -- STLport 4.6: clone a subtree under a new parent
// Leaf: ?_M_copy@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@3@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@2@PAU32@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E4B5E, 144 bytes, compiled for size.
// Identity (best evidence, one source): the operator= 0x004E4AEB of the same tree calls it; it calls the landed _M_create_node 0x004E4BEE of the same tree.
//   No PDB name set lists STLport instances. Was the stand-in ?Copy@CRetailTree_004e4bee@@QAEPAUnode@1@PAU21@0@Z.
// Flags: /Oa
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_TREE_MCOPY_BODY
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "fable_compiler.h"
#include "stlport/fable_map.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWEAPONDEF_WEAPONTRAILS
#define FABLE_RETAIL_CWEAPONTRAILGRAPHICSET_CLASS
#include "engine/CWeaponDef.h"
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
#pragma optimize("a", off)   // the catalog compiles this row with /Oa; the copy of _M_create_node equals 0x004E4BEE only without it
template std::_Rb_tree_node<std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> >* std::_Rb_tree<EObjectAugmentationType, std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet>, std::_Select1st<std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> >, std::less<EObjectAugmentationType>, std::allocator<std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> > >::_M_copy(std::_Rb_tree_node<std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> >*, std::_Rb_tree_node<std::pair<EObjectAugmentationType const, CWeaponTrailGraphicSet> >*);
