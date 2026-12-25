// CCreatureAction_KrakenRoarInto::FinishAction() -- the creature-action base FinishAction (skipping CCombatActionBase's), then make the roar loop (loop 0) the owner's current action
// Leaf: ?FinishAction@CCreatureAction_KrakenRoarInto@?A0xe2035276@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00924B40, length 72 bytes (+ int3 padding), vtable slot 4 of 0x0129133C
// (RTTI `?A0x29922355::CCreatureAction_KrakenRoarInto`; FableWin.pdb ?FinishAction@CCreatureAction_KrakenRoarInto@?A0xe2035276@@UAEXXZ).
// Callees: CCreatureActionBase::FinishAction @ 0x00694430 (first; a qualified call to the grand-base), CBaseIntelligentPointer::GetPItem
// @ 0x00A01B50 (PCreature at +8, twice), CCreatureAction_KrakenRoarLoop::CCreatureAction_KrakenRoarLoop(CThingCreatureBase&, long)
// @ 0x00925920 (FableWin.pdb ??0...@QAE@AAVCThingCreatureBase@@J@Z), CThingCreatureBase::SetCurrentAction @ 0x006644F0,
// ~CCombatActionBase @ 0x0062E900.
// Shape: the 0x118-byte roar loop temporary sits at the frame base; the owner for the call's `this` is fetched first (edi).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
