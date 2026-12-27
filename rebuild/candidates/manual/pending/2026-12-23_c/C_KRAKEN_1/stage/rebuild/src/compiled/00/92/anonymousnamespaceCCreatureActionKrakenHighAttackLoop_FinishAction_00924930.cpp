// CCreatureAction_KrakenHighAttackLoop::FinishAction() -- creature-action FinishAction; while the target is alive and loops remain, run the next high attack loop (an early finish jumps to the last two loops and marks it interrupted; entering them ends the beam and stops head tracking), otherwise the high attack "out of" action
// Leaf: ?FinishAction@CCreatureAction_KrakenHighAttackLoop@?A0x29922355@@UAEXXZ
// Grade: RELOCATION_MATCH -- retry wave 2 (sec4): IsTargetAlive's dead test through CThing::IsDead() const (Ego_r.pdb
//   ?IsDead@CThing@@QBE_NXZ, the bool keeps retail's mov cl,1 ; test cl,dl).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00924930, 344 bytes (+ int3 padding), vtable slot 4 of 0x0129107C (RTTI
//   `?A0x29922355::CCreatureAction_KrakenHighAttackLoop`; FableWin.pdb
//   ?FinishAction@CCreatureAction_KrakenHighAttackLoop@?A0xe2035276@@UAEXXZ). Catalog "vfunc_4".
// Callees: CCreatureActionBase::FinishAction @ 0x00694430 (first: the combat base's override is skipped), GetPItem
//   @ 0x00A01B50, LowerBound @ 0x0040F020 (the inline unchecked GetKraken(), interface 0xe2; the kraken is homed in the key
//   word), CTCKraken::EndAttackBeam @ 0x007FC800, CCreatureAction_KrakenHighAttackLoop(CThingCreatureBase&, CThing&, long,
//   bool) @ 0x00925780, CCreatureAction_KrakenHighAttackOutOf(CThingCreatureBase&) @ 0x00925820 (landed),
//   CThingCreatureBase::SetCurrentAction @ 0x006644F0, ~CCombatActionBase @ 0x0062E900.
// Layout: Ego_r.pdb CCreatureActionBase TotalTime +0x10 / FramesRunning +0x1C; the landed FrameUpdate 0x009242D0
//   (Interrupt +0x114, LoopNum +0x118); CKrakenDef HighStrikeAttackLoops +0x44; CTCKraken HeadTrackTarget +0x51 (PDB +0x61).
// Shape: the loop limit is read into a local before the alive test; the target is fetched into a local before the
//   SetCurrentAction call (retail's fetch order), as the twin 0x00924720.
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
