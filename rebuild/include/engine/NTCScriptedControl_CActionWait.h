#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONWAIT_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONWAIT_H
#include "engine/CTCScriptedControl.h"
#include "engine/CScriptThing.h"
namespace NTCScriptedControl {
class CActionWait : public CTCScriptedControl::CActionBase {
public:
    CActionWait(long frames) : NoFramesToWait(frames), UpdateCounter(0) { }
    virtual void Update();
    virtual CCharString GetActionName() const;
private:
    long NoFramesToWait;
    long UpdateCounter;
};
}
FABLE_STATIC_ASSERT(sizeof(NTCScriptedControl::CActionWait) == 20);
#endif
