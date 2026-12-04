#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONWAITFORTHINGTOFINISHPERFORMINGTASKS_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONWAITFORTHINGTOFINISHPERFORMINGTASKS_H
#include "engine/CTCScriptedControl.h"
#include "engine/CScriptThing.h"
namespace NTCScriptedControl {
class CActionWaitForThingToFinishPerformingTasks : public CTCScriptedControl::CActionBase {
public:
    CActionWaitForThingToFinishPerformingTasks(CThing& target) : PTargetThing(target.GetScriptThing()) { }
    virtual void Update();
    virtual CCharString GetActionName() const;
private:
    CScriptThing PTargetThing;
};
}
FABLE_STATIC_ASSERT(sizeof(NTCScriptedControl::CActionWaitForThingToFinishPerformingTasks) == 24);
#endif
