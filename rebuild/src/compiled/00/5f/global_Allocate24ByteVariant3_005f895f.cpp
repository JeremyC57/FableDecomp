// std::_Rb_tree_base<pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>, allocator<...> >::_Rb_tree_base(const allocator&) -- STLport tree base
//   constructor: clear the header pointer, then allocate the 24-byte header node (16-byte link + key + CComponent*)
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F895F, 22 bytes, thiscall, `ret 4`, /Os (optimize("s")). Callee: malloc 0x00BFEA0E (allocate(1)).
// Identity: its one caller is the tree constructor 0x005F8FBC, the _Rb_tree(const less&, const allocator&) under map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*> (CategoriesLists); STLport 4.6
//   _tree.h `_Rb_tree_base(const allocator_type&) : _M_header(allocator(), 0) { _M_header._M_data = _M_header.allocate(1); }`; the shared
//   stlport/fable_map.h body, explicitly instantiated (precedent 0x0042AC52). The PDBs are Dinkumware builds (no _Rb_tree_base): the spelling
//   follows by template structure from the map's PDB spelling (R35-3).
// Port (agent DEF36, ruling R35-3): was the made-up free function ?Allocate_24Byte_Variant3@@YIPAPAXPAPAXPAX1@Z over a raw void**.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/CTCInventoryAbilities.h"
template std::_Rb_tree_base<std::pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>, std::allocator<std::pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*> > >::_Rb_tree_base(const std::allocator<std::pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*> >&);
