#pragma optimize("s",on)
// Leaf: ?Alloc@CTCForcePushPower@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCForcePushPower::Alloc(CThing&) -- factory: new CTCForcePushPower(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D4D1B, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x28 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCForcePushPower::CTCForcePushPower ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCForcePushPower) = 0x28 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x007A54A0 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;

class CTCBase;
class CTCForcePushPower { public:
    unsigned char _body[0x28];       // sizeof(CTCForcePushPower) = 0x28
    CTCForcePushPower(CThing& owner);                   // 0x007A54A0
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCForcePushPower::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCForcePushPower(*((CThing*)&owner));
}
// Naming (NF499 gen499 alloc): CTCForcePushPower_Alloc -> the PDB static member CTCForcePushPower::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
