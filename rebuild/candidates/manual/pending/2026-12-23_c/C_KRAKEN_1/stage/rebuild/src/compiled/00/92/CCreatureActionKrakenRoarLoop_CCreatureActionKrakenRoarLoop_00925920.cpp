// CCreatureAction_KrakenRoarLoop::CCreatureAction_KrakenRoarLoop(CThingCreatureBase& creature, long loopNum) -- CCombatActionBase(creature, 150, zeroed CSoundPair), LoopNum, then the combat animation "ROAR_LOOP"
// Leaf: ??0CCreatureAction_KrakenRoarLoop@?A0x29922355@@QAE@AAVCThingCreatureBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00925920, 100 bytes, thiscall, `ret 8`.
// Identity (proven): it stores vtable 0x01291494 (RTTI .?AVCCreatureAction_KrakenRoarLoop@?A0x29922355@@) after the CCombatActionBase constructor 0x00858030; Ego_r.pdb ??0CCreatureAction_KrakenRoarLoop@?A0xe2035276@@QAE@AAVCThingCreatureBase@@J@Z; Ego_r.pdb member LoopNum (the last field; retail +0x114); animation literal 0x012915D8 "ROAR_LOOP".
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030, CCharString::CCharString(
//   const char*, long) 0x0099EBF0, CCombatActionBase::SetCombatAnimation(const CCharString&) 0x008574D0, ~CCharString 0x0099EAE0.
// Shape (family L091): the family L076 constructor with the one-creature base constructor and the member initialiser stored after
//   the vtable (retail +0x114, the class's only own member).
// File: the class is private to one source file: the anonymous namespace of ai_state_group_kraken_attack.obj (Ego_r.pdb; ?A0xe2035276 in Ego_r, FableWin and Ego_d.pdb,
//   ?A0x29922355 in the RTTI of Fable.exe).
// TU: thin row of 0x00923CD0, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/92/CCreatureActionKrakenLowAttackInto_OnAnimationLoaded_00923cd0.cpp"
