// CStringOwner_0042a33f::CStringOwner_0042a33f() -- constructs one NUISystem::CUIState member at +0x0 (CUIState() @ 0x0052E5D0); the owning class is not identifiable
// Leaf: ??0CStringOwner_0042a33f@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042A33F, oracle length 12 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CMember_0052e5d0::CMember_0052e5d0 ; mov eax,esi ; pop esi ; ret
// Default constructor of a non-polymorphic class whose only constructed member is at +0x0. No vtable store and no other
// initialisation, so the owning class cannot be named from the body; it is landed under a descriptive placeholder. One of
// 20 bodies of this shape.
// Naming (wfr3 C06 u8): the member's default constructor @ 0x0052E5D0 is ??0CUIState@NUISystem@@QAE@XZ (Ego_r.pdb; the target's own
//   self and its caller 0x0060C900): the member is a NUISystem::CUIState (engine/NUISystem_CUIState.h); was the stand-in
//   CMember_0052e5d0Member (whose comment called it a string constructor). Same bytes.
// Size mode: 0x0042A33F is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#include "engine/NUISystem_CUIState.h"

struct CStringOwner_0042a33f {
    NUISystem::CUIState m_string;                    // +0x0
    CStringOwner_0042a33f();
};

CStringOwner_0042a33f::CStringOwner_0042a33f()
    : m_string()
{
}