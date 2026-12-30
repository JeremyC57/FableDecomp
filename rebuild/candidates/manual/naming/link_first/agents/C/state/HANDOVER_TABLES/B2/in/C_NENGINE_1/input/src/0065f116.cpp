// CIsHornTaskWithThisHorn::operator()(CCountedPointer<CVillageTaskHorn> task) const -- whether the task is the one of the horn that the functor holds
// Leaf: ??RCIsHornTaskWithThisHorn@@QBE_NV?$CCountedPointer@VCVillageTaskHorn@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0065F116, 42 bytes, `ret 8`; size TU.
// Name: Ego_r.pdb, Ego_d.pdb and FableWin.pdb. Called by std::__find_if 0x0065F96D of CTCVillage::UpdateHornTasks.
// Expression: FableWin.exe 0x0217EB79 (GetHorn of the task, then Get of the functor's pointer, compared).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 on both horn pointers, CCountedPointer<CVillageTaskHorn>::ReleaseData 0x0065D5A0 (the inline
//   destructor of the by-value task, after the comparison).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA   // ReleaseData in sight: with a bare declaration VC7.1 reads the task before the first call
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CVILLAGETASKHORN
#define FABLE_RETAIL_CISHORNTASKWITHTHISHORN_CALL_OUTOFLINE
#define FABLE_RETAIL_HORN_TASKS   // CVillageTaskHorn::GetHorn in the class
#include "engine/CThing.h"
#include "engine/CIsHornTaskWithThisHorn.h"
#pragma optimize("s", on)
bool CIsHornTaskWithThisHorn::operator()(CCountedPointer<CVillageTaskHorn> task) const
{
    return task->GetHorn() == PHorn.Get();
}
