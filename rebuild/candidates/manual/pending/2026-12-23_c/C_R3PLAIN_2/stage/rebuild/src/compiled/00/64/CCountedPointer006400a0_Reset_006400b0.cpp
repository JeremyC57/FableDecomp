// CCountedPointer<NDisplayView::CViewBase>::Reset(CViewBase*) -- drop the shared count block (destroying the object on last reference), then adopt the new object
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006400B0, oracle length 103 bytes.
// Leaf: ?Reset@?$CCountedPointer@VCViewBase@NDisplayView@@@@QAEXPAVCViewBase@NDisplayView@@@Z
//
// Retail bytes:  push esi ; mov esi,ecx ; mov eax,[esi+4] ; test eax,eax ; je A ; dec dword ptr [eax] ; mov eax,[esi+4] ; cmp dword ptr [eax],0 ; jne A ; mov ecx,[eax+8] ; call [eax+4] ; mov eax,[esi+4] ; push eax ; call operator delete ; add esp,4 ; A: mov eax,[esp+8] ; test eax,eax ; mov dword ptr [esi+4],0 ; mov [esi],eax ; je Z ; push 0Ch ; call operator new ; add esp,4 ; test eax,eax ; je N ; mov ecx,[esi] ; mov dword ptr [eax],1 ; mov dword ptr [eax+4],offset Destroy ; mov [eax+8],ecx ; mov [esi+4],eax ; pop esi ; ret 4 ; N: xor eax,eax ; mov [esi+4],eax ; Z: pop esi ; ret 4
// Intrusive-count smart pointer {object, count block}: the 12-byte count block holds the
// reference count, the per-type destroy function (0x006400A0, called with the object in ecx)
// and the object. Reset() decrements the old block (re-reading it after the decrement: the count
// is touched through a reference), destroys + frees it on zero, then adopts the new object by
// allocating a fresh block (operator new @ 0x00BFEA1A, null-checked; delete @ 0x00BFE9BC). The
// instantiation is the one FableWin.pdb names; its destroy function is DeleteData 0x006400A0.
// One of 74 bodies of this shape.
#include "engine/CCountedPointer.h"
namespace NDisplayView {
// Only the base of the views; its reference methods are not needed here.
class CViewBase;
}
template void CCountedPointer<NDisplayView::CViewBase>::Reset(NDisplayView::CViewBase*);
