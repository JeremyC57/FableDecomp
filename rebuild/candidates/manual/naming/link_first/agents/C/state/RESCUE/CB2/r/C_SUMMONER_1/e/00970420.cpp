// CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerChargeSuccess(CThingCreatureBase& owner, CThing& target) -- the combat-action base for owner and target with action code 150 and an empty sound pair, then this class's vtable
// Leaf: ??0CCreatureAction_SummonerChargeSuccess@?A0x0ef6cb01@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00970420, 58 bytes, thiscall, `ret 8`, returns this. Vtable 0x0129733C.
// Identity (proven): it stores vtable 0x0129733C whose RTTI is .?AVCCreatureAction_SummonerChargeSuccess@?A0xe09fd86b@@ (bases CCombatActionBase : CCreatureActionBase :
//   CBaseObject : CBaseClass, ghidra_out/rtti_bases.tsv); FableWin.pdb ??0CCreatureAction_SummonerChargeSuccess@?A0x0ef6cb01@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (donor 0x00995290);
//   only caller CAIStateGroup_SummonerCharge::Update 0x0096FF10 (landed); the class lives in that file's anonymous namespace.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30.
// Shape (family K036, representative 0x008AE160): the CSoundPair() temporary's two zero words before the pushes, the base
//   call, the vtable store -- the landed CCreatureAction_CastBattleCharge 0x008CE290 base call without derived members.
// File: the class is private to one source file: the anonymous namespace of ai_state_group_summoner_lightning_attack.obj (Ego_r.pdb; ?A0x0ef6cb01 in Ego_r, FableWin and
//   Ego_d.pdb, ?A0xe09fd86b in the RTTI of Fable.exe).
// TU: thin row of 0x00970240, which holds the functions of the namespace. No code of its own.
#include "../src/compiled/00/97/CCreatureActionSummonerLightningIdle_CCreatureActionSummonerLightningIdle_00970240.cpp"
