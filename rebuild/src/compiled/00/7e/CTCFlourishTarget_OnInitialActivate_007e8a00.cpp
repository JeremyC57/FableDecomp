// CTCFlourishTarget::OnInitialActivate() -- when the parent thing is of type 1, register this component with it
// Leaf: OnInitialActivate
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E8A00, length 20 bytes (vtable 0x0123EF34 slot 6, the CTCBase
// "OnInitialActivate" slot; its twin 0x007E8A20 in slot 2 unregisters).
// Callees: CThingAICreature::SuspendAI(bool, CTCBase*) @ 0x00833A10 (labelled "SetSuspendAnimation").
// Layout: CTCBase (engine/CTCBase.h) ParentThing +4; the thing's type byte at +0x10 (1 = the player creature, as the
// landed CThing_Retail models of the script interface).
// Shape: `this` copied to eax first (`mov eax,ecx`) so ecx can hold the thing; `cmp byte ptr [ecx+10h],1 ; jne`;
// `push eax ; push 1` and a plain call (a void call with a test before it: no tail jump since retail keeps `call ; ret`).
class CThingAICreature { public:
    void SuspendAI(bool suspend, void* suspender);   // 0x00833A10 (Ego_r.pdb CThingAICreature::SuspendAI)
};
// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block: the opt-in defines below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCFlourishTarget stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

#include "engine/CThing.h"

class CTCFlourishTarget : public CTCBase { public:
    void OnInitialActivate();
};

void CTCFlourishTarget::OnInitialActivate()
{
    if (ParentThing->GetType() == 1)
        ((CThingAICreature*)ParentThing)->SuspendAI(true, this);
}