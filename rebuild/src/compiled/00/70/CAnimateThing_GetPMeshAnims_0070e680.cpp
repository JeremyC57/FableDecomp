//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   0x68: first blend-state member (interior ptr &+0x68)
//   0x70: second blend-state member (interior ptr &+0x70)
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/0070e680 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetPMeshAnims@CAnimateThing@@QBEXPAPAVC3DAnimationBlendState@@0@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CANIMATETHING_CACHE_UPDATE_PASS32
#define FABLE_RETAIL_CANIMATETHING_CALCCACHEDANIMS
#include "engine/CAnimateThing.h"

void CAnimateThing::GetPMeshAnims(C3DAnimationBlendState** panim1, C3DAnimationBlendState** panim2) const
{
    UpdateCachedAnims();
    *panim1 = &StartAnimState;
    *panim2 = &EndAnimState;
}
