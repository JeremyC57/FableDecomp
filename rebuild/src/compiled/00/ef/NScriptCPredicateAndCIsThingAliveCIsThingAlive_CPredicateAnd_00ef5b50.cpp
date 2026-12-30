// NScript::CPredicate_And<CIsThingAlive,CIsThingAlive>::~CPredicate_And() -- destroy the two-term "both things alive" script predicate: own vtable, the right then the left CIsThingAlive term (out of line), then the CPredicateBase vtable
// Leaf: ??1?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF5B50, 33 bytes (+15 int3), __fastcall, `ret`.
// Identity: FableWin.pdb ??1?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@UAE@XZ. The vtable stored first,
//   0x012E1B70, is this instantiation's (the landed copy ctor 0x00EF5C00 stores it); 0x012C2FF4 is NScript::CPredicateBase.
//   Label correction: the catalog's five-level "~CPredicate_And<...CPredicate_And<CIsThingAlive,CIsThingAlive>...>" is
//   propagated -- one derived vtable store and two leaf calls make this the two-term And.
// Callees: NScript::CIsThingAlive::~CIsThingAlive @ 0x00E241B0 (out of line, x2).
// Layout (Ego_r.pdb): CPredicate_And<P1,P2> : CPredicateBase { P1 Predicate1 +0x04; P2 Predicate2 +0x14 } (0x24 bytes);
//   CIsThingAlive : CPredicateBase { CScriptThing Thing +0x04 } (16 bytes); CScriptThing {vptr, PImp_Data, PImp_Info}.
// Shape: a user-declared virtual destructor (its own vtable store), members destroyed in reverse order (Predicate2 at
//   +0x14, then Predicate1 at +0x04), then the base's inline user destructor resets the vptr to CPredicateBase's vtable.
// TU: thin row of 0x00EF5FF0 (register_scripts.obj); included below with no code of its own.
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCCinemaMan_Main_00ef5ff0.cpp"
