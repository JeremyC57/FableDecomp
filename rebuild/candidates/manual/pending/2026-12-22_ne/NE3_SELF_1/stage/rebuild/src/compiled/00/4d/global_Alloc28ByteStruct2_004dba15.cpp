// std::_Rb_tree_base<std::pair<const EObjectAugmentationType, CWeaponTrailGraphicSet>, ...>::_Rb_tree_base(const allocator&) -- STLport 4.6 _tree.h constructor: allocate the header node
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DBA15, size-optimised unit.
// Identity: the base constructor that the tree constructor 0x004DD342 calls; its node size fits the pair.
// Form of the landed 0x0045106F. Was a stand-in named after the node size.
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
template std::_Rb_tree_base<TreeEntry, std::allocator<TreeEntry> >::_Rb_tree_base(const std::allocator<TreeEntry>&);
