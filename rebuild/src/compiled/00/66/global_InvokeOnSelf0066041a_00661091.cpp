// CTCVillage::ClearOutInvalidTasks<CVillageTaskPatrol>(std::list<CCountedPointer<CVillageTaskPatrol> >&) const -- remove the tasks of one list whose IsValid() is false
// Leaf: ??$ClearOutInvalidTasks@VCVillageTaskPatrol@@@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@@Z
// Retail: Fable.exe @ 0x00661091, 18 bytes, `ret 4`; the village in ecx is not used. The name is FableWin.pdb's. The only caller is
//   CTCVillage::ClearOutInvalidTasks() 0x0065BE32, which passes this list's member (+0x54); the callee is that list's remove_if 0x0066041A.
// Was the made-up `__stdcall` InvokeOnSelf_0066041a.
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

class CVillageTaskPatrol;
template void CTCVillage::ClearOutInvalidTasks<CVillageTaskPatrol>(std::list<CCountedPointer<CVillageTaskPatrol> >& tasks) const;
