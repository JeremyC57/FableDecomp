// CCreatureAction_KrakenLowChargeLoop::FinishAction() -- base FinishAction; while the target is alive and the kraken has not been hurt during boss phase 2, run the next low charge loop (or the low attack once the def's loop count is reached), otherwise the low attack "out of" action
// Leaf: ?FinishAction@CCreatureAction_KrakenLowChargeLoop@?A0xe2035276@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00924720, 347 bytes (+ int3 padding), vtable slot 4 of 0x012909C4 (RTTI
//   `?A0x29922355::CCreatureAction_KrakenLowChargeLoop`; FableWin.pdb
//   ?FinishAction@CCreatureAction_KrakenLowChargeLoop@?A0xe2035276@@UAEXXZ). Catalog "vfunc_4".
// Callees: CCombatActionBase::FinishAction @ 0x00859A20 (first), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature
//   +8, PTarget +0xa8), CVectorMap::LowerBound @ 0x0040F020 (the inline unchecked GetKraken(), interface 0xe2 = CTCKraken),
//   CCreatureAction_KrakenLowChargeLoop(CThingCreatureBase&, CThing&, long) @ 0x009254C0, CCreatureAction_KrakenLowAttackInto
//   (CThingCreatureBase&, CThing&) @ 0x00925560, CCreatureAction_KrakenLowAttackOutOf(CThingCreatureBase&) @ 0x00925680 (all
//   landed), CThingCreatureBase::SetCurrentAction @ 0x006644F0, ~CCombatActionBase @ 0x0062E900.
// Layout: the landed FrameUpdate 0x00924180 (LoopNum +0x114, StartHealth +0x118, CTCKraken Phase +0x60); the kraken's def
//   pointer at +0xC holds the low charge loop count at +0x3C.
// Shape: the landed siblings 0x00924670 / 0x00924A90 (two-fetch alive test, each arm builds its temporary at the frame
//   base inside the SetCurrentAction call; the charge loop fetches its target into a local first, as retail's fetch order
//   shows); the hurt test is the FrameUpdate one (phase first, then `health < StartHealth`).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
