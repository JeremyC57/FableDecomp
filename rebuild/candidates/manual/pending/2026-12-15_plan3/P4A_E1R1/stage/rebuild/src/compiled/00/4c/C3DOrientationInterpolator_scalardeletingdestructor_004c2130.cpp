// C3DOrientationInterpolator::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of C3DOrientationInterpolator's vftable 0x01239824
// Leaf: ??_GC3DOrientationInterpolator@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C2130, 30 bytes.
// Identity: retail RTTI places 0x004C2130 in slot 0 of C3DOrientationInterpolator's vftable 0x01239824 (rebuild/manifest/rtti-vtables.tsv). The body is scalar
//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: `??_GC3DOrientationInterpolator@@UAEPAXI@Z` in Ego_r; `??_EC3DOrientationInterpolator@@UAEPAXI@Z` (the vftable-slot alias) in FableWin.
// Unit: Ego_r and FableWin both list C3DOrientationInterpolator::`scalar deleting destructor' in one object, tc_graphic_appearance.obj, the object that also holds 0x004BE4E0's own
//   function ?Draw@CTCGraphicAppearance@NGraphicAppearance@@QAEXABVCEnginePrimitivePrepareInfo@@@Z.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed
//   unit 0x004BE4E0 stores C3DOrientationInterpolator's vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit P4A_E1R1 (PLAN3 E1): was ?ScalarDeletingDestructor@C3DOrientationInterpolator@@QAEPAXI@Z, a stand-in model of the deleting destructor
//   (its Leaf line read `(none)`); the row-local model is gone with it.
#include "../src/compiled/00/4b/NGraphicAppearanceCTCGraphicAppearance_Draw_004be4e0.cpp"
