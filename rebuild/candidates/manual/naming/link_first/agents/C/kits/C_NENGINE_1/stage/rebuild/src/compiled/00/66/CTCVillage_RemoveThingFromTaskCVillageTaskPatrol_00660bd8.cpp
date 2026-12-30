// CTCVillage::RemoveThingFromTask<CVillageTaskPatrol>(CIntelligentPointer<CVillageTaskBase> task, const CThing& thing, std::list<CCountedPointer<CVillageTaskPatrol> >& task_list) const -- takes the thing out of the task and erases the task from the list when it asks for that
// Leaf: ??$RemoveThingFromTask@VCVillageTaskPatrol@@@CTCVillage@@ABEXV?$CIntelligentPointer@VCVillageTaskBase@@@@ABVCThing@@AAV?$list@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00660BD8, 123 bytes, private const member template, `ret 10h`; size TU.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb. Works on CTCVillage::PatrolTasks (retail +0x54).
// Callees: std::find_if(first, last, CIsTask) 0x0065FA34, list<CCountedPointer<CVillageTaskPatrol> >::erase(iterator) 0x0066016B.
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
#define FABLE_RETAIL_CVILLAGETASKPATROL
#include "engine/CVillageTaskPatrol.h"
#pragma optimize("s", on)
template void CTCVillage::RemoveThingFromTask<CVillageTaskPatrol>(CIntelligentPointer<CVillageTaskBase>, const CThing&, std::list<CCountedPointer<CVillageTaskPatrol> >&) const;
