// std::_Rb_tree_base<pair<const unsigned long, NUISystem::CUIState>, allocator<...> >::_Rb_tree_base(const allocator&) -- STLport tree base
//   constructor: clear the header pointer, then allocate the 56-byte header node (the UI-state map's node: 16-byte link + key + CUIState)
// Leaf: ??0?$_Rb_tree_base@U?$pair@$$CBKVCUIState@NUISystem@@@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042AC52, 22 bytes, thiscall, `ret 4`, /Os (optimize("s")). Callee: malloc 0x00BFEA0E (allocate(1)).
// Identity: its one caller is the tree constructor 0x0042B72B (call at 0x0042B732), the _Rb_tree(const less&, const allocator&) of the
//   map<unsigned long, NUISystem::CUIState> (CComponent::States) whose spelling reloc_bindings binds there (witness 0x0042BF35, the landed
//   map ctor). STLport 4.6 _tree.h `_Rb_tree_base(const allocator_type&) : _M_header(allocator(), 0) { _M_header._M_data =
//   _M_header.allocate(1); }`; the shared stlport/fable_map.h body, explicitly instantiated. STL instance (no PDB name set holds it).
// PRIORITY def23 (DEF23, BRIEF_DEF23 scope 3, with 0x0042B72B): was the made-up `?Allocator_Alloc_56bytes@@YIPAPAXPAPAXPAXPBX@Z`
//   (__fastcall thiscall emulation over a raw void**); now the STLport spelling.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "rebuild_abi.h"
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIState.h"
template std::_Rb_tree_base<std::pair<const unsigned long, NUISystem::CUIState>, std::allocator<std::pair<const unsigned long, NUISystem::CUIState> > >::_Rb_tree_base(const std::allocator<std::pair<const unsigned long, NUISystem::CUIState> >&);
