#pragma optimize("s",on)
// Leaf: ?Alloc@CTCSinglePersonOccupiable@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCSinglePersonOccupiable::Alloc(CThing&) -- factory: new CTCSinglePersonOccupiable(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DB0AD, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x14 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCSinglePersonOccupiable::CTCSinglePersonOccupiable ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCSinglePersonOccupiable) = 0x14 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004D8896 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CInputProcessGameBaseInit;

class CThing;
class CTCBase;
class CTCSinglePersonOccupiable { public:
    unsigned char _body[0x14];       // sizeof(CTCSinglePersonOccupiable) = 0x14
    CTCSinglePersonOccupiable(CThing& owner);                   // 0x004D8896 (NF500: the constructor's own self ??0CTCSinglePersonOccupiable@@QAE@AAVCThing@@@Z; was CInputProcessGameBaseInit*)
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF500 (alloc500): the PDB static member
};

CTCBase* __fastcall CTCSinglePersonOccupiable::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCSinglePersonOccupiable(owner);
}
// Naming (NF500 alloc500): CTCSinglePersonOccupiable_Alloc -> the PDB static member CTCSinglePersonOccupiable::Alloc(CThing&) returning CTCBase*; the constructor declaration takes the constructor's own self ??0CTCSinglePersonOccupiable@@QAE@AAVCThing@@@Z (NF500); the call keeps its bytes.
