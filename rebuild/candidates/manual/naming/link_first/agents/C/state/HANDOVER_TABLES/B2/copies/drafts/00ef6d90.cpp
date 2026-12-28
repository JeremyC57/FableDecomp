// NScript::CPredicate_And<CPredicate_And<CPredicate_And<CIsThingAlive,CIsThingAlive>,CIsThingAlive>,CIsThingAlive>::~CPredicate_And() -- destroy the four-term "all things alive" script predicate: own vtable, the fourth term, then the nested three- and two-term Ands inline, then the CPredicateBase vtable on all three subobjects
// Leaf: ??1?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EF6D90, 70 bytes (+10 int3), __fastcall, `ret`.
// Identity: FableWin.pdb ??1?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@
//   VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UAE@XZ. Vtables: 0x012F6780 = this instantiation (stored by the
//   landed ??_G 0x00EF6E40, which inlines this destructor), 0x012F6628 = the three-term And, 0x012E1B70 = the two-term
//   And, 0x012C2FF4 = NScript::CPredicateBase. The catalog name is right for this row.
// Callees: NScript::CIsThingAlive::~CIsThingAlive @ 0x00E241B0 (out of line, x4).
// Layout (Ego_r.pdb): outer vptr +0x00, middle +0x04, inner +0x08; the four leaves at +0x0C, +0x1C (inner), +0x2C
//   (middle) and +0x3C (outer); 0x4C bytes.
//   CIsThingAlive : CPredicateBase { CScriptThing Thing +0x04 } (16 bytes); CScriptThing {vptr, PImp_Data, PImp_Info}.
// Shape: user-declared virtual destructors at every level, each destroying its right term then its left one; the three
//   inline CPredicateBase destructors' vptr resets merge into one `mov eax,0x012C2FF4` and three stores (+8, +4, +0).
// TU: thin row of 0x00EF5FF0 CCinemaMan::Main (register_scripts.obj), the only unit of Fable.exe that builds these predicates; included below with no code of its own.
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCCinemaMan_Main_00ef5ff0.cpp"
