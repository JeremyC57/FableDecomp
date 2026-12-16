// CCombatManager::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCombatManager's vftable 0x01261EB4
// Leaf: ??_GCCombatManager@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F5120, 30 bytes.
// Identity: retail RTTI places 0x006F5120 in slot 0 of CCombatManager's vftable 0x01261EB4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCombatManager@@UAEPAXI@Z` in Ego_r and FableWin; `??_ECCombatManager@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCombatManager::`scalar deleting destructor' in one object, combat_manager.obj, the object that also holds 0x006ED480's own
//   function ??1CCombatManager@@UAE@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x006ED480 stores CCombatManager's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1R2 (PLAN3 E1): was ?ScalarDeletingDestructor@CCombatManager@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/6e/CCombatManager_CCombatManager_006ed480.cpp"
