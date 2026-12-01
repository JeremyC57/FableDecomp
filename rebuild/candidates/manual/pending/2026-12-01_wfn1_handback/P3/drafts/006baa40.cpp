// CStringOwner_006baa40::CStringOwner_006baa40() -- constructs one CMember_006ba420 member at +0x0; the owning class is not identifiable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BAA40, oracle length 12 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CMember_006ba420::CMember_006ba420 ; mov eax,esi ; pop esi ; ret
// Default constructor of a non-polymorphic class whose only constructed member is a CMember_006ba420
// at +0x0 (default constructor @ 0x006BA420: stores a null data pointer and bumps the
// string-instance counter). No vtable store and no other initialisation, so the owning class
// cannot be named from the body; it is landed under a descriptive placeholder. One of
// 20 bodies of this shape.
// Leaf: ??0CStringOwner_006baa40@@QAE@XZ
// Naming (WN1C wfn1, 2026-12-01): the member's constructor 0x006BA420 binds its Ego_r.pdb spelling ??0CFaction@@QAE@XZ (engine/CFaction.h
//   FABLE_RETAIL_CFACTION_CTOR_OUTOFLINE, out of line in retail); the CMember_006ba420Member stand-in is gone (NF199's form).
#define FABLE_RETAIL_CFACTION_CTOR_OUTOFLINE
#include "engine/CFaction.h"

struct CStringOwner_006baa40 {
    CFaction m_string;                 // +0x0
    CStringOwner_006baa40();
};

CStringOwner_006baa40::CStringOwner_006baa40()
    : m_string()
{
}