// NCombatSequenceIsValidModules::IsMyHealthBelow30Percent(const CThingCreatureBase&, const CThingCreatureBase&) -- true when the creature's own health fraction is below 0.3
// Leaf: ?IsMyHealthBelow30Percent@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00905530, 24 bytes, __fastcall (creature in ecx, target in edx), `ret`.
// Identity: Ego_r.pdb + FableWin.pdb name sets ?IsMyHealthBelow30Percent@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z (Ego_r 0x0092c050, in the Ego_r order IsTargetBlocking / IsTargetHealthOver75Percent / IsMyHealthBelow30Percent /
//   .. / IsBalverineAbleToLunge / .. / IsToLoadRangedWeapon / IsAbleToSummon, the same order as retail 0x00905500..0x009059D0).
//   Referenced only by the landed CCombatSequenceBase::StatRegisterClass 0x008B08B0, which stores it into its module table.
// Callee: CThingPhysical::GetHealthPercentage() const 0x006A4E40 (landed); the constant 0.3f is the retail float at 0x01238170.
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
namespace NCombatSequenceIsValidModules {
bool __fastcall IsMyHealthBelow30Percent(const CThingCreatureBase& creature, const CThingCreatureBase& target);
}
bool __fastcall NCombatSequenceIsValidModules::IsMyHealthBelow30Percent(const CThingCreatureBase& creature, const CThingCreatureBase&)
{
    if (creature.GetHealthPercentage() < 0.3f)
        return true;
    return false;
}
