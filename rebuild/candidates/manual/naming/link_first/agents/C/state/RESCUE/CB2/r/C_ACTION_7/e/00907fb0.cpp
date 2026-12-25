// CCreatureAction_TrollWhackGroundBase::CCreatureAction_TrollWhackGroundBase(CThingCreatureBase& owner, CThingCreatureBase& target) -- the combat-action base for owner and target with action code 150 and an empty sound pair, then this class's vtable
// Leaf: ??0CCreatureAction_TrollWhackGroundBase@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00907FB0, 58 bytes, thiscall, `ret 8`, returns this. Vtable 0x0128E0EC.
// Identity (proven): it stores vtable 0x0128E0EC whose RTTI is .?AVCCreatureAction_TrollWhackGroundBase@@ (bases CCombatActionBase : CCreatureActionBase :
//   CBaseObject : CBaseClass, ghidra_out/rtti_bases.tsv); FableWin.pdb ??0CCreatureAction_TrollWhackGroundBase@@QAE@AAVCThingCreatureBase@@0@Z (donor 0x02B415C0);
//   no direct callers (an out-of-line inline COMDAT).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) 0x00857F30.
// Shape (family K036, representative 0x008AE160): the CSoundPair() temporary's two zero words before the pushes, the base
//   call, the vtable store -- the landed CCreatureAction_CastBattleCharge 0x008CE290 base call without derived members.
// Body: written in the class: FableWin.pdb has it in combat_sequence_troll.obj, straight behind that constructor, and the ordinary functions of the class in combat_action_troll.obj; no call reaches this copy.
// Unit (account C, 2026-12-25): the constructor of CCreatureAction_TrollAngryGroundPound, its first user, which has the body expanded in place (no code of its own).
#include "../src/compiled/00/90/CCreatureActionTrollAngryGroundPound_CCreatureActionTrollAngryGroundPound_00908000.cpp"
