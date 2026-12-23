#pragma optimize("s",on)
// CTCSoundAtmosphereVillage::CTCSoundAtmosphereVillage(CThing& thing) -- base CTCSoundAtmosphere(thing) then this class's vtable
// Leaf: ??0CTCSoundAtmosphereVillage@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DCE57, oracle length 24 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCSoundAtmosphere::CTCSoundAtmosphere ; mov dword ptr [esi],offset CTCSoundAtmosphereVillage::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x007F5370; the compiler then stores this class's vtable (0x0124111C, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
// Names: Ego_r.pdb and FableWin.pdb spell both constructors with (CThing&); RTTI of vtable 0x01271DFC, which the base stores, is CTCSoundAtmosphere.

class CThing;

class CTCSoundAtmosphere {
public:
    virtual void v00();
    CTCSoundAtmosphere(CThing& thing);             // 0x007F5370
};

class CTCSoundAtmosphereVillage : public CTCSoundAtmosphere {
public:
    virtual void v00();
    CTCSoundAtmosphereVillage(CThing& thing);
};

CTCSoundAtmosphereVillage::CTCSoundAtmosphereVillage(CThing& thing)
    : CTCSoundAtmosphere(thing)
{
}