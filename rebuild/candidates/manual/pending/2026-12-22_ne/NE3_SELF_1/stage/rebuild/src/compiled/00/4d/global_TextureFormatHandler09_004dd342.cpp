// std::_Rb_tree<EObjectAugmentationType, std::pair<const EObjectAugmentationType, CWeaponTrailGraphicSet>, ...>::_Rb_tree(const less&, const allocator&) -- STLport 4.6 _tree.h constructor: the header node by the base constructor, node count 0, then _M_empty_initialize
// Leaf: ??0?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@3@@std@@QAE@ABU?$less@W4EObjectAugmentationType@@@1@ABV?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DD342, `ret 8`, size-optimised unit.
// Identity: called by map<EObjectAugmentationType, CWeaponTrailGraphicSet>::map() 0x004DF8CB, CWeaponDef's map of weapon trails (Ego_r.pdb).
// Form of the landed 0x004DD19A and 0x004518B7. Was a stand-in with a local node struct.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWEAPONDEF_WEAPONTRAILS
#define FABLE_RETAIL_CWEAPONTRAILGRAPHICSET_CLASS
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/EObjectAugmentationType.h"
#include "engine/CWeaponDef.h"
typedef std::pair<const EObjectAugmentationType, CWeaponTrailGraphicSet> TreeEntry;
typedef std::_Rb_tree<EObjectAugmentationType, TreeEntry, std::_Select1st<TreeEntry>, std::less<EObjectAugmentationType>, std::allocator<TreeEntry> > Tree;
template std::_Rb_tree<EObjectAugmentationType, TreeEntry, std::_Select1st<TreeEntry>, std::less<EObjectAugmentationType>, std::allocator<TreeEntry> >::_Rb_tree(const std::less<EObjectAugmentationType>&, const std::allocator<TreeEntry>&);
