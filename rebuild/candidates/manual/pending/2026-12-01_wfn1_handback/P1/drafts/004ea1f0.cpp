// CAnimatingObjectDef::CAnimatingObjectDef() -- base CSubDefClassBase(), this vtable, then the embedded CMember_005dd2e0 member at +0x28
// Name fix (NF387, T3 nf381 0x0044C0C0): the base at 0x0044C0C0 is CSubDefClassBase (retail RTTI CAnimatingObjectDef : CSubDefClassBase; ??0CSubDefClassBase@@QAE@XZ in the Ego_r and FableWin definition_manager.obj; class key V in both name sets); was the made-up CBase_0044c0c0.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EA1F0, oracle length 26 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CSubDefClassBase::CSubDefClassBase ; lea ecx,[esi+0x28] ; mov dword ptr [esi],offset CAnimatingObjectDef::`vftable' ; call CMember_005dd2e0::CMember_005dd2e0 ; mov eax,esi ; pop esi ; ret
// Default constructor: base CSubDefClassBase() @ 0x0044C0C0, this class's vtable (0x0124376C, named
// through rtti-vtables.tsv), then the member object at +0x28 is constructed out of line
// @ 0x005DD2E0. Base and member class names come from unique manifest labels, else from the
// callee address. One of 16 bodies of this shape.
class CSubDefClassBase { public:
    virtual void v00();
    CSubDefClassBase();                           // 0x0044C0C0
};

// wfn1 WN1A (2026-12-01): the member at +0x28 is Ego_r.pdb CAnimatingObjectDef::Animation, a CAnimationSet (engine/CAnimationSet.h, retail
//   0x20 bytes; Ego_r 76-byte CAnimatingObjectDef = retail 0x48 with the 0x10-byte retail CVectorMap), and its out-of-line default
//   constructor 0x005DD2E0 is Ego_r ??0CAnimationSet@@QAE@XZ (header-lane opt-in FABLE_RETAIL_CANIMATIONSET_CTOR; was the stand-in
//   ??0CMember_005dd2e0@@QAE@XZ over an empty local model).
#define FABLE_RETAIL_CANIMATIONSET_CTOR
#include "engine/CAnimationSet.h"

class CAnimatingObjectDef : public CSubDefClassBase { public:
    unsigned char _pad[0x24];
    CAnimationSet Animation;                         // +0x28 (sizeof 0x20; class sizeof 0x48 = Ego_r 76 - 4)
    virtual void v00();
    CAnimatingObjectDef();
};

CAnimatingObjectDef::CAnimatingObjectDef()
    : CSubDefClassBase()
    , Animation()
{
}