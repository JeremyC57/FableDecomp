// std::_Rb_tree<unsigned long, std::pair<const unsigned long, NUISystem::CUIState>, ...>::find(const unsigned long&) -- STLport find over the out-of-line _M_find 0x0042A82B
// Leaf: ?find@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042B402.
// Identity: callee 0x0042A82B is landed _M_find of _Rb_tree<unsigned long, pair<const unsigned long, NUISystem::CUIState>>; callers are the landed non-const CChangingStateComponent::GetState / GetCurrentState.
// Was modelled as a stdcall forwarder (CRegion::SetMiniMapRegionExitTextOffsetX): find passes its this on in ecx untouched.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIState.h"
typedef std::pair<const unsigned long, NUISystem::CUIState> CStateEntry;
typedef std::_Rb_tree<unsigned long, CStateEntry, std::_Select1st<CStateEntry>, std::less<unsigned long>, std::allocator<CStateEntry> > CStateTree;
template CStateTree::iterator CStateTree::find(const unsigned long&);
