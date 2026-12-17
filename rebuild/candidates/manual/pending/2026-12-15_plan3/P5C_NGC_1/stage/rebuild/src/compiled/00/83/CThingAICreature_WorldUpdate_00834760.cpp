// CThingAICreature::WorldUpdate() -- per-frame update of an AI creature: the optional combat stress test, the action, the creature-base update, the movement vector from the last position, then (alive) movement and animation by distance to the world's LOD centre, and the weapon trails.
// Leaf: ?WorldUpdate@CThingAICreature@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00834760, length 328 bytes (plain `ret`, no frame pointer); Ego_r.pdb 0x0053AE60 /
//   FableWin.pdb 0x01D72860 ?WorldUpdate@CThingAICreature@@UAE_NXZ.
// Port (agent BEH32, 2026-12-06): the row-local CThing / CThingPhysical / CThingCreatureBase / CThingAICreature / CCamera / CTCWeaponTrail
//   models replaced by the shared headers. Callees (PDB spellings, Ego_r + FableWin): CThing::GetPWorldSeed() const 0x004C7AE0 and
//   PeekThingSearchTools() const 0x004C7A60 (protected); (anonymous)::CombatStressTestDebug 0x00834530 (__fastcall);
//   CThingCreatureBase::UpdateAction 0x006643C0 (protected, ?UpdateAction@CThingCreatureBase@@IAEXXZ) and WorldUpdate 0x006666A0
//   (the qualified base call stays direct); CThingPhysical::PeekLastPos 0x006A4D10 / PeekPos 0x006A4D00; CThing::GetWorld 0x004C7AA0
//   (protected; HEAD bound it as the made-up ?GetCamera@CThingCreatureBase@@QBEPAVCCamera@@XZ) and CWorld slot 8 GetGameLODCentre
//   (+0x20, C3DVector by value); CThingAICreature::UpdateMovement 0x008326A0; CThingCreatureBase::UpdateAnimation 0x00665860;
//   CThing::GetTC expanded for TCI_WEAPON_TRAIL 76 (UsingComponents bit 76 = +0x28 bit 12; CVectorMap LowerBound 0x0040F020);
//   CTCWeaponTrail::UpdateWeaponTrails 0x0076EFA0.
// Data: the stress-test switch byte 0x013B86D5 is NGlobalConsole::GCombatStressTestDebug (Ego_d PUB32, one PDB; pinned
//   by this binder: it runs CombatStressTestDebug when set; PLAN5 C12, also the TRUTH X7 line).
// Layout (shared headers, retail offsets): UsingComponents +0x20, Components +0x44, Dead +0x91 bit 0, MovementVector +0x10C,
//   CurrentlyFrameUpdating +0x15C bit 0, UpdateMovementVectorThisFrame +0x15D bit 1.
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_WORLDUPDATE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_PEEKLASTPOS
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEANIMATION
#define FABLE_RETAIL_CTHINGCREATUREBASE_UPDATEACTION
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATEWEAPONTRAILS
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThing.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingCreatureDef.h"
#include "engine/CThingAICreature.h"
#include "engine/CWorld.h"
#include "engine/CTCWeaponTrail.h"

class CThingSearchTools;
namespace {
void __fastcall CombatStressTestDebug(CThingAICreature& creature, const CThingSearchTools& tools, unsigned long* seed);   // 0x00834530
}
namespace NGlobalConsole { extern bool GCombatStressTestDebug; }   // 0x013B86D5 (Ego_d)

bool CThingAICreature::WorldUpdate()
{
    if (NGlobalConsole::GCombatStressTestDebug)
        CombatStressTestDebug(*this, PeekThingSearchTools(), GetPWorldSeed());
    CurrentlyFrameUpdating = true;
    UpdateAction();
    CThingCreatureBase::WorldUpdate();
    if (UpdateMovementVectorThisFrame)
        MovementVector = PeekPos() - PeekLastPos();
    UpdateMovementVectorThisFrame = true;
    CWorld& world = GetWorld();
    const C3DVector& pos = PeekPos();
    float distance = (world.GetGameLODCentre() - pos).GetMagnitude();
    if (!IsDead()) {
        UpdateMovement(distance);
        UpdateAnimation(distance);
        CTCWeaponTrail* weapon_trail;
        if (GetTC(TCI_WEAPON_TRAIL, &weapon_trail))
            weapon_trail->UpdateWeaponTrails();
    }
    CurrentlyFrameUpdating = false;
    return false;
}
