#pragma optimize("s",on)
// Leaf: ?Alloc@CTCPhysicsStandard@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCPhysicsStandard::Alloc(CThing&) -- factory: new CTCPhysicsStandard(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D297B, oracle length 32 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x88 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCPhysicsStandard::CTCPhysicsStandard ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCPhysicsStandard) = 0x88 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x00723FD0 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;

class CTCBase;
struct CTCPhysicsStandard {
    unsigned char _body[0x88];       // sizeof(CTCPhysicsStandard) = 0x88
    CTCPhysicsStandard(CThing& owner);                   // 0x00723FD0 (PDB ??0CTCPhysicsStandard@@QAE@AAVCThing@@@Z)
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCPhysicsStandard::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCPhysicsStandard(*((CThing*)&owner));
}
// Naming (NF499 gen499 alloc): CTCPhysicsStandard_Alloc -> the PDB static member CTCPhysicsStandard::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
