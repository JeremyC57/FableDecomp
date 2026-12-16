// CCombatAction_GenericBreakOffDrain::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CCombatAction_GenericBreakOffDrain's vftable 0x0125BF6C
// Leaf: ??_GCCombatAction_GenericBreakOffDrain@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00690E10, 30 bytes.
// Identity: retail RTTI places 0x00690E10 in slot 0 of CCombatAction_GenericBreakOffDrain's vftable 0x0125BF6C (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCCombatAction_GenericBreakOffDrain@@UAEPAXI@Z` in FableWin; `??_ECCombatAction_GenericBreakOffDrain@@UAEPAXI@Z` (the vftable-slot alias) in Ego_d (egod_carved_names.tsv).
// Unit: Ego_r and FableWin both list CCombatAction_GenericBreakOffDrain::`scalar deleting destructor' in one object, input_process_paralysed.obj, the object that also holds 0x00690E30's own
//   function ?Clone@CCombatAction_GenericBreakOffDrain@@UBEPAVCCreatureActionBase@@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00690E30 stores CCombatAction_GenericBreakOffDrain's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CCombatAction_GenericBreakOffDrain_scalar_deleting_destructor@@YIPAXPAVCCombatAction_GenericBreakOffDrain@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/69/CCombatActionGenericBreakOffDrain_Clone_00690e30.cpp"
