// STLport list<NPlayerGui::CDrawDamage::SDamageValue>::erase
// Leaf: ?erase@?$list@VSDamageValue@CDrawDamage@NPlayerGui@@V?$allocator@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@std@@QAE?AU?$_List_iterator@VSDamageValue@CDrawDamage@NPlayerGui@@U?$_Nonconst_traits@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@2@U32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655125.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NPlayerGui_CDrawDamage.h"
template std::list<NPlayerGui::CDrawDamage::SDamageValue >::iterator std::list<NPlayerGui::CDrawDamage::SDamageValue >::erase(std::list<NPlayerGui::CDrawDamage::SDamageValue >::iterator);
