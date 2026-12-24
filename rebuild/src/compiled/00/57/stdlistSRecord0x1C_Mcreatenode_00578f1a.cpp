// protected: struct std::_List_node<class CSliderAnimator> * __thiscall std::list<class CSliderAnimator, class std::allocator<class CSliderAnimator>>::_M_create_node(class CSliderAnimator const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00578F1A.
// Leaf: ?_M_create_node@?$list@VCSliderAnimator@@V?$allocator@VCSliderAnimator@@@std@@@std@@IAEPAU?$_List_node@VCSliderAnimator@@@2@ABVCSliderAnimator@@@Z
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CSliderAnimator.h"
#pragma optimize("s",on)
template std::_List_node<CSliderAnimator> * std::list<CSliderAnimator, std::allocator<CSliderAnimator> >::_M_create_node(CSliderAnimator const &);
