// CCreatureAction_DragonHoverOutOf::CCreatureAction_DragonHoverOutOf(CThingCreatureBase& owner) -- the combat-action base for owner with action code 250 and the owner's "SWORD_SWING" sound pair, then this class's vtable
// Leaf: ??0CCreatureAction_DragonHoverOutOf@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00953530, 82 bytes, thiscall, `ret 4`, returns this. Vtable 0x01293D0C.
// Identity (proven): it stores vtable 0x01293D0C whose RTTI is .?AVCCreatureAction_DragonHoverOutOf@@; FableWin.pdb ??0CCreatureAction_DragonHoverOutOf@@QAE@AAVCThingCreatureBase@@@Z
//   (donor 0x02BE1EB0); no direct callers (an out-of-line inline COMDAT).
// Callees: CCharString(const char*, long) 0x0099EBF0, CCombatActionBase::GetSoundPair(const CThingCreatureBase&, const
//   CCharString&) 0x008561A0 (protected static `__fastcall`, Ego_r.pdb ?GetSoundPair@CCombatActionBase@@KI?AVCSoundPair@@...),
//   CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) 0x00858030, ~CCharString 0x0099EAE0.
//   Literal 0x0127AC80 "SWORD_SWING".
// Shape (family K041, representative 0x008C38B0): the landed H030 combat-action constructors (e.g. 0x008CA5A0) with the
//   owner-only base constructor: the literal converts to a CCharString temporary first, the CSoundPair comes back through
//   the hidden pointer, the string dies after the base call, then the vtable store.
// Body: written in the class: FableWin.pdb has it in ai_state_group_dragon.obj, straight behind its first user CAIStateGroup_JackDragon::UpdateHover, and the ordinary functions of the class in combat_action_dragon.obj; no call reaches this copy.
// Unit (account C, 2026-12-25): the file of CAIStateGroup_JackDragon::UpdateHover 0x00951FB0, its user, which has the body expanded in place (no code of its own).
#include "../src/compiled/00/94/CAIStateGroupJackDragon_IsTargetOnATower_0094fbb0.cpp"
