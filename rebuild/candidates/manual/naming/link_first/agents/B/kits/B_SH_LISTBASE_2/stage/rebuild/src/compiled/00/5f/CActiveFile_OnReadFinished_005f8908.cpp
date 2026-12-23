// std::_List_base<EHeroAbility, std::allocator<EHeroAbility> >::~_List_base() -- clear (out of line 0x005F8197), then free the sentinel node
// Leaf: ??1?$_List_base@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F8908, 23 bytes, thiscall; size TU
// Identity: the landed caller 0x005F1B10 binds this name.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/EHeroAbility.h"
#include "stlport/fable_containers.h"
template std::_List_base<EHeroAbility, std::allocator<EHeroAbility> >::~_List_base();
