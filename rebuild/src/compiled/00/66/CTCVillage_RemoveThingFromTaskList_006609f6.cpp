// CTCVillage::RemoveThingFromTaskList<CVillageTaskSecuritySweep>(const CThing& thing, std::list<CCountedPointer<CVillageTaskSecuritySweep> >& tasks) const -- drop the thing from every task of the list that involves it, erasing each task that asks to be removed
// Leaf: ??$RemoveThingFromTaskList@VCVillageTaskSecuritySweep@@@CTCVillage@@ABEXABVCThing@@AAV?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006609F6, 118 bytes, private const member template, `ret 8`; `this` is never read; size TU with an ebp frame.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb. Works on CTCVillage::SecuritySweepTasks (retail +0x5C).
// Callees: CCountedPointer<CVillageTaskBase>'s converting copy from CCountedPointer<CVillageTaskSecuritySweep> 0x0065DB75, CCountedPointer<CVillageTaskBase>::ReleaseData
//   0x0065DA6B (its inline destructor), list<CCountedPointer<CVillageTaskSecuritySweep> >::erase(iterator) 0x006601BF; the task's virtuals IsThingInvolvedWithTask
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
#define FABLE_RETAIL_CVILLAGETASKSECURITYSWEEP
#include "engine/CVillageTaskSecuritySweep.h"
extern template std::list<CCountedPointer<CVillageTaskSecuritySweep> >::iterator std::list<CCountedPointer<CVillageTaskSecuritySweep> >::erase(std::list<CCountedPointer<CVillageTaskSecuritySweep> >::iterator);   // 0x006601BF, called out of line
#pragma optimize("s", on)
template void CTCVillage::RemoveThingFromTaskList<CVillageTaskSecuritySweep>(const CThing&, std::list<CCountedPointer<CVillageTaskSecuritySweep> >&) const;
