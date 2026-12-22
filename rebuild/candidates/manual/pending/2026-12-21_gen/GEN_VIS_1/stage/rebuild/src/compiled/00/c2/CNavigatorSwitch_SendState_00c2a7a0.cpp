// CNavigatorSwitch::SendState(unsigned char unused) -- build an 8-byte state message (vtable 0x012B4178) from the switch's state byte (+0x04) and hand it to the receiver embedded at +0x08 (virtual slot 10); the argument is not read
// Leaf: ?SendState@CNavigatorSwitch@@QAEXE@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2A7A0, length 80 bytes (77 + int3 padding), __fastcall, `ret 4`.
// Caller: 0x00C2A890 (`OnActivate @ 0x00C2A700 ; SendState(m_state) ; m_state = 0 ; jmp OnActivate2 @ 0x00C2A750`: it pushes the
//   zero-extended state byte, which this body ignores and re-reads from +0x04).
// Callees: the message constructor @ 0x00C2A620 (landed as "CTCPhysicsNavigator::EnableNavigator": vtable store + one byte,
//   `mov cl,[esp+4]`, returns this), the receiver's virtual slot 10 (+0x28) taking the message by address.
// Name: no PDB names cover this object; the names are descriptive (the catalog's `LoadSea_EnableNavigator` is propagated).
// Shape: /EHsc -- EH state 0 while the message lives; its destructor is empty and inline, so no call follows. `this` is
//   parked in edx across the constructor call because the constructor's body is in this TU (compiled first, out of line)
//   and is known to leave edx alone (`mov edx,ecx ; ... call ; lea ecx,[edx+8]`); an `unsigned char` argument is pushed
//   as `xor eax,eax ; mov al,[edx+4] ; push eax` (an int parameter gives `movzx eax,byte ptr [edx+4]` and schedules the
//   `lea ecx` after the push). The caller 0x00C2A890 pushes its argument the same way, so it is an `unsigned char` too.
// Naming (GEN5, 2026-12-22, kit GEN_VIS_1): the class was CNavigatorStateMessage. Its table 0x012B4178 is the one whose slot 0 is landed as CGridCursorUpdateVisitor::Visit
//   (0x00C2A470), so it is that visitor: SendState builds one from the state byte and hands it to the embedded list's enumerate slot.
#include "libpk/CResourceVisitors.h"   // CGridCursorUpdateVisitor, CNavigatorSwitch (descriptive libpk models)

// Same-TU body of the message constructor (retail 0x00C2A620, landed separately): kept out of line so that the caller
// sees its register use. Only SendState is graded from this file.
#pragma auto_inline(off)
CGridCursorUpdateVisitor::CGridCursorUpdateVisitor(unsigned char flag)
    : m_flag(flag)
{
}
#pragma auto_inline(on)

void CNavigatorSwitch::SendState(unsigned char)
{
    CGridCursorUpdateVisitor visitor(m_state);
    m_receiver.Receive(&visitor);
}