// NCombatSequenceIsValidModules::IsBalverineAbleToLunge(const CThingCreatureBase&, const CThingCreatureBase&) -- true when the balverine may lunge this frame and the target is not knocked down
// Leaf: ?IsBalverineAbleToLunge@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009055e0, 31 bytes, __fastcall (creature in ecx, target in edx), `ret`.
// Identity: Ego_r.pdb + FableWin.pdb name sets ?IsBalverineAbleToLunge@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z (Ego_r 0x0092c110, in the Ego_r order IsTargetBlocking / IsTargetHealthOver75Percent / IsMyHealthBelow30Percent /
//   .. / IsBalverineAbleToLunge / .. / IsToLoadRangedWeapon / IsAbleToSummon, the same order as retail 0x00905500..0x009059D0).
//   Referenced only by the landed CCombatSequenceBase::StatRegisterClass 0x008B08B0, which stores it into its module table.
// Callees: NBalverineCombat::CanLungeThisFrame(const CThingCreatureBase&) 0x00905550 and NCreatureMode::IsKnockedDown(const CThing&)
//   0x0085F010 (both landed, __fastcall, Ego_r.pdb spellings).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTH_PERCENTAGE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#include "fable_string.h"
#include "engine/CThingCreatureBase.h"
namespace NBalverineCombat { bool __fastcall CanLungeThisFrame(const CThingCreatureBase& creature); }
namespace NCreatureMode { bool __fastcall IsKnockedDown(const CThing& thing); }
namespace NCombatSequenceIsValidModules {
bool __fastcall IsBalverineAbleToLunge(const CThingCreatureBase& creature, const CThingCreatureBase& target);
}
bool __fastcall NCombatSequenceIsValidModules::IsBalverineAbleToLunge(const CThingCreatureBase& creature, const CThingCreatureBase& target)
{
    if (NBalverineCombat::CanLungeThisFrame(creature) && !NCreatureMode::IsKnockedDown(target))
        return true;
    return false;
}
