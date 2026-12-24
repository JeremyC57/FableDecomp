// Rewrites this->p through a cdecl helper (cleaned with `pop ecx`) and returns this.
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAEAAU01@XZ
// __fastcall this=ecx, no args.
// Body: the shared STLport template, explicit instantiation (form of the landed row 0x00429CEA of the same function)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIState.h"
template std::_Rb_tree_iterator<std::pair<unsigned long const, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<unsigned long const, NUISystem::CUIState> > > & std::_Rb_tree_iterator<std::pair<unsigned long const, NUISystem::CUIState>, std::_Nonconst_traits<std::pair<unsigned long const, NUISystem::CUIState> > >::operator++();
