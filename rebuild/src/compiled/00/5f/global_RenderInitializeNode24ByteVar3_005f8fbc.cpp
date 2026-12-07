// std::_Rb_tree<CTCInventoryAbilities::EUISpellCategory, pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>, ...>::_Rb_tree(const less&, const allocator&) -- STLport tree
//   constructor: the base constructor allocates the header (0x005F895F), then count 0 and the empty header (_M_empty_initialize: colour
//   red, parent 0, left = right = header)
// Leaf: ??0?$_Rb_tree@W4EUISpellCategory@CTCInventoryAbilities@@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@U?$less@W4EUISpellCategory@CTCInventoryAbilities@@@4@V?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@4@@std@@QAE@ABU?$less@W4EUISpellCategory@CTCInventoryAbilities@@@1@ABV?$allocator@U?$pair@$$CBW4EUISpellCategory@CTCInventoryAbilities@@PAVCComponent@NUISystem@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F8FBC, 42 bytes, thiscall, `ret 8`, /Os (optimize("s")). Callee: the base constructor 0x005F895F.
// Identity: its one caller is the map constructor 0x005F9452 (map<CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>). The shared stlport/fable_map.h constructor, explicitly instantiated
//   (precedent 0x0042B72B); at /Os VC7.1 keeps the base constructor a call, as retail. The PDBs are Dinkumware builds (no STLport
//   _Rb_tree(comp, alloc)): the spelling follows by template structure from the map's PDB spelling (R35-3).
// Port (agent DEF36, ruling R35-3): was the made-up ?Render_InitializeNode_24Byte_Var3@ListNodeOwner_005f8fbc@@QAEPAU1@KK@Z over a row-local node model whose base call bound the made-up
//   ?ListNode_AllocateNode_005f8fbc@@YGXK@Z to 0x005F895F (table line deleted in this run).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAGIC
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/CTCInventoryAbilities.h"
template std::_Rb_tree<CTCInventoryAbilities::EUISpellCategory, std::pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*>, std::_Select1st<std::pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*> >, std::less<CTCInventoryAbilities::EUISpellCategory>, std::allocator<std::pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*> > >::_Rb_tree(const std::less<CTCInventoryAbilities::EUISpellCategory>&, const std::allocator<std::pair<const CTCInventoryAbilities::EUISpellCategory, NUISystem::CComponent*> >&);
