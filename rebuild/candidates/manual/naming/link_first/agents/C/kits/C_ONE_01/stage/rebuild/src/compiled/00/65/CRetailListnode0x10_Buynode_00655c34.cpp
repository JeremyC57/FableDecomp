// Leaf: ?_M_create_node@?$list@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@IAEPAU?$_List_node@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@2@ABV?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@Z
// protected: struct std::_List_node<class CCountedPointer<class NPlayerGui::CDrawQuestInfo::CQuestInfoElement>> * __thiscall std::list<class CCountedPointer<class NPlayerGui::CDrawQuestInfo::CQuestInfoElement>, class std::allocator<class CCountedPointer<class NPlayerGui::CDrawQuestInfo::CQuestInfoElement>>>::_M_create_node(class CCountedPointer<class NPlayerGui::CDrawQuestInfo::CQuestInfoElement> const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00655C34.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s",on)
template std::_List_node<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> > * std::list<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>, std::allocator<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> > >::_M_create_node(CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> const &);
