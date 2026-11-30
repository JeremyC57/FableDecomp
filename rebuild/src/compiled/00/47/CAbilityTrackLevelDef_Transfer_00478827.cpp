// CAbilityTrackLevelDef::Transfer(CPersistContext&) -- the def's virtual transfer: ExperienceCost, AbilityUnlocked, Description in order
// Leaf: ?Transfer@CAbilityTrackLevelDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00478827, slot 18 of the CAbilityTrackLevelDef vtable 0x01236504 (engine/CAbilityTrackLevelDef.h;
//   Ego_r.pdb + FableWin.pdb ?Transfer@CAbilityTrackLevelDef@@UAEXAAVCPersistContext@@@Z). Callees: CPersistContext::Transfer<long> 0x00431102
//   (twice) and CPersistContext::Transfer<EHeroAbility> 0x00452E01, the header template's out-of-line instances.
// Name (NF531, 2026-11-30, NF530-3 I1): was ?CAbilityTrackLevelDef_Transfer@@YIXPAVCVillagerInteractionsDef@@PAXPAVCPersistContext@@@Z on a
//   row-local CVillagerInteractionsDef model; now the header member under the landed includers' opt-in set (0x00478AE5 / 0x00478823).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS
#include "engine/CAbilityTrackLevelDef.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistContext.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
void CAbilityTrackLevelDef::Transfer(CPersistContext& context)
{
    context.Transfer(ExperienceCost);
    context.Transfer(AbilityUnlocked);
    context.Transfer(Description);
}
