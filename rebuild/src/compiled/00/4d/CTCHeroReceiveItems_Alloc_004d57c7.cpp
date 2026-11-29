#pragma optimize("s",on)
// Leaf: ?Alloc@CTCHeroReceiveItems@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCHeroReceiveItems::Alloc(CThing&) -- factory: new CTCHeroReceiveItems(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D57C7, oracle length 32 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0xac ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCHeroReceiveItems::CTCHeroReceiveItems ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCHeroReceiveItems) = 0xac bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x007CA830 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
// Naming (NF455, r454b): the callee 0x007CA830 is ??0CTCHeroReceiveItems@@QAE@AAVCThing@@@Z (both PDB name sets; was ??0CTCHeroReceiveItems@@QAE@PAVCThing@@@Z), so it takes `*owner`: same bytes.
class CThing;

class CTCBase;
class CTCHeroReceiveItems { public:
    unsigned char _body[0xac];       // sizeof(CTCHeroReceiveItems) = 0xac
    CTCHeroReceiveItems(CThing& owner);                   // 0x007CA830
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCHeroReceiveItems::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCHeroReceiveItems(*((CThing*)&owner));
}
// Naming (NF499 gen499 alloc): CTCHeroReceiveItems_Alloc -> the PDB static member CTCHeroReceiveItems::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
