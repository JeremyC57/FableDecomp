// CCountedPointer<NDisplayView::CViewBase>::DeleteData(void* data) -- deletes the pointed-to object: operator delete @ 0x00BFE9BC, no destructor runs
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006400A0, oracle length 8 bytes.
// Leaf: ?DeleteData@?$CCountedPointer@VCViewBase@NDisplayView@@@@SIXPAX@Z
//
// Retail bytes:  push ecx ; call 0xbfe9bc ; pop ecx ; ret
// Name: FableWin.pdb. The one-slot cleanup is `pop ecx`, which the lander's size-pragma sweep reproduces.
#include "engine/CCountedPointer.h"
namespace NDisplayView {
// Only the base of the views; its reference methods are not needed here.
class CViewBase;
}
template void FABLE_FASTCALL CCountedPointer<NDisplayView::CViewBase>::DeleteData(void*);
