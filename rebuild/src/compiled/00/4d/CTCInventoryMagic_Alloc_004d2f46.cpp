#pragma optimize("s",on)
// Leaf: ?Alloc@CTCInventoryMagic@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCInventoryMagic::Alloc(CThing&) -- factory: new CTCInventoryMagic(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D2F46, oracle length 32 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x140 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCInventoryMagic::CTCInventoryMagic ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCInventoryMagic) = 0x140 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x0072DB90 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;

class CTCBase;
class CTCInventoryMagic { public:
    unsigned char _body[0x140];       // sizeof(CTCInventoryMagic) = 0x140
    CTCInventoryMagic(CThing& owner);                   // 0x0072DB90 ??0CTCInventoryMagic@@QAE@AAVCThing@@@Z (NF52: Ego_r / FableWin take CThing&)
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCInventoryMagic::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCInventoryMagic(*((CThing*)&owner));
}
// Naming (NF499 gen499 alloc): CTCInventoryMagic_Alloc -> the PDB static member CTCInventoryMagic::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
