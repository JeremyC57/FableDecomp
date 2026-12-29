// CTCVillage::RemoveThingFromTask<CVillageTaskHorn> -- remove a participating thing and erase the task when requested.
// Leaf: ??$RemoveThingFromTask@VCVillageTaskHorn@@@CTCVillage@@ABEXV?$CIntelligentPointer@VCVillageTaskBase@@@@ABVCThing@@AAV?$list@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@@Z
// Retail: 0x00660b5d, 123 bytes, thiscall.
// Flags: none
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_REMOVE_TASK
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_LIST
#include "engine/CTCVillage.h"
#include "engine/CIsTask.h"
#define FABLE_RETAIL_CVILLAGETASKHORN
#include "engine/CVillageTaskHorn.h"
#include "stlport/fable_algorithm.h"
#pragma optimize("s", on)   // after the includes: their inline functions are compiled in the mode of the place where they stand, for speed as in Fable.exe
template<class T>
void CTCVillage::RemoveThingFromTask(CIntelligentPointer<CVillageTaskBase> task, const CThing& thing, std::list<CCountedPointer<T> >& task_list) const
{
    if (task->IsThingInvolvedWithTask(thing)) {
        bool remove_task;
        task->RemoveThingFromTask(thing,remove_task);
        if (remove_task) {
            typename std::list<CCountedPointer<T> >::iterator task_it = std::find_if(task_list.begin(),task_list.end(),CIsTask(*task.Get()));
            task_list.erase(task_it);
        }
    }
}
template void CTCVillage::RemoveThingFromTask<CVillageTaskHorn>(CIntelligentPointer<CVillageTaskBase>,const CThing&,std::list<CCountedPointer<CVillageTaskHorn> >&) const;
