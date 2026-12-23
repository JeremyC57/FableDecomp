// std::_List_base<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>>::clear() -- STLport 4.6 list clear: frees every node, then links the header node to itself
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00441140. Callers: ~CDrawQuestInfo 0x00443D70 and the destructor twins 0x00442330, 0x00443290.
// Form: explicit instantiation of the shared template on the real element type.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR
#include "engine/NPlayerGui_CDrawBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CCountedPointer.h"
template void std::_List_base<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>, std::allocator<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> > >::clear();
