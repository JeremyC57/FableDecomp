#pragma optimize("s",on)
// Leaf: ?Alloc@CTCGraphicAppearanceStaticMesh@NGraphicAppearance@@SIPAVCTCBase@@AAVCThing@@@Z
// NGraphicAppearance::CTCGraphicAppearanceStaticMesh::Alloc(CThing&) -- factory: new CTCGraphicAppearanceStaticMesh(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D4428, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x14 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCGraphicAppearanceStaticMesh::CTCGraphicAppearanceStaticMesh ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCGraphicAppearanceStaticMesh) = 0x14 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x0077B9B0 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;

class CTCBase;
namespace NGraphicAppearance {
class CTCGraphicAppearanceStaticMesh { public:
    unsigned char _body[0x14];       // sizeof(CTCGraphicAppearanceStaticMesh) = 0x14
    CTCGraphicAppearanceStaticMesh(CThing& owner);                   // 0x0077B9B0
    static CTCBase* __fastcall Alloc(CThing& thing);
};

}
CTCBase* __fastcall NGraphicAppearance::CTCGraphicAppearanceStaticMesh::Alloc(CThing& thing)
{
    return (CTCBase*)new CTCGraphicAppearanceStaticMesh(thing);
}