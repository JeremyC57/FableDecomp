// CCreatureAction_KrakenLowPoseInto::FinishAction() -- base FinishAction, then make the low charge loop (loop 0) the owner's current action while the target is alive, else the low attack "out of" action
// Leaf: ?FinishAction@CCreatureAction_KrakenLowPoseInto@?A0xe2035276@@UAEXXZ
// Grade: RELOCATION_MATCH -- retry wave 2 (sec4): the target's dead test through CThing::IsDead() const (Ego_r.pdb
//   ?IsDead@CThing@@QBE_NXZ, a bool over the +0x91 bit) resolves the &PTarget edi / ebx register tie (shrink-wrapped push ebx).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00924880, length 172 bytes (+ int3 padding), vtable slot 4 of 0x01290854
// (RTTI `?A0x29922355::CCreatureAction_KrakenLowPoseInto`; FableWin.pdb ?FinishAction@CCreatureAction_KrakenLowPoseInto@?A0xe2035276@@UAEXXZ).
// Callees: CCombatActionBase::FinishAction @ 0x00859A20 (first), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PTarget at +0xa8
// in edi, PCreature at +8), CCreatureAction_KrakenLowChargeLoop::CCreatureAction_KrakenLowChargeLoop(CThingCreatureBase&, CThing&,
// long) @ 0x009254C0 (landed), CCreatureAction_KrakenLowAttackOutOf::CCreatureAction_KrakenLowAttackOutOf(CThingCreatureBase&)
// @ 0x00925680 (landed), CThingCreatureBase::SetCurrentAction @ 0x006644F0, ~CCombatActionBase @ 0x0062E900.
// Shape: as 0x00924A90 with a three-argument loop constructor (one `push 0`; ebx is pushed only inside the alive arm).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
