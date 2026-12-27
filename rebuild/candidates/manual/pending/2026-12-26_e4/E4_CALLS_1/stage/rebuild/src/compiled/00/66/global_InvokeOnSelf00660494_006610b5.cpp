// CTCVillage::ClearOutInvalidTasks<CVillageTaskSecuritySweep>(std::list<CCountedPointer<CVillageTaskSecuritySweep> >&) const -- remove the tasks of one list whose IsValid() is false
// Leaf: ??$ClearOutInvalidTasks@VCVillageTaskSecuritySweep@@@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@@Z
// Retail: Fable.exe @ 0x006610B5, 18 bytes, `ret 4`; the village in ecx is not used. The name is FableWin.pdb's. The only caller is
//   CTCVillage::ClearOutInvalidTasks() 0x0065BE32, which passes this list's member (+0x5C); the callee is that list's remove_if 0x00660494.
// Was the made-up `__stdcall` InvokeOnSelf_00660494.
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

class CVillageTaskSecuritySweep;
template void CTCVillage::ClearOutInvalidTasks<CVillageTaskSecuritySweep>(std::list<CCountedPointer<CVillageTaskSecuritySweep> >& tasks) const;
