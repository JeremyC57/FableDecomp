// CTCVillage::RemoveThingFromTask<CVillageTaskPickCrops>(CIntelligentPointer<CVillageTaskBase> task, const CThing& thing, std::list<CCountedPointer<CVillageTaskPickCrops> >& task_list) const -- takes the thing out of the task and erases the task from the list when it asks for that
// Leaf: ??$RemoveThingFromTask@VCVillageTaskPickCrops@@@CTCVillage@@ABEXV?$CIntelligentPointer@VCVillageTaskBase@@@@ABVCThing@@AAV?$list@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00660C53, 123 bytes, private const member template, `ret 10h`; size TU.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb. Works on CTCVillage::CropTasks (retail +0x58).
// Callees: std::find_if(first, last, CIsTask) 0x0065FA5E, list<CCountedPointer<CVillageTaskPickCrops> >::erase(iterator) 0x00660195.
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
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS
#include "engine/CVillageTaskPickCrops.h"
#pragma optimize("s", on)
template void CTCVillage::RemoveThingFromTask<CVillageTaskPickCrops>(CIntelligentPointer<CVillageTaskBase>, const CThing&, std::list<CCountedPointer<CVillageTaskPickCrops> >&) const;
