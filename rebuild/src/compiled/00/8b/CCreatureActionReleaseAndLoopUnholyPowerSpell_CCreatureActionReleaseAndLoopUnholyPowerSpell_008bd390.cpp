// CCreatureAction_ReleaseAndLoopUnholyPowerSpell::CCreatureAction_ReleaseAndLoopUnholyPowerSpell(CThingCreatureBase&) -- builds the "ST_RELEASE_LOOP_UNHOLY_POWER" name, runs the inlined base CCreatureAction_BuildUpUnholyPowerSpell(owner, name) (CCombatActionBase(owner, 150, zeroed CSoundPair), vtable 0x0127EE44, SetAnimationName), destroys the name, installs this class's vtable (0x0127F0EC)
// Leaf: ??0CCreatureAction_ReleaseAndLoopUnholyPowerSpell@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BD390, length 94 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030, CCombatActionBase::SetCombatAnimation @ 0x008574D0, CCharString::~CCharString @ 0x0099EAE0.
// Shape: the name comes from an inline helper returning it by value (built into the frame before the base call, address re-derived for SetAnimationName, destroyed after it); the two vtable stores bracket the inlined intermediate body. Class names from rtti-vtables.tsv.
// Unit (account C, 2026-12-25): the file of the base constructor 0x008BD2E0; Ego_r.pdb and FableWin.pdb have both in creature_action_will.obj.
#include "../src/compiled/00/8b/CCreatureActionBuildUpUnholyPowerSpell_CCreatureActionBuildUpUnholyPowerSpell_008bd2e0.cpp"
