// CGameNavigatorManagerExternalInterface::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CGameNavigatorManagerExternalInterface's vftable 0x01238C58
// Leaf: ??_GCGameNavigatorManagerExternalInterface@@UAEPAXI@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004A9260, 31 bytes.
// Identity: retail RTTI places 0x004A9260 in slot 0 of CGameNavigatorManagerExternalInterface's vftable 0x01238C58 (rebuild/manifest/rtti-vtables.tsv; ghidra_out/labels_rtti_port_dtors.tsv),
//   and Ego_r and FableWin names the class (the tracker reads this spelling as agree_pdb). The body is scalar (`test byte ptr [esp+4],1`), so the
//   kind is ??_G; retail has no ICF (GOTCHAS 458), so this address is CGameNavigatorManagerExternalInterface's own copy, not ??_GCNavigatorManagerExternalInterface@@UAEPAXI@Z's.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict route, EXTRA_RULES 2026-12-15): the landed unit 0x004A6E30 constructs CGameNavigatorManagerExternalInterface,
//   stores its vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here; it is included
//   below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit K02 (PLAN3): was ??_GCNavigatorManagerExternalInterface@@UAEPAXI@Z, a generated copy of another class's deleting destructor
//   (its Leaf line read `ScalarDeletingDestructor`); its row-local class model is gone with it.
#include "../src/compiled/00/4a/CWorld_Init_004a6e30.cpp"
