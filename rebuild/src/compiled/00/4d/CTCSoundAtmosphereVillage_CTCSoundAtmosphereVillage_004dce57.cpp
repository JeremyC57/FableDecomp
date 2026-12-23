// CTCSoundAtmosphereVillage::CTCSoundAtmosphereVillage(CThing& thing) -- base CTCSoundAtmosphere(thing) then this class's vtable
// Leaf: ??0CTCSoundAtmosphereVillage@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DCE57, oracle length 24 bytes.
//
// Retail bytes:  push esi ; push dword ptr [esp+8] ; mov esi,ecx ; call CTCSoundAtmosphere::CTCSoundAtmosphere ; mov dword ptr [esi],offset CTCSoundAtmosphereVillage::`vftable' ; mov eax,esi ; pop esi ; ret 4
// One-argument constructor of a polymorphic class that only forwards the argument to its base
// constructor @ 0x007F5370; the compiler then stores this class's vtable (0x0124111C, named
// through rtti-vtables.tsv) and returns `this`. One of 68 bodies of this shape.
// Names: Ego_r.pdb and FableWin.pdb spell both constructors with (CThing&); RTTI of vtable 0x01271DFC, which the base stores, is CTCSoundAtmosphere.
// TU (strong-copy rows, 2026-12-23): Option S, one compiland with 0x004DCE88, the class's deleting destructor, whose file holds the constructor inline and
//   emits it beside the class table; this row adds no code.
#include "../src/compiled/00/4d/CTCSoundAtmosphereVillage_scalardeletingdestructor_004dce88.cpp"
