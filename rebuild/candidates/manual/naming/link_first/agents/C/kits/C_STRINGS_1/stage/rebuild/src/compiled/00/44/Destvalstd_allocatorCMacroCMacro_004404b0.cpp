// _Dest_val<std::allocator<CMacro>,CMacro> @ 0x004404b0 (leading function only).
// Leaf: ?Dest_val@@YIXPAUHost@@@Z
//
// Genuine C++ reconstruction (real statements only, no inline assembly).
//
// The retail slice at 0x004404b0 holds ONE real function of 0x23 (35) bytes,
// followed by int3 padding and several unrelated orphan functions; only the
// leading function is reconstructed here (real_len = 35).
//
// The leading function is the unrolled destroy of four adjacent, identically
// typed sub-objects of a host aggregate, each destroyed by the SAME single
// element destructor at 0x0099b510 (this in ecx => __fastcall). MSVC (VC7.1)
// destroys aggregate members in REVERSE declaration order, so the four calls
// come out on +0xc, +0x8, +0x4, +0x0. The host pointer is parked in a
// callee-saved register (esi) across the first three calls, and the final
// destroy on the first member (offset 0) is emitted as a tail-call
// (mov ecx,esi; pop esi; jmp 0x0099b510), because it is the last statement
// and its argument is exactly `self`.
//
// Spelling that reproduces the retail bytes:
//   push esi; mov esi,ecx
//   lea ecx,[esi+0xc]; call 0x99b510
//   lea ecx,[esi+0x8]; call 0x99b510
//   lea ecx,[esi+0x4]; call 0x99b510
//   mov ecx,esi; pop esi; jmp 0x99b510
// Four CWideString members: the element destructor retail calls is ~CWideString 0x0099B510.

#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"

struct Host {
    CWideString m_0;   // +0x00  (destroyed last, as tail-call)
    CWideString m_4;   // +0x04
    CWideString m_8;   // +0x08
    CWideString m_c;   // +0x0c  (destroyed first)
};

// _Dest_val destroys the four sub-objects in reverse: +0xc, +0x8, +0x4, +0x0.
void __fastcall Dest_val(Host* self)
{
    self->m_c.~CWideString();
    self->m_8.~CWideString();
    self->m_4.~CWideString();
    self->m_0.~CWideString();
}
