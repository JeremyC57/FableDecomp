// NCreatureMode::CModeJackOfBladesFloat::OnDeactivate() -- kill the two live emitters behind the intelligent pointers at +0x74 / +0x7c (CThing::Kill(true) unless already dead)
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D7730, 99 bytes (`ret`).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three calls per pointer), CThing::Kill(bool) @ 0x004C9B80.
// Layout: Ego_r.pdb CModeJackOfBladesFloat: Filter +0x68, PEmitter +0x74, PEmitter2 +0x7c; the CThing dead bit is +0x91
// bit 0 (as the landed CModeScreamerSuperAttack::OnDeactivate 0x008D79A0).
// Shape: two copies of `if (p.GetPItem() && !p.GetPItem()->m_dead) p.GetPItem()->Kill(true);` (`this` kept in edi, the
// member address in esi).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/008d7730 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?OnDeactivate@CModeJackOfBladesFloat@NCreatureMode@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_MODE_JACK_OF_BLADES_FLOAT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/NCreatureMode_CModeJackOfBladesFloat.h"

void NCreatureMode::CModeJackOfBladesFloat::OnDeactivate()
{
    if (IS_THING_ALIVE(PEmitter))
        PEmitter->Kill(true);
    if (IS_THING_ALIVE(PEmitter2))
        PEmitter2->Kill(true);
}
