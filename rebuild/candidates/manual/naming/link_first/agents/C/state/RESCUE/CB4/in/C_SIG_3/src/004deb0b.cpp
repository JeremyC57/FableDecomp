// Leaf: ?Alloc@CTCShotDefinitionProjectilePredictive@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#pragma optimize("s",on)
// NThingShot::CTCShotDefinitionProjectilePredictive::Alloc(CThing&) -- factory: new CTCShotDefinitionProjectilePredictive(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DEB0B, oracle length 32 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0xa4 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCShotDefinitionProjectilePredictive::CTCShotDefinitionProjectilePredictive ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCShotDefinitionProjectilePredictive) = 0xa4 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004DCA91 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.

class CThing;
class CTCBase;
// Naming (N3 S1_SIG2): the constructor at 0x004DCA91 takes CThing* (registered descriptive name ??0CTCShotDefinitionProjectilePredictive@@QAE@PAVCThing@@@Z, its landed self and callers).
namespace NThingShot {
class CTCShotDefinitionProjectilePredictive { public:
    static CTCBase* __fastcall Alloc(CThing& thing);
    unsigned char _body[0xa4];       // sizeof(CTCShotDefinitionProjectilePredictive) = 0xa4
    CTCShotDefinitionProjectilePredictive(CThing& owner);                   // 0x004DCA91
};
}

// Naming: ?Alloc@CTCShotDefinitionProjectilePredictive@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z is the name of this factory in the PDBs (Ego_r and FableWin); the registry at 0x004EE23F calls it by that name.
CTCBase* __fastcall NThingShot::CTCShotDefinitionProjectilePredictive::Alloc(CThing& thing)
{
    return (CTCBase*)new NThingShot::CTCShotDefinitionProjectilePredictive(thing);
}