// CClass_004294d1::CClass_004294d1(const CAllocator&) -- constructor: builds its NUISystem::CUIState member at +0x0 (out-of-line CUIState() @ 0x0052E5D0); the allocator argument is unused
// Leaf: ??0CClass_004294d1@@QAE@ABUCAllocator@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004294D1, oracle length 14 bytes.
// Grade: candidate -- generated for a repeated body shape and graded in the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); the batch README records the lane verdict.
//
// Retail bytes:  push esi ; mov esi, ecx ; call 0x52e5d0 ; mov eax, esi ; pop esi ; ret 4
// Tiny-body shape `CtorInitUnusedArg`: a constructor whose one argument (an empty allocator or a
// tag) is not read; `this` is kept in esi for the return while the out-of-line initialiser runs.
// The manifest label is propagated; the class is named from it when it is a plain class name.
// Naming (wfr3 C06 u8): the out-of-line call @ 0x0052E5D0 is the default constructor ??0CUIState@NUISystem@@QAE@XZ (Ego_r.pdb; the
//   target's own self and its caller 0x0060C900), building a NUISystem::CUIState (engine/NUISystem_CUIState.h) at +0x0; was the stand-in
//   member Initialise() of a 4-byte body. The call is the member's construction, so the bytes are unchanged.
// Size mode: 0x004294D1 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "engine/NUISystem_CUIState.h"
struct CAllocator { };

struct CClass_004294d1 {
    NUISystem::CUIState m_state;           // +0x0 (CUIState() 0x0052E5D0)
    CClass_004294d1(const CAllocator&);
};

CClass_004294d1::CClass_004294d1(const CAllocator&)
    : m_state()
{
}