// CCreatureAction_KrakenHighAttackLoop::Clone() const -- new CCreatureAction_KrakenHighAttackLoop(*this): the implicit copy constructor inline (CCombatActionBase copy, vtable, Interrupt, LoopNum)
// Leaf: ?Clone@CCreatureAction_KrakenHighAttackLoop@?A0xe2035276@@UBEPAVCCreatureActionBase@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00925E40, 71 bytes, thiscall, plain `ret`.
// Identity (proven): vtable 0x0129107C slot 11 (the Clone slot; 0x012910A8 is this function's only reference), RTTI
//   .?AVCCreatureAction_KrakenHighAttackLoop@?A0x29922355@@ (rtti-vtables.tsv; anonymous namespace of the kraken TU), and the
//   body stores that same vtable into the copy. Ego_r.pdb / FableWin.pdb
//   ?Clone@CCreatureAction_KrakenHighAttackLoop@?A0xe2035276@@UBEPAVCCreatureActionBase@@XZ (donor hash); retail spelling
//   ?Clone@CCreatureAction_KrakenHighAttackLoop@?A0x29922355@@UBEPAVCCreatureActionBase@@XZ. RTTI base: CCombatActionBase
//   (: CCreatureActionBase), so the base copy is ??0CCombatActionBase@@QAE@ABV0@@Z 0x0062F3B0 (bound so). It allocates
//   0x11C bytes = Ego_r 0x134 less the CCombatActionBase shrink (0x12C -> 0x114). The manifest label "vfunc_11" is the
//   slot number only.
// Callees: operator new 0x00BFEA1A, CCombatActionBase::CCombatActionBase(const CCombatActionBase&) 0x0062F3B0.
// Layout: Ego_r.pdb members Interrupt (bool, retail +0x114: `mov al` byte copy) and LoopNum (long, retail +0x118); the
//   landed constructor 0x00925780 (`(CThingCreatureBase&, CThing&, long, bool)`, Ego_r ??0..@@QAE@AAVCThingCreatureBase@@AAVCThing@@J_N@Z)
//   stores the long argument at +0x118 and the bool at +0x114, i.e. LoopNum and Interrupt.
// Shape (family K037): `return new X(*this);` with X's implicit copy constructor inlined; null-tested allocation. The class
//   is defined in `namespace { }` (the vftable store references Clone, so the virtual body is emitted; leaf by prefix).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
