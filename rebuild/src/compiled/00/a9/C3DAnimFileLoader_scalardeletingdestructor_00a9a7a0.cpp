// C3DAnimFileLoader::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of C3DAnimFileLoader's vftable 0x0129E060
// Leaf: ??_GC3DAnimFileLoader@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A9A7A0, 30 bytes.
// Identity: retail RTTI places 0x00A9A7A0 in slot 0 of C3DAnimFileLoader's vftable 0x0129E060 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GC3DAnimFileLoader@@UAEPAXI@Z` in FableWin; `??_EC3DAnimFileLoader@@UAEPAXI@Z` (the vftable-slot alias) in Ego_r.
// Unit: Ego_r and FableWin both list C3DAnimFileLoader::`scalar deleting destructor' in one object, lib_3d_anim_file.obj, the object that also holds 0x00A996D0's own
//   function ??1C3DAnimFileLoader@@UAE@XZ.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x00A996D0 stores C3DAnimFileLoader's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1R2 (PLAN3 E1): was ?C3DAnimFileLoader_scalar_deleting_destructor@@YIPAXPAUC3DAnimFileLoader@@HI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/a9/C3DAnimFileLoader_C3DAnimFileLoader_00a996d0.cpp"
