// std::_Rb_tree<EHeroAbility, pair<const EHeroAbility, NUISystem::CComponent*>, ...>::_Rb_tree(const less&, const allocator&) -- STLport tree
//   constructor: the base constructor allocates the header (0x0057937C), then count 0 and the empty header (_M_empty_initialize: colour
//   red, parent 0, left = right = header)
// Leaf: ??0?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAE@ABU?$less@W4EHeroAbility@@@1@ABV?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005795EC, 42 bytes, thiscall, `ret 8`, /Os (optimize("s")). Callee: the base constructor 0x0057937C.
// Identity: its one caller is the map constructor 0x00579842 (map<EHeroAbility, NUISystem::CComponent*>). The shared stlport/fable_map.h constructor, explicitly instantiated
//   (precedent 0x0042B72B); at /Os VC7.1 keeps the base constructor a call, as retail. The PDBs are Dinkumware builds (no STLport
//   _Rb_tree(comp, alloc)): the spelling follows by template structure from the map's PDB spelling (R35-3).
// Port (agent DEF36, ruling R35-3): was the made-up ?Container_InitSmall2@ListNodeOwner_005795ec@@QAEPAU1@KK@Z over a row-local node model whose base call bound the made-up
//   ?ListNode_AllocateNode_005795ec@@YGXK@Z to 0x0057937C (table line deleted in this run).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/EHeroAbility.h"
namespace NUISystem { class CComponent; }
template std::_Rb_tree<EHeroAbility, std::pair<const EHeroAbility, NUISystem::CComponent*>, std::_Select1st<std::pair<const EHeroAbility, NUISystem::CComponent*> >, std::less<EHeroAbility>, std::allocator<std::pair<const EHeroAbility, NUISystem::CComponent*> > >::_Rb_tree(const std::less<EHeroAbility>&, const std::allocator<std::pair<const EHeroAbility, NUISystem::CComponent*> >&);
