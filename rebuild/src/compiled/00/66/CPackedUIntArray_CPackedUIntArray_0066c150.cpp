// CSmallVector<NAnimationEvents::CEvent, 32>::Clear() -- release the event block with delete[] and clear the pointer and the size
// Leaf: ?Clear@?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066C150, 29 bytes, thiscall. Callee: operator delete[] 0x00BFEB1C.
// Name: FableWin.pdb ?Clear@?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@IAEXXZ (0x01E80B50), in the CTCSoundPlayer run of that build as here.
//   Two equal bodies, 0x0066C000 and 0x0066C150; FableWin has the destructor (0x01E80A10) before begin / end and Clear after them, and
//   retail has 0x0066C000 before and 0x0066C150 after the subobject accessors, so this one is Clear (placement by order).
//   No caller: retail keeps the out-of-line copy of the member this TU expands.
// Respell (link-first, LINK_OWN_NAMES): was ??1CPackedUIntArray@@QAE@XZ on a row-local two-word class; that name is 0x00A62AC0's.
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE
#include "engine/CSmallVector.h"
#include "engine/NAnimationEvents_CEvent.h"
template void CSmallVector<NAnimationEvents::CEvent, 32>::Clear();
