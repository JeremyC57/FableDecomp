// CCombatActionBase::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCombatActionBase's vftable 0x01259E44
// Leaf: ??_GCCombatActionBase@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062F6F0, 30 bytes.
// Identity: retail RTTI places 0x0062F6F0 in slot 0 of CCombatActionBase's vftable 0x01259E44 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCombatActionBase@@UAEPAXI@Z` in FableWin; `??_ECCombatActionBase@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCombatActionBase::`scalar deleting destructor' in one object, thing_creature_base.obj, the object that also holds 0x0062F3B0's own
//   function ??0CCombatActionBase@@QAE@ABV0@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0062F3B0 stores CCombatActionBase's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1R1 (PLAN3 E1): was ?CCombatActionBase_scalar_deleting_destructor@@YIPAXPAVCCombatActionBase@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/62/CCombatActionBase_CCombatActionBase_0062f3b0.cpp"
