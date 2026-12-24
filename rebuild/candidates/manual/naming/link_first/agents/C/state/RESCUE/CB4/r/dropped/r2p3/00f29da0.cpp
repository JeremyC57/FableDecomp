// CCutsceneDef::`scalar deleting destructor'(unsigned int) -- run the destructor, then free the object when flag bit 0 is set
// Leaf: ??_GCCutsceneDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F29DA0, 30 bytes, thiscall, `ret 4`.
// Identity (proven, chunk c674): slot 0 of CCutsceneDef vtable 0x012FB6E0 (landed CCutsceneDef_Alloc_00f2a0d0.cpp comment says so too); calls 0x00F29DC0.
// Callees: CCutsceneDef::~CCutsceneDef 0x00F29DC0 (??1CCutsceneDef@@UAE@XZ), operator delete 0x00BFE9BC.
// Unit (2026-12-24): the class's own unit, whose constructor 0x00F29D00 stores the class table. That object emits this function with retail's bytes; no code of its own.
#include "../src/compiled/00/f2/CCutsceneDef_CCutsceneDef_00f29d00.cpp"
