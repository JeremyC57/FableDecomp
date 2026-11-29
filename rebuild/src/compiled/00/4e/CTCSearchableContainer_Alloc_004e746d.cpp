#pragma optimize("s",on)
// Leaf: ?Alloc@CTCSearchableContainer@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCSearchableContainer::Alloc(CThing&) -- factory: new CTCSearchableContainer(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E746D, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x20 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCSearchableContainer::CTCSearchableContainer ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCSearchableContainer) = 0x20 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004E48A7 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CPlayerGuiDef;

class CThing;
class CTCBase;
class CTCSearchableContainer { public:
    unsigned char _body[0x20];       // sizeof(CTCSearchableContainer) = 0x20
    CTCSearchableContainer(CThing& owner);                   // 0x004E48A7 (NF500: the constructor's own self ??0CTCSearchableContainer@@QAE@AAVCThing@@@Z; was CPlayerGuiDef*)
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF500 (alloc500): the PDB static member
};

CTCBase* __fastcall CTCSearchableContainer::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCSearchableContainer(owner);
}
// Naming (NF500 alloc500): CTCSearchableContainer_Alloc -> the PDB static member CTCSearchableContainer::Alloc(CThing&) returning CTCBase*; the constructor declaration takes the constructor's own self ??0CTCSearchableContainer@@QAE@AAVCThing@@@Z (NF500); the call keeps its bytes.
