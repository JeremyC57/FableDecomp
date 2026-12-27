// CCreatureAction_KrakenLowAttackInto::FinishAction() -- base FinishAction, then make the low attack loop (loop 0) the owner's current action while the target is alive, else the low attack "out of" action
// Leaf: ?FinishAction@CCreatureAction_KrakenLowAttackInto@?A0x29922355@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00924670, length 175 bytes (+ int3 padding), vtable slot 4 of 0x01290B0C
// (RTTI `?A0x29922355::CCreatureAction_KrakenLowAttackInto`; FableWin.pdb ?FinishAction@CCreatureAction_KrakenLowAttackInto@?A0xe2035276@@UAEXXZ).
// Callees: CCombatActionBase::FinishAction @ 0x00859A20 (first), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PTarget at +0xa8
// in ebx, PCreature at +8), CCreatureAction_KrakenLowAttackLoop::CCreatureAction_KrakenLowAttackLoop(CThingCreatureBase&, CThing&,
// long, bool) @ 0x009255E0 (landed), CCreatureAction_KrakenLowAttackOutOf::CCreatureAction_KrakenLowAttackOutOf(CThingCreatureBase&)
// @ 0x00925680 (landed), CThingCreatureBase::SetCurrentAction @ 0x006644F0, ~CCombatActionBase @ 0x0062E900.
// Shape: the twin of CCreatureAction_KrakenHighAttackInto::FinishAction 0x00924A90 -- an inline two-fetch alive test on PTarget,
// each arm builds its temporary at the frame base inside the SetCurrentAction call.
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
