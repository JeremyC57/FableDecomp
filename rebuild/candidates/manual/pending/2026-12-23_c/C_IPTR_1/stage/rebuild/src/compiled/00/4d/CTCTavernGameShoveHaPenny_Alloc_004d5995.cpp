#pragma optimize("s",on)
// Leaf: ?Alloc@CTCTavernGameShoveHaPenny@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCTavernGameShoveHaPenny::Alloc(CThing&) -- factory: new CTCTavernGameShoveHaPenny(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D5995, oracle length 32 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x158 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCTavernGameShoveHaPenny::CTCTavernGameShoveHaPenny ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCTavernGameShoveHaPenny) = 0x158 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x007D09C0 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. The members are not modelled; the size is.
// Naming: Ego_r.pdb and FableWin.pdb have the constructor as ??0CTCTavernGameShoveHaPenny@@QAE@AAVCThing@@@Z and this function as the static member Alloc;
// the constructor takes `owner` itself, the bytes are the same.
// CTCBase is the first base, so the return needs no adjustment (as in CTCHeroRememberCrimes::Alloc 0x004D393C).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCTavernGameShoveHaPenny : public CTCBase {
public:
    CTCTavernGameShoveHaPenny(CThing& owner);                   // 0x007D09C0
    static CTCBase* __fastcall Alloc(CThing& owner);
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
private:
    unsigned char Members[0x158 - 0xC];                         // the bases between and the class's own members; sizeof(CTCTavernGameShoveHaPenny) = 0x158
};

CTCBase* __fastcall CTCTavernGameShoveHaPenny::Alloc(CThing& owner)
{
    return new CTCTavernGameShoveHaPenny(owner);
}
