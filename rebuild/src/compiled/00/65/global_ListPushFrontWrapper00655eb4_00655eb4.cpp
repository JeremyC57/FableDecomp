// public: void __thiscall std::list<class NPlayerGui::CDrawDamage::SDamageValue, class std::allocator<class NPlayerGui::CDrawDamage::SDamageValue>>::push_back(class NPlayerGui::CDrawDamage::SDamageValue const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00655EB4.
// Leaf: ?push_back@?$list@VSDamageValue@CDrawDamage@NPlayerGui@@V?$allocator@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@std@@QAEXABVSDamageValue@CDrawDamage@NPlayerGui@@@Z
#define FABLE_RETAIL_STLP_LIST
#include "engine/NPlayerGui_CDrawDamage.h"
#pragma optimize("s", on)
template void std::list<NPlayerGui::CDrawDamage::SDamageValue>::push_back(const NPlayerGui::CDrawDamage::SDamageValue&);
