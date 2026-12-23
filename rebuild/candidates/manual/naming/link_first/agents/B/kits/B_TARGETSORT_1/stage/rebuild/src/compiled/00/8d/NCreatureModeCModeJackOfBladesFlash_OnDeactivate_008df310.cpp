// NCreatureMode::CModeJackOfBladesFlash::OnDeactivate() -- kill the live emitter (+0x88) and spotlight (+0x90), put out the flames, resume a suspended creature animation, clear Active
// Leaf: ?OnDeactivate@CModeJackOfBladesFlash@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DF310, 134 bytes (`ret`).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CThing::Kill(bool) @ 0x004C9B80,
// CModeJackOfBladesFlash::ExtinguishFlames @ 0x008DCB60, CThingAICreature::SuspendAI @ 0x00833A10.
// Layout: Ego_r.pdb CModeJackOfBladesFlash (offsets equal retail): Timer +0x68, BurnCounter +0x6c, Filter +0x70,
// PCreature +0x7c, PTarget +0x80, PEmitter +0x88, PSpotLight +0x90; CModeBase::Active +0x18.
// Shape: the two kill blocks, then the out-of-line ExtinguishFlames, then SuspendAI(false, 0) on the creature
// when bit 0 of its type flags (+0x6c) is set; Active cleared last.
// Naming (NF135, 2026-11-20; q6453 family): ExtinguishFlames (0x008DCB60) is private in both PDBs (Ego_r.pdb 0x0081E350 / FableWin.pdb 0x0284B620
//   ?ExtinguishFlames@CModeJackOfBladesFlash@NCreatureMode@@AAEXXZ): its declaration in the row-local class moved under `private:` (access only,
//   in place), so the call binds the AAE spelling the owner row 0x008DCB60 now defines (was ...@NCreatureMode@@QAEXXZ). Nothing else changed.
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
#define FABLE_RETAIL_CMODEJACKOFBLADESFLASH_UNIT
#define FABLE_RETAIL_JACK_FLASH_FRAME_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/NCreatureMode_CModeJackOfBladesFlash.h"
#include "engine/ThingAlive.h"
void NCreatureMode::CModeJackOfBladesFlash::OnDeactivate()
{
    if (IS_THING_ALIVE(PEmitter))
        PEmitter->Kill(true);
    if (IS_THING_ALIVE(PSpotLight))
        PSpotLight->Kill(true);
    ExtinguishFlames();
    if (PCreature->GetTypeFlags() & 1)
        static_cast<CThingAICreature*>(PCreature)->SuspendAI(false, 0);
    Active = false;
}
