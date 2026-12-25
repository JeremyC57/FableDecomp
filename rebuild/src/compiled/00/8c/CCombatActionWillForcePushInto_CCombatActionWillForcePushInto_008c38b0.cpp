// CCombatAction_WillForcePushInto::CCombatAction_WillForcePushInto(CThingCreatureBase& owner) -- the combat-action base for owner with action code 150 and the owner's "SWORD_SWING" sound pair, then this class's vtable
// Leaf: ??0CCombatAction_WillForcePushInto@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C38B0, 82 bytes, thiscall, `ret 4`, returns this. Vtable 0x012804FC.
// Identity (proven): it stores vtable 0x012804FC whose RTTI is .?AVCCombatAction_WillForcePushInto@@; FableWin.pdb ??0CCombatAction_WillForcePushInto@@QAE@AAVCThingCreatureBase@@@Z
//   (donor 0x02A10D00); only caller CCombatAction_StrikeResponseMazeDoForcePush::FinishAction 0x008C2810 (landed).
// Callees: CCharString(const char*, long) 0x0099EBF0, CCombatActionBase::GetSoundPair(const CThingCreatureBase&, const
//   CCharString&) 0x008561A0 (protected static `__fastcall`, Ego_r.pdb ?GetSoundPair@CCombatActionBase@@KI?AVCSoundPair@@...),
//   CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030, ~CCharString 0x0099EAE0.
//   Literal 0x0127AC80 "SWORD_SWING".
// Body: written in the class: FableWin.pdb and Ego_r.pdb have it in combat_action_rival_heroes.obj, and 0x00974110 of ai_state_group_jack_of_blades_stage1.obj has it expanded in place.
// Unit (account C, 2026-12-25): CAIStateGroup_JackOfBladesBase::Summon 0x00974110, which has the body expanded in place and whose object makes this function (no code of its own).
#include "../src/compiled/00/97/CAIStateGroupJackOfBladesBase_Summon_00974110.cpp"
