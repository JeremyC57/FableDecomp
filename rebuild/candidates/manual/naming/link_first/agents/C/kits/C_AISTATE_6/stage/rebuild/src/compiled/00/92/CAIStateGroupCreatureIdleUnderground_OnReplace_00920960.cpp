// CAIStateGroup_CreatureIdleUnderground::OnReplace() -- make the creature rise up when the group is replaced
// Leaf: ?OnReplace@CAIStateGroup_CreatureIdleUnderground@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00920960, length 48 bytes.
// Callees: CCreatureAction_RiseUp::CCreatureAction_RiseUp(CThingCreatureBase&) @ 0x008BD880,
// CThingCreatureBase::SetCurrentAction(const CCreatureActionBase&) @ 0x006644F0,
// CCombatActionBase::~CCombatActionBase @ 0x0062E900 (the temporary's compiler-generated destructor).
// The creature (PBrain +0x4 -> Creature +0x18) is read once into esi: it is both the
// constructor argument and the object of SetCurrentAction. The action is a temporary in the
// call expression, destroyed after the call; it is the only frame slot (0x118 bytes).
// Thin row: the file of CAIStateGroup_CreatureSeekEnemyUnderground::OnReplace 0x00920DC0 defines this function too and expands it there
//   (both stand in ai_state_group_creature_idle_underground.obj).
#include "../src/compiled/00/92/CAIStateGroupCreatureSeekEnemyUnderground_OnReplace_00920dc0.cpp"
