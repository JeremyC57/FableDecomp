// NScript::CPredicate_And<CPredicate_And<CIsThingAlive,CIsThingAlive>,CIsThingAlive>::~CPredicate_And() -- destroy the three-term "all things alive" script predicate: own vtable, the third CIsThingAlive term, then the nested two-term And inline (its vtable, its right and left terms), then the CPredicateBase vtable on both subobjects
// Leaf: ??1?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF6D50, 55 bytes (+9 int3), __fastcall, `ret`.
// Identity: FableWin.pdb ??1?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@UAE@XZ.
//   Vtables: 0x012F6628 = this instantiation (the landed copy ctor 0x00EF6F40 stores it), 0x012E1B70 = the nested
//   CPredicate_And<CIsThingAlive,CIsThingAlive>, 0x012C2FF4 = NScript::CPredicateBase. Label correction: the catalog's
//   five-level name is propagated -- two derived vtable stores and three leaf calls make this the three-term And.
// Callees: NScript::CIsThingAlive::~CIsThingAlive @ 0x00E241B0 (out of line, x3).
// Layout (Ego_r.pdb): vptr +0x00; Predicate1 = CPredicate_And<CIsThingAlive,CIsThingAlive> +0x04 (its vptr +0x04, terms
//   +0x08 and +0x18); Predicate2 = CIsThingAlive +0x28 (0x38 bytes).
//   CIsThingAlive : CPredicateBase { CScriptThing Thing +0x04 } (16 bytes); CScriptThing {vptr, PImp_Data, PImp_Info}.
// Shape: user-declared virtual destructors at every And level; Predicate2 (+0x28) goes first, then the nested And's inline
//   destructor (its vtable store at +0x04, its terms +0x18 and +0x08); the two inline CPredicateBase destructors reset
//   +0x04 and +0x00 (two immediate stores).
// TU: thin row of 0x00EF5FF0 CCinemaMan::Main (register_scripts.obj), the only unit of Fable.exe that builds these predicates; included below with no code of its own.
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCCinemaMan_Main_00ef5ff0.cpp"
