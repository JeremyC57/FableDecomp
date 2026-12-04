#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONSTOPSCRIPTING_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONSTOPSCRIPTING_H
#include "engine/CTCScriptedControl.h"
// Both original complete CActionStopScripting records have no extra fields.
namespace NTCScriptedControl {
class CActionStopScripting : public CTCScriptedControl::CActionBase {
public:
    virtual void Update();
    virtual CCharString GetActionName() const;
};
}
FABLE_STATIC_ASSERT(sizeof(NTCScriptedControl::CActionStopScripting) == 0x0C);
#endif
