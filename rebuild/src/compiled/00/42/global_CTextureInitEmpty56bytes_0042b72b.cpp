// std::_Rb_tree<unsigned long, pair<const unsigned long, NUISystem::CUIState>, ...>::_Rb_tree(const less&, const allocator&) -- STLport tree
//   constructor of the UI-state map: the base constructor allocates the header (0x0042AC52), then count 0 and the empty header
//   (_M_empty_initialize: colour red, parent 0, left = right = header)
// Leaf: ??0?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAE@ABU?$less@K@1@ABV?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042B72B, 42 bytes, thiscall, `ret 8`, /Os (optimize("s")). Callee: the base constructor 0x0042AC52.
// Identity: reloc_bindings binds this spelling here (witness 0x0042BF35, the landed map<unsigned long, NUISystem::CUIState> constructor,
//   its one caller at 0x0042BF44). The shared stlport/fable_map.h constructor, explicitly instantiated; at /Os VC7.1 keeps the base
//   constructor a call, as retail. STL instance (no PDB name set holds it; DEF21 NAME_FIXES).
// PRIORITY def23 (DEF23, BRIEF_DEF23 scope 3, with 0x0042AC52): was the made-up `?CTexture_InitEmpty_56bytes@NodeInitOwner_0042b72b@@QAEPAU1@KK@Z`
//   over a row-local node model whose base call bound the made-up `?Allocator_Alloc_56bytes@@YGXK@Z` to 0x0042AC52.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIState.h"
template std::_Rb_tree<unsigned long, std::pair<const unsigned long, NUISystem::CUIState>, std::_Select1st<std::pair<const unsigned long, NUISystem::CUIState> >, std::less<unsigned long>, std::allocator<std::pair<const unsigned long, NUISystem::CUIState> > >::_Rb_tree(const std::less<unsigned long>&, const std::allocator<std::pair<const unsigned long, NUISystem::CUIState> >&);
