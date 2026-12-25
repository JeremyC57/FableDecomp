// CCreatureAction_KrakenRiseUp::CCreatureAction_KrakenRiseUp(CThingCreatureBase& creature, CThing& target) -- base CCombatActionBase(creature, target, 0, zeroed CSoundPair) then SetAnimationName("RISE_FROM_SURFACE")
// Leaf: ??0CCreatureAction_KrakenRiseUp@?A0x29922355@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00925330, length 89 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) @ 0x00857F30
// (the five-parameter base constructor), CCharString::CCharString(const char*, long) @ 0x0099EBF0 ("RISE_FROM_SURFACE"
// @ 0x012906D8, -1), CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0 (the manifest's
// "CTCInGameMenu::SetPDef" is a propagated label; every caller passes an animation name, see the landed
// 0x008C0520), CCharString::~CCharString @ 0x0099EAE0.
// Vtable 0x01290594 = `anonymous namespace'::CCreatureAction_KrakenRiseUp (rtti-vtables.tsv), so the manifest module CCombatAction_StabThing is a propagated label and wrong. Action code 0: VC reuses the pair's `xor eax,eax` for the pushed code and sinks the two zero stores below `push ecx ; push eax`.
// Shape: the vtable store is scheduled into the body between the string's argument pushes and its constructor
// call; the string is a named local so the setter argument is re-derived with `lea` (a bare temporary would
// reuse the constructor's eax).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
