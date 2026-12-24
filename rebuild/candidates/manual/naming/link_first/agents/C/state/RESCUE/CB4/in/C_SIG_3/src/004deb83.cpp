// Leaf: ?Alloc@CTCShotDefinitionFireballSpell@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#pragma optimize("s",on)
// NThingShot::CTCShotDefinitionFireballSpell::Alloc(CThing&) -- factory: new CTCShotDefinitionFireballSpell(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DEB83, oracle length 32 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0xa4 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCShotDefinitionFireballSpell::CTCShotDefinitionFireballSpell ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCShotDefinitionFireballSpell) = 0xa4 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004DCAE9 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.

class CThing;
class CTCBase;
// Naming (N3 S1_SIG2): the constructor at 0x004DCAE9 takes CThing* (registered descriptive name ??0CTCShotDefinitionFireballSpell@@QAE@PAVCThing@@@Z, its landed self and callers).
namespace NThingShot {
class CTCShotDefinitionFireballSpell { public:
    static CTCBase* __fastcall Alloc(CThing& thing);
    unsigned char _body[0xa4];       // sizeof(CTCShotDefinitionFireballSpell) = 0xa4
    CTCShotDefinitionFireballSpell(CThing& owner);                   // 0x004DCAE9
};
}

// Naming: ?Alloc@CTCShotDefinitionFireballSpell@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z is the name of this factory in the PDBs (Ego_r and FableWin); the registry at 0x004EE23F calls it by that name.
CTCBase* __fastcall NThingShot::CTCShotDefinitionFireballSpell::Alloc(CThing& thing)
{
    return (CTCBase*)new NThingShot::CTCShotDefinitionFireballSpell(thing);
}