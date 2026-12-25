// CCreatureAction_KrakenHighAttackLoop::FrameUpdate() -- unless already interrupted, finish the action (virtual FinishAction) once the kraken reports its target hit; then the base FrameUpdate
// Leaf: ?FrameUpdate@CCreatureAction_KrakenHighAttackLoop@?A0xe2035276@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009242D0, length 117 bytes (+ int3 padding), vtable slot 56 of 0x0129107C
// (RTTI `?A0x29922355::CCreatureAction_KrakenHighAttackLoop`; FableWin.pdb ?FrameUpdate@CCreatureAction_KrakenHighAttackLoop@?A0xe2035276@@UAEXXZ).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8), CVectorMap::LowerBound @ 0x0040F020 (inlined
// GetInterface 0xe2 = CTCKraken, bit 2 of the bitset byte at +0x3c), CTCKraken::HasTargetBeenHitByKraken @ 0x007FB500, the
// action's virtual FinishAction (slot 4, +0x10), CCombatActionBase::FrameUpdate @ 0x00859D80 (direct base call, last).
// Shape: Interrupt is tested before the lookup and re-read after the bool call (the nested `if (!Interrupt)` guard around
// FinishAction); the UNCHECKED lookup sits in an inline accessor (absent arm reads the key word).
// Layout: Ego_r.pdb Interrupt / LoopNum +0x12c / +0x130, retail +0x114 / +0x118 (landed ctor 0x00925780).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
