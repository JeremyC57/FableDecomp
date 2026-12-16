// Leaf: ?CTCCreatedEntity_Alloc@@YIPAVCTCCreatedEntity@@PAVCInputProcessGameBaseInit@@@Z
#pragma optimize("s",on)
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
class CTCCreatedEntity { public:
    unsigned char _body[0x14];       // sizeof(CTCCreatedEntity) = 0x14
    // Naming (N3 S1_SIG4): Ego_r + FableWin ??0CTCCreatedEntity@@QAE@AAVCThing@@@Z (the registered constructor).
    CTCCreatedEntity(CThing& owner);                   // 0x004D7DE2
};

CTCCreatedEntity* __fastcall CTCCreatedEntity_Alloc(CInputProcessGameBaseInit* owner)
{
    return new CTCCreatedEntity(*(CThing*)owner);
}