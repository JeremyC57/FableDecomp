#pragma optimize("s",on)
// Leaf: ?Alloc@CTCInventoryClothing@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCInventoryClothing::Alloc(CThing&) -- factory: new CTCInventoryClothing(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E8967, oracle length 32 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x170 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCInventoryClothing::CTCInventoryClothing ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCInventoryClothing) = 0x170 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004E7CC3 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
// Naming (NF455, r454b): the callee 0x004E7CC3 is ??0CTCInventoryClothing@@QAE@AAVCThing@@@Z (both PDB name sets; was ??0CTCInventoryClothing@@QAE@PAVCThing@@@Z), so it takes `*owner`: same bytes.
class CThing;

class CTCBase;
class CTCInventoryClothing { public:
    unsigned char _body[0x170];       // sizeof(CTCInventoryClothing) = 0x170
    CTCInventoryClothing(CThing& owner);                   // 0x004E7CC3
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCInventoryClothing::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCInventoryClothing(*((CThing*)&owner));
}
// Naming (NF499 gen499 alloc): CTCInventoryClothing_Alloc -> the PDB static member CTCInventoryClothing::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
