// Leaf: ??0CStringOwner_0049378c@@QAE@XZ
// CStringOwner_0049378c::CStringOwner_0049378c() -- constructs one CWideString member at +0x0; the owning class is not identifiable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0049378C, oracle length 12 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CWideString::CWideString ; mov eax,esi ; pop esi ; ret
// Default constructor of a non-polymorphic class whose only constructed member is a CWideString
// at +0x0 (default constructor @ 0x0099AED0: stores a null data pointer and bumps the
// string-instance counter). No vtable store and no other initialisation, so the owning class
// cannot be named from the body; it is landed under a descriptive placeholder. One of
// 20 bodies of this shape.
#define FABLE_RETAIL_CWIDESTRING
#include "fable_string.h"

struct CStringOwner_0049378c {
    CWideString m_string;                       // +0x0
    CStringOwner_0049378c();
};

CStringOwner_0049378c::CStringOwner_0049378c()
    : m_string()
{
}
