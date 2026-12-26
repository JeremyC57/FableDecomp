// C3DAnimationTransitionState::C3DAnimationTransitionState(const CIVCountedPointer<C3DAnimationStateBase>& start, const CIVCountedPointer<C3DAnimationStateBase>& end, float progress)
// Leaf: ??0C3DAnimationTransitionState@@QAE@ABV?$CIVCountedPointer@VC3DAnimationStateBase@@@@0M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3BE70, length 57 bytes. No callees.
// Layout from engine/C3DAnimationTransitionState.h (0x14 bytes): vptr, +4 IVRefCount (the
// CIVCountedPointeeBase root, see engine/CIVCountedPointeeBase.h), StartState_Object +8,
// EndState_Object +0xc, Progress +0x10. The root constructor sets the count to 1 before the
// derived vtable store (its own vtable store is dead and dropped); the two counted pointers are
// copy-constructed (store + addref) and the float is copied as a dword. ret 0xc.
#define FABLE_RETAIL_C3DANIMATIONTRANSITIONSTATE
#define FABLE_RETAIL_CANIMATETHING_CACHE_BINDINGS_PASS32   // declares the destructor 0x00710900, which the deleting destructor 0x007108E0 calls
#include "engine/C3DAnimationTransitionState.h"

C3DAnimationTransitionState::C3DAnimationTransitionState(const CIVCountedPointer<C3DAnimationStateBase>& start, const CIVCountedPointer<C3DAnimationStateBase>& end, float progress)
    : StartState(start), EndState(end), Progress(progress)
{
}
