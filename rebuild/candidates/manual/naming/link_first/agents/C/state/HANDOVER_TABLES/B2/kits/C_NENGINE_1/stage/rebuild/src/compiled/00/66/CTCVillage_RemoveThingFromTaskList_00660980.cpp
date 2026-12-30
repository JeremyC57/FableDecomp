// CTCVillage::RemoveThingFromTaskList<CVillageTaskPickCrops>(const CThing& thing, std::list<CCountedPointer<CVillageTaskPickCrops> >& tasks) const -- drop the thing from every task of the list that involves it, erasing each task that asks to be removed
// Leaf: ??$RemoveThingFromTaskList@VCVillageTaskPickCrops@@@CTCVillage@@ABEXABVCThing@@AAV?$list@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00660980, 118 bytes, private const member template, `ret 8`; `this` is never read; size TU with an ebp frame.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb. Works on CTCVillage::CropTasks (retail +0x58).
// Callees: CCountedPointer<CVillageTaskBase>'s converting copy from CCountedPointer<CVillageTaskPickCrops> 0x0065DB5C, CCountedPointer<CVillageTaskBase>::ReleaseData
//   0x0065DA6B (its inline destructor), list<CCountedPointer<CVillageTaskPickCrops> >::erase(iterator) 0x00660195; the task's virtuals IsThingInvolvedWithTask
//   (slot 5, +0x14) and RemoveThingFromTask (slot 6, +0x18).
// Shape: the body stands once in engine/CTCVillage.h, for the six task lists.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TASKLIST_MEMBERS
#define FABLE_RETAIL_CTCVILLAGE_REMOVETHINGFROMTASKLIST_BODY
#define FABLE_RETAIL_STLP_LIST
#include "engine/CTCVillage.h"
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS
#include "engine/CVillageTaskPickCrops.h"
extern template std::list<CCountedPointer<CVillageTaskPickCrops> >::iterator std::list<CCountedPointer<CVillageTaskPickCrops> >::erase(std::list<CCountedPointer<CVillageTaskPickCrops> >::iterator);   // 0x00660195, called out of line
#pragma optimize("s", on)
template void CTCVillage::RemoveThingFromTaskList<CVillageTaskPickCrops>(const CThing&, std::list<CCountedPointer<CVillageTaskPickCrops> >&) const;
