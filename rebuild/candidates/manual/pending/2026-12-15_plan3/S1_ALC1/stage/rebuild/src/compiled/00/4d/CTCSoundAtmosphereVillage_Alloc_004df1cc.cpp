// Leaf: ?Alloc@CTCSoundAtmosphereVillage@@SIPAVCTCBase@@AAVCThing@@@Z
#pragma optimize("s",on)
// CTCSoundAtmosphereVillage::Alloc(CThing&) -- factory: new CTCSoundAtmosphereVillage(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DF1CC, oracle length 29 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x1c ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCSoundAtmosphereVillage::CTCSoundAtmosphereVillage ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCSoundAtmosphereVillage) = 0x1c bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004DCE57 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.

class CTCBase;
class CThing;
struct CTCSoundAtmosphereVillage {
    static CTCBase* __fastcall Alloc(CThing& thing);
    unsigned char _body[0x1c];       // sizeof(CTCSoundAtmosphereVillage) = 0x1c
    CTCSoundAtmosphereVillage(void* owner);                   // 0x004DCE57
};

// Naming (N3 S1_ALC1): Ego_r + FableWin ?Alloc@CTCSoundAtmosphereVillage@@SIPAVCTCBase@@AAVCThing@@@Z (the static factory the TC registry stores;
// the new component is returned as its CTCBase, which starts the object; the constructor binding is unchanged).
CTCBase* __fastcall CTCSoundAtmosphereVillage::Alloc(CThing& thing)
{
    void* owner = (void*)&thing;
    return (CTCBase*)new CTCSoundAtmosphereVillage(owner);
}