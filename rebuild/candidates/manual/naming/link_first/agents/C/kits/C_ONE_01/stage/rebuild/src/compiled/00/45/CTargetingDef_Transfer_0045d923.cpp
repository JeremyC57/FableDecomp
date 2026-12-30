// CTargetingDef::Transfer(CPersistContext& context) -- persist every targeting field in declaration order: type, glow flag, arcs, camera flags, falloffs, the TargetingRanges map and the four preference weights
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045D923, length 322 bytes (virtual, `?Transfer@CTargetingDef@@UAEXAAVCPersistContext@@@Z`, `ret 4`).
// Callees (the per-type CPersistContext transfers of the definition module; their catalog labels
// "CEngineLightingManager::UpdateShadowScene" are propagated, see labels_identity_corrections_2026-10-19.tsv):
//   unsigned long 0x00431020, bool 0x0043314A, float 0x00431061, and the map<ETargetingType,float> transfer 0x0045DA65
//   (no name argument: the callee pushes only the map address).
// Layout: the same local model as the landed CTargetingDef::operator= (0x0045D729): Ego_r.pdb CTargetingDef with the
//   retail 12-byte STLport map, so everything after TargetingRanges sits 4 bytes below the PDB (+0x80..+0x8c).
//   No engine header exists for CTargetingDef.
// Shape: `this` in esi, the context in edi, one `lea eax ; push eax ; mov ecx,edi ; call` per field; the last one
//   folds the address into esi (`add esi,8Ch`).
// Leaf: ?Transfer@CTargetingDef@@UAEXAAVCPersistContext@@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CTARGETINGDEF_DEF_OVERRIDES
#include "engine/CTargetingDef.h"

#pragma optimize("s", on)
#include "engine/CPersistContext.h"
void CTargetingDef::Transfer(CPersistContext& context)
{
    context.Transfer(Type);
    context.Transfer(UseGlowTargeting);
    context.Transfer(TargetArc);
    context.Transfer(TargetArcPCThirdPersonAimingMode);
    context.Transfer(TargetingBasePosFromCamera);
    context.Transfer(TargetingFacingDirFromCamera);
    context.Transfer(TargetingPCFacingDirFromCamera);
    context.Transfer(RejectTargetsBehindIfRunning);
    context.Transfer(AcceptOnlyEnemiesBehind);
    context.Transfer(EnemyBehindTargetingRange);
    context.Transfer(FirstPersonTargetingAngleFalloff);
    context.Transfer(FirstPersonTargetingDistanceFalloff);
    context.Transfer(ThirdPersonTargetingAngleFalloff);
    context.Transfer(ThirdPersonTargetingDistanceFalloff);
    context.Transfer(ZLockTargetSelectAngleFalloff);
    context.Transfer(ZLockTargetSelectDistanceFalloff);
    context.Transfer(FirstPersonTargetingOverrideShortRangeFactor);
    context.Transfer(FirstPersonTargetingOverrideShortRangeFalloff);
    context.Transfer(ThirdPersonTargetingOverrideShortRangeFactor);
    context.Transfer(ThirdPersonTargetingOverrideShortRangeFalloff);
    context.Transfer(FirstPersonTargetingEnemyPreferenceFactor);
    context.Transfer(ThirdPersonTargetingEnemyPreferenceFactor);
    context.TransferMap(TargetingRanges);
    context.Transfer(PreferPlayerWeight);
    context.Transfer(PreferNonCombatantsWeight);
    context.Transfer(PreferLastAttackerWeight);
    context.Transfer(PreferCurrentBestEnemyWeight);
}
