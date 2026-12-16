// Leaf: ?Alloc@CSummonableCreatureDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
class CDefClassBase;
// CSummonableCreatureDef::Alloc() -- factory: new CSummonableCreatureDef with the default constructor @ 0x004D4C3E out of line
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D885E, oracle length 22 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push 0x30 ; call operator new ; test eax,eax ; pop ecx ; je N ; mov ecx,eax ; jmp CSummonableCreatureDef::CSummonableCreatureDef ; N: xor eax,eax ; ret
// A no-argument factory: allocates sizeof(CSummonableCreatureDef) = 0x30 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and tail-jumps into the out-of-line default constructor
// (which returns `this`). The class is named from the constructor's manifest label when that label
// is unique. One of 12 bodies of this shape.
class CSummonableCreatureDef { public:
    static CDefClassBase* __fastcall Alloc();
    unsigned char _body[0x30];       // sizeof(CSummonableCreatureDef) = 0x30
    CSummonableCreatureDef();                               // 0x004D4C3E
};

// Naming (N3 S1_ALC1): Ego_r + FableWin ?Alloc@CSummonableCreatureDef@@SIPAVCDefClassBase@@XZ (the static factory the def registry stores;
// the new def is returned as its CDefClassBase, which starts the object).
CDefClassBase* __fastcall CSummonableCreatureDef::Alloc()
{
    return (CDefClassBase*)new CSummonableCreatureDef;
}