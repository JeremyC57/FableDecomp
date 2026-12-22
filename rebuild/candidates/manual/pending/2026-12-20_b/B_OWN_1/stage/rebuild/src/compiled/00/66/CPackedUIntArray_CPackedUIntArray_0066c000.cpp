// CSmallVector<NAnimationEvents::CEvent, 32>::~CSmallVector() -- release the event block with delete[] and clear the pointer and the size
// Leaf: ??1?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066C000, 29 bytes, thiscall. Callee: operator delete[] 0x00BFEB1C.
// Name: FableWin.pdb ??1?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@QAE@XZ (0x01E80A10), in the CTCSoundPlayer run of that build as here:
//   the only user of the element in this TU is CTCSoundPlayer::PlayAllSoundEvents 0x0066B370, which expands the same body at 0x0066BA15 on its
//   local CSmallVector<NAnimationEvents::CEvent, 32>. Neighbours: 8-byte element index 0x0066C140 and end() 0x0066C170 (sizeof CEvent = 8).
//   No caller: retail keeps the out-of-line copy of the member this TU expands.
// Respell (link-first, LINK_OWN_NAMES): was ??1CPackedUIntArray@@QAE@XZ on a row-local two-word class; that name is 0x00A62AC0's.
#include "engine/CSmallVector.h"
#include "engine/NAnimationEvents_CEvent.h"
template CSmallVector<NAnimationEvents::CEvent, 32>::~CSmallVector();
