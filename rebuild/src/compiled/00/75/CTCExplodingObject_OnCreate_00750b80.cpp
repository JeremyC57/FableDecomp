// CTCExplodingObject::OnCreate() -- when the object explodes on creature proximity, ask its thing to be updated every frame
// Leaf: OnCreate
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00750B80, length 18 bytes (vtable slot 4, OnCreate; the manifest's vfunc_4).
// Callees: CThing::SetForceFrameUpdate(bool) @ 0x004C7C60 (sets bit 3 of the thing's flag byte at +0x92).
// Layout: PDB CTCExplodingObject (48 bytes) over CTCBase (engine/CTCBase.h): MaxDamage +0xc, Radius +0x10,
// FireDamage +0x14, CountdownTimer +0x18, TriggeredOnCreatureProximity +0x1c, TriggerRadius +0x20, PDef +0x24,
// PProximityParticle +0x28.
// Shape: a bool member test (`mov al,[ecx+1Ch] ; test al,al ; je`) guarding a call on ParentThing with `true`; a
// void call that is not the last statement of a two-way body keeps `call ; ret` (no tail jump with an argument push).
// NF483 class port (2026-11-28, route B / R482-1): the base is the shared CTCBase (its engine header under the landed define
// block: the opt-in defines below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp), replacing this row's stand-in `CTCBase`; CTCExplodingObject stays the row's local
// retail-offset model, now derived from it, so its override is virtual (the Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#include "engine/CThing.h"

class CTCExplodingObject : public CTCBase { public:
    float MaxDamage;                               // +0x0c
    float Radius;                                  // +0x10
    long  FireDamage;                              // +0x14
    long  CountdownTimer;                          // +0x18
    bool  TriggeredOnCreatureProximity;            // +0x1c
    float TriggerRadius;                           // +0x20
    void OnCreate();
};

void CTCExplodingObject::OnCreate()
{
    if (TriggeredOnCreatureProximity)
        ParentThing->SetForceFrameUpdate(true);
}