#pragma optimize("s",on)
// Leaf: ?Alloc@CTCHeroOnlineScoreboard@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCHeroOnlineScoreboard::Alloc(CThing&) -- factory: new CTCHeroOnlineScoreboard(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D66DA, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x68 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCHeroOnlineScoreboard::CTCHeroOnlineScoreboard ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCHeroOnlineScoreboard) = 0x68 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x00562EC0 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
// Naming (NF455, r454b): the callee 0x00562EC0 is ??0CTCHeroOnlineScoreboard@@QAE@AAVCThing@@@Z (both PDB name sets; was ??0CTCHeroOnlineScoreboard@@QAE@PAVCThing@@@Z), so it takes `*owner`: same bytes.
class CThing;

class CTCBase;
class CTCHeroOnlineScoreboard { public:
    unsigned char _body[0x68];       // sizeof(CTCHeroOnlineScoreboard) = 0x68
    CTCHeroOnlineScoreboard(CThing& owner);                   // 0x00562EC0
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCHeroOnlineScoreboard::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCHeroOnlineScoreboard(*((CThing*)&owner));
}
// Naming (NF499 gen499 alloc): CTCHeroOnlineScoreboard_Alloc -> the PDB static member CTCHeroOnlineScoreboard::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
