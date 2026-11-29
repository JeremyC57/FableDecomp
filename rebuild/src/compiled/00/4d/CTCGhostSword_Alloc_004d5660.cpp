#pragma optimize("s",on)
// Leaf: ?Alloc@CTCGhostSword@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCGhostSword::Alloc(CThing&) -- factory: new CTCGhostSword(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D5660, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x4c ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCGhostSword::CTCGhostSword ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCGhostSword) = 0x4c bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x007C5560 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;

class CTCBase;
class CTCGhostSword { public:
    unsigned char _body[0x4c];       // sizeof(CTCGhostSword) = 0x4c
    CTCGhostSword(CThing& owner);                   // 0x007C5560
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCGhostSword::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCGhostSword(*((CThing*)&owner));
}
// Naming (NF499 gen499 alloc): CTCGhostSword_Alloc -> the PDB static member CTCGhostSword::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
