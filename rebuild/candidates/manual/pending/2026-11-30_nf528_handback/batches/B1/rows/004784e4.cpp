// CAppearanceModifierScalingDef::Transfer(CPersistContext& context) -- persist the scaling def's three floats (Attractiveness, Scariness, Goodstrength)
// Leaf: ?Transfer@CAppearanceModifierScalingDef@@UAEXAAVCPersistContext@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004784E4, virtual thiscall `ret 4`; size-optimised def TU.
// Identity: vtable 0x01236434 slot 18 (rebuild/manifest/rtti-vtables.tsv; RTTI .?AVCAppearanceModifierScalingDef@@); Ego_r.pdb / FableWin.pdb
//   ?Transfer@CAppearanceModifierScalingDef@@UAEXAAVCPersistContext@@@Z. The new 0x00478512 object (??_GCAppearanceModifierScalingDef on
//   engine/CAppearanceModifierScalingDef.h) binds this spelling at slot 18 to 0x004784E4.
// Callees: CPersistContext::Transfer(float&) 0x00431061 (three calls, one per member).
// Layout: engine/CAppearanceModifierScalingDef.h (Ego_r.pdb members, retail offsets): Attractiveness +0x3C, Scariness +0x40, Goodstrength +0x44.
// Port (NF528, 2026-11-30): was the stand-in CAppearanceModifierScalingDef_Transfer on a row-local CVillagerInteractionsDef model (T3 nf324).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CAppearanceModifierScalingDef.h"
#include "engine/CPersistContext.h"
#pragma optimize("s", on)

void CAppearanceModifierScalingDef::Transfer(CPersistContext& context)
{
    context.Transfer(Attractiveness);
    context.Transfer(Scariness);
    context.Transfer(Goodstrength);
}
