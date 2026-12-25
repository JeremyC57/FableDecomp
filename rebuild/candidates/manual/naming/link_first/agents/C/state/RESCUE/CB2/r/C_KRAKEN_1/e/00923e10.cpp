// CCreatureAction_KrakenReturnToWater::Initialise() -- base Initialise, add creature mode 0x54 through the owner's mode manager, clear the flag byte +0x10 of the owner's interface-9 component and set the owner's ImmuneToAttack bit
// Leaf: ?Initialise@CCreatureAction_KrakenReturnToWater@?A0x29922355@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00923E10, length 175 bytes (+ int3 padding), vtable slot 12 of 0x012906F4
// (RTTI `?A0x29922355::CCreatureAction_KrakenReturnToWater`; FableWin.pdb ?Initialise@CCreatureAction_KrakenReturnToWater@?A0xe2035276@@UAEXXZ).
// Callees: CCombatActionBase::Initialise @ 0x00857520 (first), CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8,
// address kept in edi), CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0x31 = CTCCreatureModeManager, bit 17 of
// +0x24; then 9, bit 9 of +0x20), CTCCreatureModeManager::AddMode @ 0x0073AE10.
// Shape: both lookups are UNCHECKED accessors (absent arms read the key word); `mov cl ; or cl,40h ; mov` sets the bool
// bit-field CThingAICreature::ImmuneToAttack (bit 6 of +0x1c8; Ego_r.pdb +0x1f8) through a NAMED local (the temporary form adds `add eax,1c8h`).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
