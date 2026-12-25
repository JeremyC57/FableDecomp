// Leaf: ?Alloc@CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@SIPAVCTCBase@@AAVCThing@@@Z
#pragma optimize("s",on)
// NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh::Alloc(CThing&) -- factory: new CTCGraphicAppearanceReplaceableMesh(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D4D71, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x20 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCGraphicAppearanceReplaceableMesh::CTCGraphicAppearanceReplaceableMesh ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCGraphicAppearanceReplaceableMesh) = 0x20 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x007A66A0 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;
class CTCBase;

namespace NGraphicAppearance {
class CTCGraphicAppearanceReplaceableMesh { public:
    static CTCBase* __fastcall Alloc(CThing& thing);
    unsigned char _body[0x20];       // sizeof(CTCGraphicAppearanceReplaceableMesh) = 0x20
    CTCGraphicAppearanceReplaceableMesh(CThing& owner);                   // 0x007A66A0
};
}

// Naming: ?Alloc@CTCGraphicAppearanceReplaceableMesh@NGraphicAppearance@@SIPAVCTCBase@@AAVCThing@@@Z is the name of this factory in the PDBs (Ego_r and FableWin); the registry at 0x004EE23F calls it by that name.
CTCBase* __fastcall NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh::Alloc(CThing& thing)
{
    return (CTCBase*)new NGraphicAppearance::CTCGraphicAppearanceReplaceableMesh(thing);
}