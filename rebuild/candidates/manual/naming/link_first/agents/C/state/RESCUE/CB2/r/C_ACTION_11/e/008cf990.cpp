// CCreatureAction_TentacleStrikeLoop::CCreatureAction_TentacleStrikeLoop(CThingCreatureBase&, long) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), StartTick from the argument, Interrupt and StartHealth cleared, own vtable (0x01284EF4)
// Leaf: ??0CCreatureAction_TentacleStrikeLoop@@QAE@AAVCThingCreatureBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CF990, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030
// Label: the manifest says "CCreatureAction_CastBattleCharge" (propagated); the stored vtable 0x01284EF4 belongs to
// CCreatureAction_TentacleStrikeLoop (rtti-vtables.tsv). Members are the Ego_r.pdb names (PDB +0x12c/+0x130/+0x134; retail
// CCombatActionBase is 0x114 bytes, so they sit at +0x114/+0x118/+0x11c). The zero register (ebx) is shared by the sound
// pair and the two cleared members, so StartHealth is written as an integer zero (a float literal would be an immediate).
// `ret 8`: two arguments.
// Naming (NF459, r454b): the constructor takes `CThingCreatureBase&`, ??0CCreatureAction_TentacleStrikeLoop@@QAE@AAVCThingCreatureBase@@J@Z as both PDB name sets (Ego_r + FableWin) spell it (was ??0CCreatureAction_TentacleStrikeLoop@@QAE@PAVCThingCreatureBase@@J@Z); a reference passes the same pointer, so the object is unchanged.
// Unit (account C, 2026-12-25): the file of 0x008CF700, which expands this constructor; it is written in the class, so its object holds this copy too (no code of its own).
#include "../src/compiled/00/8c/CCreatureActionTentacleStrikeInto_FinishAction_008cf700.cpp"
