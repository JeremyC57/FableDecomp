#pragma optimize("s",on)
// Leaf: ?Alloc@CTCInterestingToVillagers@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCInterestingToVillagers::Alloc(CThing&) -- factory: new CTCInterestingToVillagers(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DC821, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x10 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCInterestingToVillagers::CTCInterestingToVillagers ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCInterestingToVillagers) = 0x10 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004DB0CA on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;

class CTCBase;
class CTCInterestingToVillagers { public:
    unsigned char _body[0x10];       // sizeof(CTCInterestingToVillagers) = 0x10
    CTCInterestingToVillagers(CThing* owner);                   // 0x004DB0CA
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCInterestingToVillagers::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCInterestingToVillagers(((CThing*)&owner));
}
// Naming (NF499 gen499 alloc): CTCInterestingToVillagers_Alloc -> the PDB static member CTCInterestingToVillagers::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
