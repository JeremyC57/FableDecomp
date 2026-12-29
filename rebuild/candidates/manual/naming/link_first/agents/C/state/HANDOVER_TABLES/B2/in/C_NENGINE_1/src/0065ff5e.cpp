// CTCVillage::IsThingInTaskList<CVillageTaskTorch>(const CThing& thing, std::list<CCountedPointer<CVillageTaskTorch> >& tasks) const -- whether a task of the list involves the thing
// Leaf: ??$IsThingInTaskList@VCVillageTaskTorch@@@CTCVillage@@ABE_NABVCThing@@AAV?$list@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065FF5E, 48 bytes, private const member template, `ret 8`; `this` is never read; frame-pointer size TU.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb.
// Callee: std::find_if(first, last, CIsThingInvolvedWithTask) 0x0065F943; its result is compared with the end of the list.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_TASKLIST_MEMBERS
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_CALLED_PASS23   // find_if is the row 0x0065F943
#define FABLE_RETAIL_STLP_LIST
#include "engine/CTCVillage.h"
#include "engine/CIsThingInvolvedWithTask.h"
#define FABLE_RETAIL_CVILLAGETASKTORCH
#include "engine/CVillageTaskTorch.h"
#include "stlport/fable_algorithm.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template<class T> bool CTCVillage::IsThingInTaskList(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const
{
    return std::find_if(tasks.begin(), tasks.end(), CIsThingInvolvedWithTask(thing)) != tasks.end();
}
template bool CTCVillage::IsThingInTaskList<CVillageTaskTorch>(const CThing&, std::list<CCountedPointer<CVillageTaskTorch> >&) const;
