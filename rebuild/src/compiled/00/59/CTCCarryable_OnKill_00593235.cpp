// std::_Rb_tree<long, pair<const long, NUISystem::CComponent*>, ...>::clear() -- STLport 4.6 clear of the map<long, NUISystem::CComponent*> tree: when it holds nodes, release them all (_M_erase from the root), relink the header to itself with no root and zero the count
// Leaf: ?clear@?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00593235, 41 bytes, thiscall plain `ret`, /Os.
// Identity: the table already binds this spelling here (rebuild/oracles/reloc_bindings.tsv, witness 0x005F4C8F
//   CTCInventoryAbilities::GetExpressionsListUIComponent, FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE); the landed CTCInventory::CloseInventory
//   0x00589D30 calls the same body (stlport/fable_map.h). Its one callee is 0x00592BCE, the same tree's _M_erase (STLport _tree.h clear()).
// Name: STLport 4.6.2 `_Rb_tree::clear` (`_tree.h`), in no PDB name set (std:: names are not carved): descriptive_names line. Was the
//   made-up free ?OnKill@@YIXPAUAutoTinyOwnedList@@@Z (catalog "CTCCarryable::OnKill", propagated), whose callee was the made-up
//   ?AutoTinyFreeListAllocation_00592bce@@YGXPAX@Z.
// Callees: std::_Rb_tree<long, pair<const long, NUISystem::CComponent*>, ...>::_M_erase 0x00592BCE (declared only:
//   FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY, so the TU calls the owner row's COMDAT).
// Model: the shared stlport/fable_map.h tree and its STLport clear body; the TU is /Os as retail.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#include "stlport/fable_map.h"
namespace NUISystem { class CComponent; }
template void std::_Rb_tree<long, std::pair<const long, NUISystem::CComponent*>,
                            std::_Select1st<std::pair<const long, NUISystem::CComponent*> >, std::less<long>,
                            std::allocator<std::pair<const long, NUISystem::CComponent*> > >::clear();
