#pragma optimize("s",on)
// Leaf: ??0CTCShotDefinitionThrowPredictive@NThingShot@@QAE@AAVCThing@@@Z
// NThingShot::CTCShotDefinitionThrowPredictive::CTCShotDefinitionThrowPredictive(CThing& thing) -- base CTCShotDefinitionThrow(argument) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D54B2, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCShotDefinitionThrow::CTCShotDefinitionThrow ; mov dword ptr [esi],offset CTCShotDefinitionThrowPredictive::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x004D545A; the compiler then stores this class's vtable (0x0123CE9C, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
// Naming (N3 S1_SIG2): the base constructor at 0x004D545A is CTCShotDefinitionThrow(CThing*) (registered descriptive name
// ??0CTCShotDefinitionThrow@@QAE@PAVCThing@@@Z, its landed self and callers); the stand-in N_004d545a::CTCShotDefinitionThrow before.
class CThing;

namespace NThingShot {
class CTCShotDefinitionThrow { public:
    virtual void v00();
    CTCShotDefinitionThrow(CThing& thing);            // 0x004D545A
};

class CTCShotDefinitionThrowPredictive : public CTCShotDefinitionThrow { public:
    virtual void v00();
    CTCShotDefinitionThrowPredictive(CThing& thing);
};

CTCShotDefinitionThrowPredictive::CTCShotDefinitionThrowPredictive(CThing& thing)
    : CTCShotDefinitionThrow(thing)
{
}
}
