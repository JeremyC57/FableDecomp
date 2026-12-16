// CCreatureActionHeroJump::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureActionHeroJump's vftable 0x012766A4
// Leaf: ??_GCCreatureActionHeroJump@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085BC20, 30 bytes.
// Identity: retail RTTI places 0x0085BC20 in slot 0 of CCreatureActionHeroJump's vftable 0x012766A4 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureActionHeroJump@@UAEPAXI@Z` in FableWin; `??_ECCreatureActionHeroJump@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureActionHeroJump::`scalar deleting destructor' in one object, creature_action_hero_movement.obj, the object that also holds 0x0085BC80's own
//   function ?Clone@CCreatureActionHeroJump@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0085BC80 stores CCreatureActionHeroJump's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CCreatureActionHeroJump_scalar_deleting_destructor@@YIPAXPAVCCreatureActionHeroJump@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/85/CCreatureActionHeroJump_Clone_0085bc80.cpp"
