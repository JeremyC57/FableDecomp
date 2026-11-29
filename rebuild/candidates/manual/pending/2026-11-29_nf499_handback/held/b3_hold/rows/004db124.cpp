#pragma optimize("s",on)
// Leaf: ?Alloc@CTCTavernTankard@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCTavernTankard::Alloc(CThing&) -- factory: new CTCTavernTankard(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB124, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x3c ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCTavernTankard::CTCTavernTankard ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCTavernTankard) = 0x3c bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004D8B3C on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CInputProcessGameBaseInit;

class CThing;
class CTCBase;
class CTCTavernTankard { public:
    unsigned char _body[0x3c];       // sizeof(CTCTavernTankard) = 0x3c
    CTCTavernTankard(CInputProcessGameBaseInit* owner);                   // 0x004D8B3C
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCTavernTankard::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCTavernTankard(((CInputProcessGameBaseInit*)&owner));
}
// Naming (NF499 gen499 alloc): CTCTavernTankard_Alloc -> the PDB static member CTCTavernTankard::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
