#pragma optimize("s",on)
// Leaf: ??0CTCShotDefinitionDragonFireball@NThingShot@@QAE@AAVCThing@@@Z
// NThingShot::CTCShotDefinitionDragonFireball::CTCShotDefinitionDragonFireball(CThing& thing) -- base CTCShotDefinitionBase(argument) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D5575, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCShotDefinitionBase::CTCShotDefinitionBase ; mov dword ptr [esi],offset CTCShotDefinitionDragonFireball::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x007BF460; the compiler then stores this class's vtable (0x0123D0CC, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
class CThing;

namespace NThingShot {
class CTCShotDefinitionBase { public:
    virtual void v00();
    CTCShotDefinitionBase(CThing& thing);            // 0x007BF460
};

class CTCShotDefinitionDragonFireball : public CTCShotDefinitionBase { public:
    virtual void v00();
    CTCShotDefinitionDragonFireball(CThing& thing);
};

CTCShotDefinitionDragonFireball::CTCShotDefinitionDragonFireball(CThing& thing)
    : CTCShotDefinitionBase(thing)
{
}
}
