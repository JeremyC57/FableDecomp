// CGlobalDef::~CGlobalDef() -- the compiler's: the members of the global definition in reverse order, then ~CParentDefClassBase
// Leaf: ??1CGlobalDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00458A4F, 88 bytes.
// Identity: CGlobalDef's deleting destructor 0x00458A33, slot 0 of its vftable 0x01234C8C, calls it. FableWin.pdb and Ego_r.pdb both list
//   CGlobalDef::~CGlobalDef in definition_manager.obj, 88 bytes in Ego_r.
// Implicit destructor (EXTRA_RULES 2026-12-19): Ego_r.pdb and FableWin.pdb flag ~CGlobalDef as compiler-generated, so the shared class declares none
//   under FABLE_RETAIL_CGLOBALDEF_DTOR_IMPLICIT and the unit that stores the vftable makes it.
// Option S thin row (owner ruling 2026-11-24): the landed constructor 0x00458994 stores CGlobalDef's vftable, and its unit emits this function with the
//   retail bytes and call targets; it is included below with no code of its own and compiled with that unit's catalog flags.
// Was the free function @CGlobalDef_dtor@4, a stand-in.
#include "../src/compiled/00/45/CGlobalDef_CGlobalDef_00458994.cpp"
