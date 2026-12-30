# hdr_edit.py: the kit's edits of CTCVillage.h on a given text (HEAD's, or the text of a kit that lands before)
import sys
def village(t):
    def rep(a,z):
        nonlocal t;assert t.count(a)==1,(t.count(a),a);t=t.replace(a,z)
    rep('''    void CalculateSecuritySweepTasks();                      // 0x00659800''','''#ifdef FABLE_RETAIL_CTCVILLAGE_TASKLIST_MEMBERS
    // Opt-in (rows 0x0065FF5E 0x0065FF8E 0x00660787 0x00660894 0x0066090A 0x00660980 0x006609F6 0x00660A6C): Ego_r.pdb / FableWin.pdb private const
    // member templates. Declarations only.
    template<class T> bool IsThingInTaskList(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const;
    template<class T> bool IsTaskTaken(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const;
    template<class T> void RemoveThingFromTaskList(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const;
#endif
    void CalculateSecuritySweepTasks();                      // 0x00659800''')
    rep('''#ifdef FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS_BODY
// Nested''','''#ifdef FABLE_RETAIL_CTCVILLAGE_REMOVE_TASK_BODY
// Nested opt-in (needs _REMOVE_TASK, FABLE_RETAIL_STLP_LIST and FABLE_RETAIL_STLP_FIND_IF_INPUT): the body of the member template, for the rows of the
// six task lists.
#include "engine/CIsTask.h"
#include "stlport/fable_algorithm.h"
template<class T> void CTCVillage::RemoveThingFromTask(CIntelligentPointer<CVillageTaskBase> task, const CThing& thing, std::list<CCountedPointer<T> >& task_list) const
{
    if (task->IsThingInvolvedWithTask(thing)) {
        bool remove_task;
        task->RemoveThingFromTask(thing, remove_task);
        if (remove_task) {
            typename std::list<CCountedPointer<T> >::iterator task_it = std::find_if(task_list.begin(), task_list.end(), CIsTask(*task.Get()));
            task_list.erase(task_it);
        }
    }
}
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_REMOVETHINGFROMTASKLIST_BODY
// Nested opt-in (needs _TASKLIST_MEMBERS and FABLE_RETAIL_STLP_LIST): the body of the member template, for the rows of the six task lists. The
// converted task is a named object of its own block and the loop steps with a second iterator, as the frame of 0x00660787 shows.
#include "engine/CVillageTaskBase.h"
template<class T> void CTCVillage::RemoveThingFromTaskList(const CThing& thing, std::list<CCountedPointer<T> >& tasks) const
{
    typename std::list<CCountedPointer<T> >::iterator it = tasks.begin();
    typename std::list<CCountedPointer<T> >::iterator end = tasks.end();
    typename std::list<CCountedPointer<T> >::iterator next = it;
    while (it != end) {
        ++next;
        bool involved;
        {
            CCountedPointer<CVillageTaskBase> task(*it);
            involved = task->IsThingInvolvedWithTask(thing);
        }
        if (involved) {
            bool remove_task;
            (*it)->RemoveThingFromTask(thing, remove_task);
            if (remove_task) tasks.erase(it);
        }
        it = next;
    }
}
#endif
#ifdef FABLE_RETAIL_CTCVILLAGE_CLEAROUTINVALIDTASKS_BODY
// Nested''')
    return t
if __name__=='__main__':open(sys.argv[2],'w').write(village(open(sys.argv[1]).read()))
