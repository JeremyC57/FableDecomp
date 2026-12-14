// C3DAnimationBlendState::AddCombinationBlend  (retail 0x00a3c310)
// Naming (NF540, 2026-11-30; NF533-1, R489-3): Ego_r.pdb / FableWin.pdb ?AddCombinationBlend@C3DAnimationBlendState@@QAEXABVC3DAnimationStateAlpha@@@Z (a const
//   reference), the spelling the landed 0x0070D940 binds here; engine/C3DAnimationBlendState.h declares it so (`void
//   AddCombinationBlend(const C3DAnimationStateAlpha& blend);`). The row-local model is respelled (pointer -> const reference); the body
//   only forwards the address, never null-tests, reassigns or indexes it. The other binder 0x00A9F0D0 is respelled in the same unit.
//   Was ?AddCombinationBlend@C3DAnimationBlendState@@QAEXPAVC3DAnimationStateAlpha@@@Z.
// agentNF20 (2026-11-11): the first call is the private Ego_r.pdb / FableWin.pdb ?MakeOwnCopyOfData@C3DAnimationBlendState@@AAEXXZ
//   0x00A3C1A0 (copy-on-write of the shared data, as every setter here; was the placeholder Foo).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Subobject living at offset +0xc inside the member-4 object.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0070e2a0/respell/00a3c310 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?AddCombinationBlend@C3DAnimationBlendState@@QAEXABVC3DAnimationStateAlpha@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_ADDCOMBINATIONBLEND
#include "engine/C3DAnimationBlendState.h"
namespace std {template<> void vector<C3DAnimationStateAlpha>::push_back(const C3DAnimationStateAlpha&);}
void C3DAnimationBlendState::AddCombinationBlend(const C3DAnimationStateAlpha& blend) {
    MakeOwnCopyOfData();
    Data->CombinationBlends.push_back(blend);
}
