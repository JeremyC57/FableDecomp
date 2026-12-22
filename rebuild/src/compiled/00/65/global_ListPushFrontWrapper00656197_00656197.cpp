// Leaf: ?push_back@?$list@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@Z
// Name fix (PB1, kit PB1_HDRHOME_2): self respelt from ?ListPushFrontWrapper_00656197@ListWrapper_00656197@@QAEXK@Z to the FableWin.pdb
//   spelling ?push_back@?$list@V?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@V?$allocator@V?$CCountedPointer@VCQuestInf
//   oElement@CDrawQuestInfo@NPlayerGui@@@@@std@@@std@@QAEXABV?$CCountedPointer@VCQuestInfoElement@CDrawQuestInfo@NPlayerGui@@@@@Z that the
//   landed caller(s) already bind (wrong binding: they bound a non-row pick-any copy). The row emits the body from the copy owner
//   0x0064A3ED's own declarations as the explicit instantiation of the member template; comdat_cmp IDENTICAL to 0x0064A3ED's copy, grade
//   RELOCATION_MATCH.
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CDRAWQUESTINFO_ADDELEMENT
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#include "engine/NPlayerGui_CDrawQuestInfo.h"
#include "engine/CQuestManager.h"
#pragma optimize("s",on)
#pragma optimize("y",off)
#pragma optimize("y",on)

// Explicit instantiation of the shared-header template body: emits the pick-any COMDAT retail 0x00656197 is.
template void std::list<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>, std::allocator<CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement> > >::push_back(const CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>&);