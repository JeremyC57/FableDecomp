// std::_Rb_tree<EHeroAbility, std::pair<EHeroAbility const, NUISystem::CComponent*>, ..>::erase(iterator) -- STLport 4.6 _tree.h: unlink one node and rebalance, free it, count it off
// Leaf: ?erase@?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057926B, compiled for size.
// Identity (best evidence): its landed callers (CTCInventoryAbilities::AssignAbility 0x005F0C5F, UnAssignAbility 0x005F11A9) erase with it from a map<EHeroAbility, NUISystem::CComponent*>.
//   No PDB name set lists STLport instances. Was the stand-in ?ListNode_RemoveByData@MapEraseState@@QAEXK@Z.
// The body is stlport/fable_map.h's; the explicit instantiation emits it as its own COMDAT.
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "stlport/fable_map.h"
#include "engine/EHeroAbility.h"
namespace NUISystem { class CComponent; }
// The size pragma follows the includes, as in the landed siblings: a template member takes the state at the end of the file.
#pragma optimize("s", on)
template void std::_Rb_tree<EHeroAbility, std::pair<EHeroAbility const, NUISystem::CComponent*>, std::_Select1st<std::pair<EHeroAbility const, NUISystem::CComponent*> >, std::less<EHeroAbility>, std::allocator<std::pair<EHeroAbility const, NUISystem::CComponent*> > >::erase(iterator);
