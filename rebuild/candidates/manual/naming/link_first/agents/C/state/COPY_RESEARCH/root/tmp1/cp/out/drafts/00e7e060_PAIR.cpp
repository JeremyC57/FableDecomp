// NScript::CPredicate_And::Clone() const -- CPredicate_And<CIsThingAlive, CIsVariableFalse>: a new heap copy of the and-predicate (0 when the allocation fails)
// Leaf: ?Clone@?$CPredicate_And@VCIsThingAlive@NScript@@VCIsVariableFalse@2@@NScript@@UBEPAVCPredicateBase@2@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E7E060, 68 bytes, thiscall, plain `ret` (virtual slot 1).
// Identity (proven): RTTI-less vtables 0x012EA430 (CPredicate_And<CIsThingAlive, CIsVariableFalse>: operator() 0x00E7DE30,
//   Clone 0x00E7E060, ??_E 0x00E7DFE0) and 0x012EA43C (CIsVariableFalse: operator() 0x00E7DDD0, Clone 0x00E7DDE0,
//   destructor 0x00E7DE10), both stored by the landed CPredicate_And<CIsThingAlive, CIsVariableFalse>::CPredicate_And 0x00E7E020
//   (FableWin.pdb ??0?$CPredicate_And@VCIsThingAlive@NScript@@VCIsVariableFalse@2@@NScript@@QAE@...); predicate slots are
//   operator(), Clone, destructor (the landed CIsThingConscious rows 0x00CDDAB0 / 0x00CDDAE0). Ego_r.pdb has
//   ??RCIsVariableFalse@NScript@@UBE_NXZ, ?Clone@CIsVariableFalse@NScript@@UBEPAVCPredicateBase@2@XZ and
//   ?Clone@?$CPredicate_And@VCIsThingAlive@NScript@@VCIsVariableFalse@2@@NScript@@UBEPAVCPredicateBase@2@XZ.
// Layout (Ego_r.pdb): CIsVariableFalse {vptr; const bool* Variable +4} (8 bytes); CIsThingAlive {vptr 0x012C32F0;
//   CScriptThing Thing +4} (16 bytes); CPredicate_And<P1, P2> {vptr; P1 +4; P2 +0x14} (0x1c bytes).
// Callees: scalar operator new 0x00BFEA1A (0x1c bytes), CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90.
// Shape: the implicit copy constructors inlined: the and-predicate's vtable 0x012EA430 first, then CIsThingAlive's
//   0x012C32F0 with the out-of-line Thing copy, then CIsVariableFalse's 0x012EA43C and Variable.
// TU: thin row of 0x00E7C8E0 CFisherman::Main (register_scripts.obj), the only user of this predicate; included below with no code of its own.
#include "../src/compiled/00/e7/NScriptCVFishermanScriptCFisherman_Main_00e7c8e0.cpp"
