// NCreatureMode::CModeScreamerSuperAttack::OnDeactivate() -- the CModeStandBase deactivation (0x00861D00), the animation resumed on a player creature (type byte +0x10 == 1: SuspendAI(false, this) @ 0x00833A10), then the live target behind the intelligent pointer at +0x7c killed (CThing::Kill(true) @ 0x004C9B80)
// Leaf: ?OnDeactivate@CModeScreamerSuperAttack@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D79A0, length 73 bytes.
// Callees: CModeStandBase::OnDeactivate @ 0x00861D00, CThingAICreature::SuspendAI @ 0x00833A10, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three calls), CThing::Kill @ 0x004C9B80. Vtable slot 6 of CModeScreamerSuperAttack. Shape: `this` in esi, advanced to the pointer member (+0x7c) once `this` is dead, the dead bit +0x91 tested, `ret`.
// Shared headers now: the row had its own models of the class, CModeBase, CThing and the pointer.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/NCreatureMode_CModeScreamerSuperAttack.h"
#include "engine/ThingAlive.h"
void NCreatureMode::CModeScreamerSuperAttack::OnDeactivate()
{
    CModeStandBase::OnDeactivate();
    if (GetParentThing().GetType() == 1)
        static_cast<CThingAICreature&>(GetParentThing()).SuspendAI(false, this);
    if (IS_THING_ALIVE(PLightningBeamParticleEmitter))
        PLightningBeamParticleEmitter->Kill(true);
}
