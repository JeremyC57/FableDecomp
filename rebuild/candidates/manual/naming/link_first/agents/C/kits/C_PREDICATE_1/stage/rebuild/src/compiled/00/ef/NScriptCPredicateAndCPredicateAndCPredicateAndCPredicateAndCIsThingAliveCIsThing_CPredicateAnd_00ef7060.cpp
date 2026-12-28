// NScript::CPredicate_And<CPredicate_And<CPredicate_And<CPredicate_And<CIsThingAlive,CIsThingAlive>,CIsThingAlive>,CIsThingAlive>,CIsThingAlive>::CPredicate_And(const CPredicate_And&)
// -- implicit copy constructor of the five-term script predicate: own vtable, the nested four-term
// predicate copied inline (its vtable, the three-term predicate by a call @ 0x00EF6F40, its fourth term), then the fifth term
// Leaf: ??0?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF7060, length 78 bytes (+ int3 padding).
// Callees: the three-term copy constructor @ 0x00EF6F40, CScriptThing::CScriptThing(const CScriptThing&) @ 0x004ABE90 (x2).
// Vtables (script module, no RTTI): 0x012F678C = this instantiation, 0x012F6780 = the nested four-term predicate (its copy
// @ 0x00EF6FE0 is expanded here), 0x012C32F0 = CIsThingAlive.
// Names: FableWin.pdb and Ego_d.pdb have this constructor and its vtable by these names.
// Layout: vptr, nested predicate +0x04 (0x4c bytes), CIsThingAlive +0x50 (0x60 bytes).
// Caller here: its constructor of six terms 0x00EF7020, which CCinemaMan::Main calls.
// TU: thin row of 0x00EF5FF0 CCinemaMan::Main (register_scripts.obj, jonathan_test_scripts.hpp); included below with no code of its own.
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCCinemaMan_Main_00ef5ff0.cpp"
