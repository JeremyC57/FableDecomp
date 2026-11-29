#pragma optimize("s",on)
// Leaf: ?Alloc@CTCDRegionEntrance@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCDRegionEntrance::Alloc(CThing&) -- factory: new CTCDRegionEntrance(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D85FF, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x10 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCDRegionEntrance::CTCDRegionEntrance ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCDRegionEntrance) = 0x10 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004D42B2 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;

class CTCBase;
class CTCDRegionEntrance { public:
    unsigned char _body[0x10];       // sizeof(CTCDRegionEntrance) = 0x10
    CTCDRegionEntrance(CThing& owner);                   // 0x004D42B2 (NF500: the constructor's own self ??0CTCDRegionEntrance@@QAE@AAVCThing@@@Z; was CThing*)
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF500 (alloc500): the PDB static member
};

CTCBase* __fastcall CTCDRegionEntrance::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCDRegionEntrance(owner);
}
// Naming (NF500 alloc500): CTCDRegionEntrance_Alloc -> the PDB static member CTCDRegionEntrance::Alloc(CThing&) returning CTCBase*; the constructor declaration takes the constructor's own self ??0CTCDRegionEntrance@@QAE@AAVCThing@@@Z (NF500); the call keeps its bytes.
