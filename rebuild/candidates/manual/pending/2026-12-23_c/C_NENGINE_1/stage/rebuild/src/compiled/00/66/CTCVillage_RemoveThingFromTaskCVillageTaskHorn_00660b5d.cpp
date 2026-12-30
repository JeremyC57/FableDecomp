// CTCVillage::RemoveThingFromTask<CVillageTaskHorn>(CIntelligentPointer<CVillageTaskBase> task, const CThing& thing, std::list<CCountedPointer<CVillageTaskHorn> >& task_list) const -- takes the thing out of the task and erases the task from the list when it asks for that
// Leaf: ??$RemoveThingFromTask@VCVillageTaskHorn@@@CTCVillage@@ABEXV?$CIntelligentPointer@VCVillageTaskBase@@@@ABVCThing@@AAV?$list@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00660B5D, 123 bytes, private const member template, `ret 10h`; size TU.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb. Works on CTCVillage::HornTasks (retail +0x50).
// Callees: std::find_if(first, last, CIsTask) 0x0065FA0A, list<CCountedPointer<CVillageTaskHorn> >::erase(iterator) 0x00660141.
// Shape: the body stands once in engine/CTCVillage.h, for the six task lists.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // the destructor is { ReleaseData(); }: ReleaseData is what Fable.exe calls
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_REMOVE_TASK
#define FABLE_RETAIL_CTCVILLAGE_REMOVE_TASK_BODY
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CTCVillage.h"
#define FABLE_RETAIL_CVILLAGETASKHORN
#include "engine/CVillageTaskHorn.h"
#pragma optimize("s", on)
template void CTCVillage::RemoveThingFromTask<CVillageTaskHorn>(CIntelligentPointer<CVillageTaskBase>, const CThing&, std::list<CCountedPointer<CVillageTaskHorn> >&) const;
