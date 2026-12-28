// NScript::CPredicate_And::Clone() const -- copy the 6-term `alive && alive && ...` script predicate into a new heap object (`new CPredicate_And(*this)`)
// Leaf: ?Clone@?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@V?$CPredicate_And@VCIsThingAlive@NScript@@V12@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@VCIsThingAlive@2@@NScript@@UBEPAVCPredicateBase@2@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF7160, 119 bytes, thiscall, plain `ret`; operator new 0x00BFEA1A (0x74 bytes).
// Instantiation: NScript::CPredicate_And<CPredicate_And<CPredicate_And<CPredicate_And<CPredicate_And<CIsThingAlive, CIsThingAlive>, CIsThingAlive>, CIsThingAlive>, CIsThingAlive>, CIsThingAlive>.
// Identity (proven): slot 1 (Clone) of the RTTI-less predicate vtable 0x012F6798 [operator(), Clone, scalar deleting dtor], stored by the landed (left, right) ctor 0x00EF7020 of this nesting;
//   the Clone member of these nestings is in Ego_r.pdb (?Clone@?$CPredicate_And@...@NScript@@UBEPAVCPredicateBase@2@XZ, one per depth).
// Label: the manifest's "sub_00ef7160" is a gap-scan placeholder.
// Callees: operator new 0x00BFEA1A, CScriptThing::CScriptThing(const CScriptThing&) 0x004ABE90, the three-term copy ctor 0x00EF6F40.
// Layout: vptr, Left +0x04, Right after it; CIsThingAlive = {vptr 0x012C32F0, CScriptThing +4} (0x10 bytes).
// Shape: the nested five- and four-term copies are inline (vtables 0x012F678C at +4, 0x012F6780 at +8), the three-term copy is the out-of-line 0x00EF6F40, then the three last terms inline. The CPredicateBase vtable stores are dead. The copy constructor is `__forceinline`: with a plain inline one VC7.1 calls the nested copy out of line from Clone.
// TU: thin row of 0x00EF5FF0 (register_scripts.obj); included below with no code of its own.
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCCinemaMan_Main_00ef5ff0.cpp"
