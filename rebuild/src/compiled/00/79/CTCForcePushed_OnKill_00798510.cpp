// CTCForcePushed::OnKill() -- when the pushed thing is alive and of type 1, unregister this component from it
// Leaf: OnKill
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00798510, length 34 bytes (vtable 0x0126C09C slot 14, the CTCBase
// "OnKill" slot).
// Callees: CThingAICreature::SuspendAI(bool, CTCBase*) @ 0x00833A10 (labelled "SetSuspendAnimation").
// Layout: CTCBase (engine/CTCBase.h) ParentThing +4; the thing's type byte +0x10 and dead bit (bit 0 of +0x91, the
// landed IS_THING_DEAD 0x00836BE0).
// Shape: ParentThing loaded straight into ecx and null-tested; the dead-bit test materialises the 1 once
// (`mov al,1 ; test al,dl`) and reuses it for `cmp byte ptr [ecx+10h],al` -- the bit test is written `& 1` over the
// byte and the type compared with the literal 1; `push 0 ; push 0`: the component argument is a null pointer here.
class CThingAICreature { public:
    void SuspendAI(bool suspend, void* suspender);   // 0x00833A10 (Ego_r.pdb CThingAICreature::SuspendAI)
};
// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block: the opt-in defines below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCForcePushed stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

#include "engine/CThing.h"

class CTCForcePushed : public CTCBase { public:
    void OnKill();
};

void CTCForcePushed::OnKill()
{
    CThing* thing = ParentThing;
    if (thing && !thing->IsDead() && thing->GetType() == 1)
        ((CThingAICreature*)thing)->SuspendAI(false, 0);
}