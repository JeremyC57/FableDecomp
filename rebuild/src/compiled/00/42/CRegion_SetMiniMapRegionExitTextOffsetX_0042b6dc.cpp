// std::map<unsigned long, NUISystem::CUIState>::find(const unsigned long& key) -- STLport 4.6 _map.h: the tree's find, expanded over the out-of-line _M_find 0x0042A82B
// Leaf: ?find@?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042B6DC; size-optimised TU.
// Name: NUISystem::CManager::Action 0x0041E6D3 binds this address with it. The callee 0x0042A82B is the landed _M_find of the same tree.
// Was modelled as a stdcall forwarder (CRegion::SetMiniMapRegionExitTextOffsetX): find passes its this on in ecx untouched.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIState.h"

template std::map<unsigned long, NUISystem::CUIState>::iterator std::map<unsigned long, NUISystem::CUIState>::find(const unsigned long&);
