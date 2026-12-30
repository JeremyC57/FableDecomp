// Leaf: ?insert@?$list@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@2@U32@ABV?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655FB0.
// Form: as row 0x0065FD39 (the same template function), shared headers.
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#pragma optimize("s", on)
template std::_List_iterator<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>, std::_Nonconst_traits<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> > > std::list<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>, std::allocator<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> > >::insert(std::_List_iterator<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>, std::_Nonconst_traits<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> > >, CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> const &);
