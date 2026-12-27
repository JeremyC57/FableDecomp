// Leaf: ??0CCreatureAction_NymphTeleportOutOfLimbo@@QAE@AAVCThingCreatureBase@@PBVC3DVector@@@Z
// CCreatureAction_NymphTeleportOutOfLimbo::CCreatureAction_NymphTeleportOutOfLimbo(CThingCreatureBase&, const C3DVector*) -- base CCombatActionBase(owner, 150, zeroed CSoundPair), own vtable (0x01282A04), the destination at +0x114 copied from the argument or, when it is null, from the owner's position
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CA860, length 96 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030, CThing::GetPosition @ 0x004C73D0 (thiscall, no arguments; returns the position by pointer).
// Shape: the null test of the vector argument straddles the vtable store (init-list member after the base), the three floats are copied one register each.
// TU: thin row of 0x008CA780, whose file holds the four constructors of these classes, as combat_action_nymph.obj does in both PDBs. No code of its own.
#include "../src/compiled/00/8c/CCreatureActionNymphTeleportLimboBase_CCreatureActionNymphTeleportLimboBase_008ca780.cpp"
