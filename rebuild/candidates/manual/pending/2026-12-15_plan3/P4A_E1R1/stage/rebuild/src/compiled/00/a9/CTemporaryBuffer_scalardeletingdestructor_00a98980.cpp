// CTemporaryBuffer::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CTemporaryBuffer's vftable 0x0129DFD8
// Leaf: ??_GCTemporaryBuffer@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A98980, 30 bytes.
// Identity: retail RTTI places 0x00A98980 in slot 0 of CTemporaryBuffer's vftable 0x0129DFD8 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GCTemporaryBuffer@@UAEPAXI@Z` in Ego_d (egod_carved_names.tsv); `??_ECTemporaryBuffer@@UAEPAXI@Z` (the vftable-slot alias) in Ego_r and FableWin.
// Unit: Ego_r and FableWin both list CTemporaryBuffer::`scalar deleting destructor' in one object, engine_landscape_background_patch.obj, the object that also holds 0x00A98910's own
//   function ??1CTemporaryBuffer@@UAE@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00A98910 stores CTemporaryBuffer's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1R1 (PLAN3 E1): was ?CTemporaryBuffer_scalar_deleting_destructor@@YIPAXPAUCTemporaryBuffer@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/a9/CTemporaryBuffer_CTemporaryBuffer_00a98910.cpp"
