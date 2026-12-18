// NCombatSequenceIsValidModules::IsAbleToSummon(const CThingCreatureBase&, const CThingCreatureBase&) -- true when the creature has an AI-summon component that can still summon
// Leaf: ?IsAbleToSummon@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009059d0, 75 bytes, __fastcall (creature in ecx, target in edx), `ret`.
// Identity: Ego_r.pdb + FableWin.pdb name sets ?IsAbleToSummon@NCombatSequenceIsValidModules@@YI_NABVCThingCreatureBase@@0@Z (Ego_r 0x0092c260, in the Ego_r order IsTargetBlocking / IsTargetHealthOver75Percent / IsMyHealthBelow30Percent /
//   .. / IsBalverineAbleToLunge / .. / IsToLoadRangedWeapon / IsAbleToSummon, the same order as retail 0x00905500..0x009059D0).
//   Referenced only by the landed CCombatSequenceBase::StatRegisterClass 0x008B08B0, which stores it into its module table.
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x004365B0 (PeekTC's find, TCI_AI_SUMMON = 0xFA: presence bit 26 of +0x3C),
//   CTCAISummon::GetNumberCanSummon() const 0x007FDF60 (landed).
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
#define FABLE_RETAIL_CSUMMONDEF_VIRTUAL_MODEL
#include "engine/CTCAISummon.h"
namespace NCombatSequenceIsValidModules {
bool __fastcall IsAbleToSummon(const CThingCreatureBase& creature, const CThingCreatureBase& target);
}
bool __fastcall NCombatSequenceIsValidModules::IsAbleToSummon(const CThingCreatureBase& creature, const CThingCreatureBase&)
{
    const CTCAISummon* summon;
    if (creature.PeekTC(TCI_AI_SUMMON, &summon))
        return summon->GetNumberCanSummon() > 0;
    return false;
}
