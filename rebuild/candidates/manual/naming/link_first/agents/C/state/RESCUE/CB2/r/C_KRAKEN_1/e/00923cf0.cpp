// CCreatureAction_KrakenRiseUp::Initialise() -- base Initialise, remove creature mode 0x54 through the owner's mode manager, then start the kraken's head effects
// Leaf: ?Initialise@CCreatureAction_KrakenRiseUp@?A0xe2035276@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00923CF0, length 166 bytes (+ int3 padding), vtable slot 12 of 0x01290594
// (RTTI `?A0x29922355::CCreatureAction_KrakenRiseUp`; FableWin.pdb ?Initialise@CCreatureAction_KrakenRiseUp@?A0xe2035276@@UAEXXZ).
// Callees: CCombatActionBase::Initialise @ 0x00857520 (first), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8,
// address kept in edi), CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x31 = CTCCreatureModeManager, bit 17 of the
// bitset dword at +0x24; then 0xe2 = CTCKraken, bit 2 of the byte at +0x3c), CTCCreatureModeManager::RemoveMode @ 0x0073ABA0,
// CTCKraken::StartHeadEffects @ 0x007FBC30 (landed).
// Shape: BOTH lookups are UNCHECKED out-parameter accessors (each absent arm reads the shared key word and still calls).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
