#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONPERFORMEXPRESSION_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONPERFORMEXPRESSION_H
#include "engine/CTCScriptedControl.h"
#include "engine/CScriptThing.h"
namespace NTCScriptedControl {
class CActionPerformExpression : public CTCScriptedControl::CActionBase {
public:
    CActionPerformExpression(CThing*, const CCharString&, long, long);
    virtual void Update();
    virtual CCharString GetActionName() const;
private:
    CScriptThing PTargetThing;
    bool Performed;
    CCharString Expression;
    long ExtraData1;
    long ExtraData2;
};
}
FABLE_STATIC_ASSERT(sizeof(NTCScriptedControl::CActionPerformExpression) == 40);
#endif
