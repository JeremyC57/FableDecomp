// NCombatSequenceIsValidModules::IsTargetBlocking(const CThingCreatureBase&, const CThingCreatureBase&) -- never valid: returns false
// Leaf: ?IsTargetBlocking@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00905500, 3 bytes, __fastcall (creature in ecx, target in edx), `ret`.
// Identity: Ego_r.pdb + FableWin.pdb name sets ?IsTargetBlocking@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z (Ego_r 0x0092c020, in the Ego_r order IsTargetBlocking / IsTargetHealthOver75Percent / IsMyHealthBelow30Percent /
//   .. / IsBalverineAbleToLunge / .. / IsToLoadRangedWeapon / IsAbleToSummon, the same order as retail 0x00905500..0x009059D0).
//   Referenced only by the landed CCombatSequenceBase::StatRegisterClass 0x008B08B0, which stores it into its module table.
// Shape: `xor al,al ; ret` (both arguments unused).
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
bool __fastcall IsTargetBlocking(const CThingCreatureBase& creature, const CThingCreatureBase& target);
}
bool __fastcall NCombatSequenceIsValidModules::IsTargetBlocking(const CThingCreatureBase&, const CThingCreatureBase&)
{
    return false;
}
