#pragma optimize("s",on)
// Leaf: ?Alloc@CTCAmbientBird@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCAmbientBird::Alloc(CThing&) -- factory: new CTCAmbientBird(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D92E8, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x14 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCAmbientBird::CTCAmbientBird ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCAmbientBird) = 0x14 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004D5EFB on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;

class CTCBase;
struct CTCAmbientBird {
    unsigned char _body[0x14];       // sizeof(CTCAmbientBird) = 0x14
    CTCAmbientBird(CThing& owner);                   // 0x004D5EFB
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF499: the PDB static member
};

CTCBase* __fastcall CTCAmbientBird::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCAmbientBird(*((CThing*)&owner));
}
// Naming (NF499 gen499 alloc): CTCAmbientBird_Alloc -> the PDB static member CTCAmbientBird::Alloc(CThing&) returning CTCBase*; the owner and the constructor call keep their bytes.
