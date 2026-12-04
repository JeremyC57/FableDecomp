#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONPICKUPGENERICBOX_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONPICKUPGENERICBOX_H
#include "engine/CTCScriptedControl.h"
#include "engine/CScriptThing.h"

namespace NTCScriptedControl {
class CActionPickUpGenericBox : public CTCScriptedControl::CActionBase {
public:
    CActionPickUpGenericBox(CThing& box);
    virtual void Update();
    virtual CCharString GetActionName() const;
private:
    CScriptThing PBox;
    long ActionID;
    bool ActionPluggedIn;
};
}
FABLE_STATIC_ASSERT(sizeof(NTCScriptedControl::CActionPickUpGenericBox) == 0x20);
#endif
