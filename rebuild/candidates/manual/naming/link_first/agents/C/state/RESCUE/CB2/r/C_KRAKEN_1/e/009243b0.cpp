// CCreatureAction_KrakenHighAttackOutOf::Initialise() -- end the kraken's attack beam, then the base Initialise
// Leaf: ?Initialise@CCreatureAction_KrakenHighAttackOutOf@?A0xe2035276@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009243B0, length 101 bytes (+ int3 padding), vtable slot 12 of 0x012911DC
// (RTTI `?A0x29922355::CCreatureAction_KrakenHighAttackOutOf`; FableWin.pdb ?Initialise@CCreatureAction_KrakenHighAttackOutOf@?A0xe2035276@@UAEXXZ).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8), CVectorMap::LowerBound @ 0x0040F020 (inlined
// GetInterface 0xe2 = CTCKraken, bit 2 of the bitset byte at +0x3c), CTCKraken::EndAttackBeam @ 0x007FC800 (landed),
// CCombatActionBase::Initialise @ 0x00857520 (direct base call, last).
// Shape: the UNCHECKED out-parameter lookup in an inline accessor (absent arm reads the key word); VC duplicates the two-call
// tail into both arms. The class adds no members (sizeof 0x114, ctor 0x00925820).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
