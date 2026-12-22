// std::_List_base<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>>::~_List_base() -- STLport 4.6 list destructor: clear, then free the header node
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00442330. No caller in retail. 0x00443290 is its byte twin.
// Name: DESCRIPTIVE. The lower twin over the clear is ~_List_base and the higher one ~list, as in the landed pair 0x00743250 / 0x00743B10.
// Form: explicit instantiation of the shared template; clear is declared only, as retail calls it.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CCountedPointer.h"
template std::_List_base<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>, std::allocator<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> > >::~_List_base();
