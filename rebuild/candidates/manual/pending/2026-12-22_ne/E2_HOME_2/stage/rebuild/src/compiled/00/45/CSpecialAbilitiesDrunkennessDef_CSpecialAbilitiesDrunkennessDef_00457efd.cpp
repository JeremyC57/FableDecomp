// CSpecialAbilitiesDrunkennessDef::CSpecialAbilitiesDrunkennessDef() -- base CParentDefClassBase() then this class's vtable
// Leaf: ??0CSpecialAbilitiesDrunkennessDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00457EFD, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CParentDefClassBase::CParentDefClassBase ; mov dword ptr [esi],offset CSpecialAbilitiesDrunkennessDef::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x00430370 runs, then the compiler stores this class's vtable (0x012347AC
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 265
// bodies of this shape.
// Layout: CParentDefClassBase is the retail def chain from the shared headers (FABLE_RETAIL_DEF_CLASS_BASE opt-in:
//   vtable 0x01230CBC, 0x39 bytes packed; ctor 0x00430370, ~CParentDefClassBase 0x00430300, copy 0x0046EE98,
//   operator= 0x00431ED0).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CParentDefClassBase.h"

class CSpecialAbilitiesDrunkennessDef : public CParentDefClassBase { public:
    virtual void v00();                    // this class has its own vtable
    CSpecialAbilitiesDrunkennessDef();
};

inline CSpecialAbilitiesDrunkennessDef::CSpecialAbilitiesDrunkennessDef()
    : CParentDefClassBase()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void ReferenceConstructor(CSpecialAbilitiesDrunkennessDef* object) { object->CSpecialAbilitiesDrunkennessDef::CSpecialAbilitiesDrunkennessDef(); }
#pragma inline_depth()
}
