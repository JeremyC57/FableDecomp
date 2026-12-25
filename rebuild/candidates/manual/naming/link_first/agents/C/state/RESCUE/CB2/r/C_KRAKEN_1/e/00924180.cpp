// CCreatureAction_KrakenLowChargeLoop::FrameUpdate() -- when the owner lost health since the charge started while the kraken is in boss phase 2, flag the kraken's head as hit and finish the action (virtual FinishAction); then the base FrameUpdate
// Leaf: ?FrameUpdate@CCreatureAction_KrakenLowChargeLoop@?A0x29922355@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00924180, length 126 bytes (+ int3 padding), vtable slot 56 of 0x012909C4
// (RTTI `?A0x29922355::CCreatureAction_KrakenLowChargeLoop`; FableWin.pdb ?FrameUpdate@CCreatureAction_KrakenLowChargeLoop@?A0xe2035276@@UAEXXZ).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8, twice: its address is CSE'd in ebx),
// CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0xe2 = CTCKraken, bit 2 of the bitset byte at +0x3c), the action's
// virtual FinishAction (slot 4, +0x10), CCombatActionBase::FrameUpdate @ 0x00859D80 (direct base call, last).
// Shape: the kraken is fetched first into a named local (UNCHECKED lookup in an inline accessor, absent arm reads the key word);
// `health < StartHealth` loads the owner's health first (`fcomp ; test ah,5 ; jp` = ordered less), then the phase test.
// Layout: Ego_r.pdb LoopNum / StartHealth +0x12c / +0x130, retail +0x114 / +0x118 (the landed ctor 0x009254C0 copies the owner's
// +0xb4 health into +0x118); CTCKraken HeadHasBeenHit +0x52 and Phase +0x60 (PDB +0x62 / +0x70).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
