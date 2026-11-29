#pragma optimize("s",on)
// Leaf: ?Alloc@CTCFireRangedWeaponOnLeavingStateGroup@@SIPAVCTCBase@@AAVCThing@@@Z
// CTCFireRangedWeaponOnLeavingStateGroup::Alloc(CThing&) -- factory: new CTCFireRangedWeaponOnLeavingStateGroup(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D9723, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x10 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCFireRangedWeaponOnLeavingStateGroup::CTCFireRangedWeaponOnLeavingStateGroup ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCFireRangedWeaponOnLeavingStateGroup) = 0x10 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004D656F on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;

class CTCBase;
class CTCFireRangedWeaponOnLeavingStateGroup { public:
    unsigned char _body[0x10];       // sizeof(CTCFireRangedWeaponOnLeavingStateGroup) = 0x10
    CTCFireRangedWeaponOnLeavingStateGroup(CThing& owner);                   // 0x004D656F (NF500: the constructor's own self ??0CTCFireRangedWeaponOnLeavingStateGroup@@QAE@AAVCThing@@@Z; was CThing*)
public:
    static CTCBase* __fastcall Alloc(CThing& owner);   // NF500 (alloc500): the PDB static member
};

CTCBase* __fastcall CTCFireRangedWeaponOnLeavingStateGroup::Alloc(CThing& owner)
{
    return (CTCBase*)new CTCFireRangedWeaponOnLeavingStateGroup(owner);
}
// Naming (NF500 alloc500): CTCFireRangedWeaponOnLeavingStateGroup_Alloc -> the PDB static member CTCFireRangedWeaponOnLeavingStateGroup::Alloc(CThing&) returning CTCBase*; the constructor declaration takes the constructor's own self ??0CTCFireRangedWeaponOnLeavingStateGroup@@QAE@AAVCThing@@@Z (NF500); the call keeps its bytes.
