// Leaf: ?SetBaseAnimation@C3DAnimationBlendState@@QAEXABVC3DAnimationState@@@Z
// C3DAnimationBlendState::SetBaseAnimation(const C3DAnimationState&) -- unshare the data, then replace its base animation with a heap copy of the state
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A3C260, 112 bytes. Callees: C3DAnimationBlendState::MakeOwnCopyOfData
// 0x00A3C1A0, operator new 0x00BFEA1A, the old state's virtual Delete (slot 1, +4) when its count drops to zero.
// Vtables: CIVCountedPointeeBase 0x012354D0, C3DAnimationState 0x01249F50.
// Model as the landed SetSkeletalMorph (0x00A3C350): Data +4, CSharedData::BaseAnimation +8 is an intrusive
// CIVCountedPointer. `new C3DAnimationState(state)` is the IMPLICIT copy constructor: the base copies the
// reference count word (+4) between its vtable store and the derived one, then AnimationIndex/AnimationTime
// (+8/+0xC) as dwords. The pointer assignment releases the old pointee (`dec [p+4] ; jne ; call [vt+4]`),
// clears the member, then stores the new pointer (no add-ref: the copy carried the count). The release is an
// inline member of the pointee so the pointer stays in ecx (`if (--m_p->count == 0)` re-reads the member).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
#include "engine/C3DAnimationState.h"
#include "engine/C3DAnimationBlendState.h"

void C3DAnimationBlendState::SetBaseAnimation(const C3DAnimationState& state)
{
    MakeOwnCopyOfData();
    Data->BaseAnimation.Reset(new C3DAnimationState(state));
}
