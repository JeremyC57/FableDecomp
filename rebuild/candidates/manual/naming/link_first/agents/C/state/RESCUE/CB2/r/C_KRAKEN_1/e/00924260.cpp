// CCreatureAction_KrakenHighAttackLoop::Initialise() -- on the first loop (LoopNum 0) start the kraken's high attack beam and switch on its head tracking; then the base Initialise
// Leaf: ?Initialise@CCreatureAction_KrakenHighAttackLoop@?A0xe2035276@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00924260, length 100 bytes (+ int3 padding), vtable slot 12 of 0x0129107C
// (RTTI `?A0x29922355::CCreatureAction_KrakenHighAttackLoop`; FableWin.pdb ?Initialise@CCreatureAction_KrakenHighAttackLoop@?A0xe2035276@@UAEXXZ).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8), CVectorMap::LowerBound @ 0x0040F020 (inlined
// GetInterface 0xe2 = CTCKraken, bit 2 of the bitset byte at +0x3c), CTCKraken::StartHighAttackBeam @ 0x007FC7D0,
// CCombatActionBase::Initialise @ 0x00857520 (direct base call, last).
// Shape: the UNCHECKED out-parameter lookup in an inline accessor (absent arm reads the key word); the component stays in esi
// for the call and the HeadTrackTarget store.
// Layout: Ego_r.pdb Interrupt / LoopNum +0x12c / +0x130, retail +0x114 / +0x118 (CCombatActionBase is 0x114 in retail; the
// landed ctor 0x00925780 stores its bool and long arguments there); CTCKraken HeadTrackTarget +0x51 (PDB +0x61).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
