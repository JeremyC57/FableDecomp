// NCreatureMode::CModeBriarRoseTeleportIntangible::FrameUpdate() -- base update, then count the intangibility timer down and at zero start the "concentrate into" action on a live target
// Leaf: ?FrameUpdate@CModeBriarRoseTeleportIntangible@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E8940, 137 bytes (+ int3 padding), `ret`; vtable 0x0128026C slot 3.
// Callees: CModeBase::FrameUpdate @ 0x0073AC50 (qualified), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times),
//   CCreatureAction_BriarRoseConcentrateInto(CThingCreatureBase&, CThingCreatureBase&, bool) @ 0x008E8BB0 (landed; retail sizeof
//   0x11d, byte-packed: Imposter +0x114, PTarget +0x115), CThingCreatureBase::SetCurrentAction @ 0x006644F0,
//   ~CBaseIntelligentPointer @ 0x00A01C10, ~CCombatActionBase @ 0x0062E900.
// Name: FableWin.pdb `?FrameUpdate@CModeBriarRoseTeleportIntangible@NCreatureMode@@UAEXXZ` (slot 3).
// Layout: Ego_r.pdb CModeBriarRoseTeleportIntangible: CModeStandBase 0x68, Filter +0x68, Timer +0x74, PTarget +0x78.
// Shape: the landed sibling CModeBriarRoseTeleportInvulnerable::FrameUpdate @ 0x008E8830: the action temporary sits in the
//   `&&` chain of the if, so VC7.1 keeps a construction flag (zeroed in the frame at entry, live in bl) and destroys the
//   temporary only when it was built: the generated action dtor runs the PTarget pointer dtor then ~CCombatActionBase.
//   Nothing follows, so the SetCurrentAction result is dropped. Only the intelligent-pointer classes are byte-packed (the
//   action keeps its 4-byte alignment, so the temporary sits at frame +4 after the flag dword, as retail).
// Class (account C, 2026-12-25): the shared headers in place of the local copies of the creature, the smart pointer, the two actions and the mode. Timer is a `long` in the PDBs; the shared header has it unsigned, so the comparison is written on a long.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_BRIARROSECONCENTRATEINTO
#define FABLE_RETAIL_CCREATUREACTION_BRIARROSECONCENTRATEINTO_CONSTRUCTORS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_BriarRoseConcentrateInto.h"
#include "engine/NCreatureMode_CModeBriarRoseTeleportIntangible.h"
void NCreatureMode::CModeBriarRoseTeleportIntangible::FrameUpdate()
{
    CModeBase::FrameUpdate();
    if (static_cast<long>(--Timer) <= 0) {
        CThingCreatureBase& owner = static_cast<CThingCreatureBase&>(ParentThing);
        if (PTarget.Get() != 0 && !PTarget->IsDead() &&
            owner.SetCurrentAction(CCreatureAction_BriarRoseConcentrateInto(owner, *PTarget, false)))
            return;
    }
}
