// CCombatAction_GenericResponseToDecapitation::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCombatAction_GenericResponseToDecapitation's vftable 0x0125AD94
// Leaf: ??_GCCombatAction_GenericResponseToDecapitation@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066A710, 30 bytes.
// Identity: retail RTTI places 0x0066A710 in slot 0 of CCombatAction_GenericResponseToDecapitation's vftable 0x0125AD94 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCombatAction_GenericResponseToDecapitation@@UAEPAXI@Z` in FableWin; `??_ECCombatAction_GenericResponseToDecapitation@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCombatAction_GenericResponseToDecapitation::`scalar deleting destructor' in one object, thing_creature_base.obj, the object that also holds 0x0066A780's own
//   function ?Clone@CCombatAction_GenericResponseToDecapitation@@EBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x0066A780 stores CCombatAction_GenericResponseToDecapitation's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1B (PLAN3 E1): was ?CCombatAction_GenericResponseToDecapitation_scalar_deleting_destructor@@YIPAXPAVCCombatAction_GenericResponseToDecapitation@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/66/CCombatActionGenericResponseToDecapitation_Clone_0066a780.cpp"
