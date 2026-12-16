// CClass::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CClass's vftable 0x0129CF60
// Leaf: ??_GCClass@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A379E0, 30 bytes.
// Identity: retail RTTI places 0x00A379E0 in slot 0 of CClass's vftable 0x0129CF60 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCClass@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECClass@@UAEPAXI@Z` (the vftable-slot alias) in Ego_r and FableWin.
// Unit: Ego_r and FableWin both list CClass::`scalar deleting destructor' in one object, lib_class_factory.obj, the object that also holds 0x00A372D0's own
//   function ??0CClass@@QAE@AAVCClassFactory@@K_N@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00A372D0 stores CClass's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit N1_E1A (PLAN3 E1 pilot): was ?CClass_scalar_deleting_destructor@@YIPAXPAVCClass@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/a3/CClass_CClass_00a372d0.cpp"
