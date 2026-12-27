// CTCVillage::ClearOutInvalidTasks<CVillageTaskHorn>(std::list<CCountedPointer<CVillageTaskHorn> >&) const -- remove the tasks of one list whose IsValid() is false
// Leaf: ??$ClearOutInvalidTasks@VCVillageTaskHorn@@@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@@Z
// Retail: Fable.exe @ 0x0066107F, 18 bytes, `ret 4`; the village in ecx is not used. The name is FableWin.pdb's. The only caller is
//   CTCVillage::ClearOutInvalidTasks() 0x0065BE32, which passes this list's member (+0x50); the callee is that list's remove_if 0x006603DD.
// Was the made-up `__stdcall` InvokeOnSelf_006603dd.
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

class CVillageTaskHorn;
template void CTCVillage::ClearOutInvalidTasks<CVillageTaskHorn>(std::list<CCountedPointer<CVillageTaskHorn> >& tasks) const;
