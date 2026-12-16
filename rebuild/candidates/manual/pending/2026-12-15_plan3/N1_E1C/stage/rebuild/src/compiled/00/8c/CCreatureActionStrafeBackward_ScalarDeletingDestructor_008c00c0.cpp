// CCreatureAction_StrafeBackward::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCreatureAction_StrafeBackward's vftable 0x0127FDCC
// Leaf: ??_GCCreatureAction_StrafeBackward@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C00C0, 30 bytes.
// Identity: retail RTTI places 0x008C00C0 in slot 0 of CCreatureAction_StrafeBackward's vftable 0x0127FDCC (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCreatureAction_StrafeBackward@@UAEPAXI@Z` in FableWin; `??_ECCreatureAction_StrafeBackward@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCreatureAction_StrafeBackward::`scalar deleting destructor' in one object, creature_action_register.obj, the object that also holds 0x006F8360's own
//   function ?Clone@CCreatureAction_ScreamerBackOff@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x006F8360 stores CCreatureAction_StrafeBackward's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1C (PLAN3 E1): was ?CCreatureAction_StrafeBackward_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_StrafeBackward@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/6f/CCreatureActionScreamerBackOff_Clone_006f8360.cpp"
