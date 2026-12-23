// CGlobalDef::`scalar deleting destructor'(unsigned int) -- ~CGlobalDef 0x00458A4F, then operator delete when bit 0 is set
// Leaf: ??_GCGlobalDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00458A33, 28 bytes.
// Identity: slot 0 of CGlobalDef's vftable 0x01234C8C (rebuild/manifest/rtti-vtables.tsv); FableWin.pdb and Ego_r.pdb list it in definition_manager.obj.
// Implicit destructor (EXTRA_RULES 2026-12-19): Ego_r.pdb and FableWin.pdb flag ~CGlobalDef as compiler-generated, so the shared class declares none
//   under FABLE_RETAIL_CGLOBALDEF_DTOR_IMPLICIT and the unit that stores the vftable makes it.
// Option S thin row (owner ruling 2026-11-24): the landed constructor 0x00458994 stores CGlobalDef's vftable, and its unit emits this function with the
//   retail bytes and call targets; it is included below with no code of its own and compiled with that unit's catalog flags.
// Was ?CGlobalDef_ScalarDeletingDestructor@@YIPAXPAXHI@Z, a stand-in.
#include "../src/compiled/00/45/CGlobalDef_CGlobalDef_00458994.cpp"
