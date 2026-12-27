// CTCVillage::ClearOutInvalidTasks<CVillageTaskTorch>(std::list<CCountedPointer<CVillageTaskTorch> >&) const -- remove the tasks of one list whose IsValid() is false
// Leaf: ??$ClearOutInvalidTasks@VCVillageTaskTorch@@@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@@Z
// Retail: Fable.exe @ 0x0066106D, 18 bytes, `ret 4`; the village in ecx is not used. The name is FableWin.pdb's. The only caller is
//   CTCVillage::ClearOutInvalidTasks() 0x0065BE32, which passes this list's member (+0x4C); the callee is that list's remove_if 0x006603A0.
// Was the made-up `__stdcall` InvokeOnSelf_006603a0.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS
#define FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS_BODY
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#include "engine/CTCVillage.h"

class CVillageTaskTorch;
template void CTCVillage::ClearOutInvalidTasks<CVillageTaskTorch>(std::list<CCountedPointer<CVillageTaskTorch> >& tasks) const;
