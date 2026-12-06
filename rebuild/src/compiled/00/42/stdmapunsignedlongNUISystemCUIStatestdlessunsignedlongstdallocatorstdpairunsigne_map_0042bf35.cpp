// std::map<unsigned long, NUISystem::CUIState>::map() -- STLport 4.6 _map.h no-argument constructor (FABLE_RETAIL_STLP_MAP):
//   `_M_t(_Compare(), allocator_type())`, the two empty temporaries passed to the out-of-line _Rb_tree(comp, alloc) 0x0042B72B.
// Leaf: ??0?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0042BF35, 25 bytes (size TU).
// Name fix (agent DEF21, 2026-12-06; landing def20_cp recipe, the /Os map<unsigned long, CUIState> owner family of 0x0042A1B6): the landed CManager::Action
//   0x0041E6D3 (call at 0x00420DCE) binds this STLport spelling here (reloc_bindings).
//   The junk stand-in spelling is replaced by stlport/fable_map.h + the shared engine/NUISystem_CUIState.h, explicit instantiation
//   (precedent NF202, 0x00579D97). STL instance names are in no PDB name set: descriptive-by-library (the repo STLport header spelling).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP
#include "engine/NUISystem_CUIState.h"
#include "stlport/fable_map.h"
template std::map<unsigned long, NUISystem::CUIState>::map();
