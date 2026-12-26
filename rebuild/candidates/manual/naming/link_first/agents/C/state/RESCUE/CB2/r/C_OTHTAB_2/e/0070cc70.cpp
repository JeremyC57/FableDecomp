// CAnimSet::GetEndMeshAnim() const -- the counted animation state of the set at its current completion: one animation, or a transition between two
// Leaf: ?GetEndMeshAnim@CAnimSet@@QBE?AV?$CIVCountedPointer@VC3DAnimationStateBase@@@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0070CC70, 405 bytes, thiscall with a hidden result pointer, `ret 4`. No caller in Fable.exe.
// Name: Ego_r.pdb (0x00575F50) and FableWin.pdb (0x01E9AA50). Of the pair, GetStartMeshAnim reads LastPercentageComplete and LastAlpha, GetEndMeshAnim
//   the two current values; 0x0070CAD0 GetStartMeshAnim is the other one.
// Callees: operator new 0x00BFEA1A, C3DAnimationTransitionState::C3DAnimationTransitionState 0x00A3BE70; class table of C3DAnimationState 0x01249F50.
// Layout: engine/CAnimSet.h (Anims +0x04, InternalAlphas +0x10, percentages +0x1C / +0x20), engine/CIVCountedPointer.h, engine/C3DAnimationState.h.
// Shape: the pointer release stores its zero inside the null test (FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER), so the null branch skips it for the
//   two argument temporaries; `InternalAlphas[1]` is the vector's operator[], whose temporary takes the dead `this` register.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA_INDEX_CTOR
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#define FABLE_RETAIL_CANIMSET_MESHANIM
#define FABLE_RETAIL_CANIMSET_START_END_MESH_PASS33
#include "engine/C3DAnimationTransitionState.h"
#include "engine/CAnimSet.h"

CIVCountedPointer<C3DAnimationStateBase> CAnimSet::GetEndMeshAnim() const
{
    CIVCountedPointer<C3DAnimationState> start(new C3DAnimationState(Anims[0], CurrentPercentageComplete));
    if (Anims.size() == 1)
        return start;
    CIVCountedPointer<C3DAnimationState> end(new C3DAnimationState(Anims[1], CurrentPercentageComplete));
    CIVCountedPointer<C3DAnimationTransitionState> transition(new C3DAnimationTransitionState(start, end, InternalAlphas[1].CurrentAlpha));
    return transition;
}
