#pragma optimize("s",on)
// Leaf: ?Alloc@CTCCreatedEntity@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCCreatedEntity::Alloc(CThing&) -- factory: new CTCCreatedEntity(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DAF4B, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x14 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCCreatedEntity::CTCCreatedEntity ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCCreatedEntity) = 0x14 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004D7DE2 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CInputProcessGameBaseInit;

class CThing;
class CTCBase;
class CTCCreatedEntity { public:
    unsigned char _body[0x14];       // sizeof(CTCCreatedEntity) = 0x14
    CTCCreatedEntity(CInputProcessGameBaseInit* owner);                   // 0x004D7DE2
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCCreatedEntity::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCCreatedEntity(((CInputProcessGameBaseInit*)&owner));
}
// Naming (NF499 gen499 alloc): CTCCreatedEntity_Alloc -> the PDB static member CTCCreatedEntity::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
