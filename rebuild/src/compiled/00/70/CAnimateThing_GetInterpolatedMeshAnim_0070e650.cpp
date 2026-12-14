// CAnimateThing::GetInterpolatedMeshAnim(C3DAnimationBlendState* pOut, float t) -- refresh the cached anims, then blend the start/end states into pOut
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070E650, length 34 bytes (+ int3 padding).
// Callees: CAnimateThing::UpdateCachedAnims() @ 0x0070E520, C3DAnimationBlendState::SetInterpolate(const C3DAnimationBlendState&,
// const C3DAnimationBlendState&, float) @ 0x00A3C3B0 (on the OUT argument).
// Layout: retail CAnimateThing has StartAnimState at +0x68 and EndAnimState at +0x70 (PDB +0x90/+0x98 behind a wider
// CCompleteAnimation); each C3DAnimationBlendState is 8 bytes.
// Shape: arguments pushed right to left (t, &EndAnimState, &StartAnimState); `this` in esi is advanced to the start
// state for the last push because it is dead afterwards. `ret 8`.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/0070e650 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetInterpolatedMeshAnim@CAnimateThing@@QBEXAAVC3DAnimationBlendState@@M@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CANIMATETHING_CACHE_UPDATE_PASS32
#define FABLE_RETAIL_CANIMATETHING_CALCCACHEDANIMS
#define FABLE_RETAIL_CANIMATETHING_MESHANIMS
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SETINTERPOLATE
#include "engine/CAnimateThing.h"

void CAnimateThing::GetInterpolatedMeshAnim(C3DAnimationBlendState& blend, float interpolate) const
{
    UpdateCachedAnims();
    blend.SetInterpolate(StartAnimState, EndAnimState, interpolate);
}

