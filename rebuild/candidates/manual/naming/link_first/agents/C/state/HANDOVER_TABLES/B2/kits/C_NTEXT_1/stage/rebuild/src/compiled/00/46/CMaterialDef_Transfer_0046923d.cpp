// CMaterialDef::Transfer(CPersistContext& context) -- every member in the order of the class
// Leaf: ?Transfer@CMaterialDef@@UAEXAAVCPersistContext@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0046923D, 151 bytes.
// Slot 18 of the class table 0x012336DC. TransferVector<long> 0x00466A47, TransferMap<CBlendedParticleEffectSet, long> 0x004692D4.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CMATERIALDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CPersistContext.h"
#include "engine/CMaterialDef.h"
#pragma optimize("s", on)

void CMaterialDef::Transfer(CPersistContext& context)
{
    context.Transfer(FirstHitSound);
    context.Transfer(LastHitSound);
    context.Transfer(OnHitRumbleLevel);
    context.Transfer(OnHitRumbleFalloff);
    context.Transfer(DeflectAllHits);
    context.Transfer(IsDiggable);
    context.TransferVector(SlideFootParticleEffect);
    context.TransferVector(SwordHitParticleEffect);
    context.TransferVector(KnockdownHitFloorParticleEffect);
    context.TransferVector(WindBlowDustEffect);
    context.TransferVector(BerserkedSwordHitParticleEffect);
    context.TransferMap(BlendedSwordHitEffects);
}
