// NScript::CPredicate_And<CPredicate_And<CPredicate_And<CPredicate_And<CPredicate_And<CIsThingAlive, CIsThingAlive>, CIsThingAlive>, CIsThingAlive>, CIsThingAlive>, CIsThingAlive>::CPredicate_And(const CPredicate_And<CPredicate_And<CPredicate_And<CPredicate_And<CIsThingAlive, CIsThingAlive>, CIsThingAlive>, CIsThingAlive>, CIsThingAlive>& left, const CIsThingAlive& right) -- copy both operands of an alive-predicate conjunction
// Leaf: ??0?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@QAE@ABV?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@1@ABVCIsThingAlive@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00ef7020, 51 bytes, thiscall, `ret 8`, returns this.
// Identity (proven): it stores the vtable 0x012F6798 (bound ??_7?$CPredicate_And<...> of this nesting depth) and copies the left operand through 0x00EF7060 (the left type's copy constructor) and the right CIsThingAlive at 0x64; Ego_r.pdb holds the (const L&, const R&) constructors of these nestings (e.g. 0x00F70870 for depth 2); callers are the script threads that build `a && b && ...` alive predicates.
// Callees: the left operand's copy constructor 0x00EF7060, CScriptThing(const CScriptThing&) 0x004ABE90 (the right operand's
//   thing; CIsThingAlive's vtable 0x012C32F0).
// Shape (family L145): the base CPredicateBase vtable store is dead; the left copy is an out-of-line call, the right
//   CIsThingAlive's implicit copy is inline around the out-of-line CScriptThing copy.
// TU: thin row of 0x00EF5FF0 (register_scripts.obj); included below with no code of its own.
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCCinemaMan_Main_00ef5ff0.cpp"
