// Leaf: ?Alloc@CTCShotDefinitionNymphFun@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z
#pragma optimize("s",on)
// NThingShot::CTCShotDefinitionNymphFun::Alloc(CThing&) -- factory: new CTCShotDefinitionNymphFun(owner)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DEACF, oracle length 32 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0xa8 ; mov esi,ecx ; call operator new ; test eax,eax ; pop ecx ; je N ; push esi ; mov ecx,eax ; call CTCShotDefinitionNymphFun::CTCShotDefinitionNymphFun ; pop esi ; ret ; N: xor eax,eax ; pop esi ; ret
// A __fastcall factory: allocates sizeof(CTCShotDefinitionNymphFun) = 0xa8 bytes (operator new @ 0x00BFEA1A,
// landed-trusted), null-checks the block and runs the constructor @ 0x004DCA62 on it with the
// argument, returning the new object (or null). One of 338 bodies of this shape; the class
// is taken from the constructor's manifest label. sizeof is modelled by an opaque body.
class CThing;
class CTCBase;

namespace NThingShot {
class CTCShotDefinitionNymphFun { public:
    static CTCBase* __fastcall Alloc(CThing& thing);
    unsigned char _body[0xa8];       // sizeof(CTCShotDefinitionNymphFun) = 0xa8
    CTCShotDefinitionNymphFun(CThing& owner);                   // 0x004DCA62
};
}

// Naming: ?Alloc@CTCShotDefinitionNymphFun@NThingShot@@SIPAVCTCBase@@AAVCThing@@@Z is the name of this factory in the PDBs (Ego_r and FableWin); the registry at 0x004EE23F calls it by that name.
CTCBase* __fastcall NThingShot::CTCShotDefinitionNymphFun::Alloc(CThing& thing)
{
    return (CTCBase*)new NThingShot::CTCShotDefinitionNymphFun(thing);
}