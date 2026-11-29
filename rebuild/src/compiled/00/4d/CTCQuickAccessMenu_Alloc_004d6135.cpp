#pragma optimize("s",on)
// Leaf: ?Alloc@CTCQuickAccessMenu@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCQuickAccessMenu::Alloc(CThing&) -- factory: new CTCQuickAccessMenu(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D6135, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x30 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCQuickAccessMenu::CTCQuickAccessMenu ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCQuickAccessMenu) = 0x30 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x006259E0 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
// Naming (NF455, r454b): the callee 0x006259E0 is ??0CTCQuickAccessMenu@@QAE@AAVCThing@@@Z (both PDB name sets; was ??0CTCQuickAccessMenu@@QAE@PAVCThing@@@Z), so it takes `*owner`: same bytes.
class CThing;

class CTCBase;
class CTCQuickAccessMenu { public:
    unsigned char _body[0x30];       // sizeof(CTCQuickAccessMenu) = 0x30
    CTCQuickAccessMenu(CThing& owner);                   // 0x006259E0
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCQuickAccessMenu::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCQuickAccessMenu(*((CThing*)&owner));
}
// Naming (NF499 gen499 alloc): CTCQuickAccessMenu_Alloc -> the PDB static member CTCQuickAccessMenu::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
