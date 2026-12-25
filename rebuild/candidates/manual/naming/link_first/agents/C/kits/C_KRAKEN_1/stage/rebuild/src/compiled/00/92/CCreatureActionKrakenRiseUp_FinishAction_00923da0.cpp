// CCreatureAction_KrakenRiseUp::FinishAction() -- set the flag byte +0x10 of the owner's interface-9 component, clear the owner's ImmuneToAttack bit, then the base FinishAction
// Leaf: ?FinishAction@CCreatureAction_KrakenRiseUp@?A0x29922355@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00923DA0, length 100 bytes (+ int3 padding), vtable slot 4 of 0x01290594
// (RTTI `?A0x29922355::CCreatureAction_KrakenRiseUp`; FableWin.pdb ?FinishAction@CCreatureAction_KrakenRiseUp@?A0xe2035276@@UAEXXZ).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8, address CSE'd in ebx), CVectorMap::LowerBound
// @ 0x0040F020 (inlined GetInterface 9 = bit 9 of the bitset dword at +0x20, `test ch,2`), CCombatActionBase::FinishAction
// @ 0x00859A20 (direct base call, last).
// Shape: the UNCHECKED interface-9 accessor (absent arm reads the key word); `and byte ptr [eax+1c8h],0BFh` is a bool bit-field
// cleared in place through a NAMED local (`GetAICreature()->ImmuneToAttack = false` adds `add eax,1c8h` and a byte round trip) (CThingAICreature::ImmuneToAttack, bit 6 of +0x1c8; Ego_r.pdb +0x1f8).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
