// CNavBlockedQuadTreeNode::`scalar deleting destructor'(unsigned int): the deleting destructor in slot 0 of CNavBlockedQuadTreeNode's vftable 0x0129DD3C
// Leaf: ??_GCNavBlockedQuadTreeNode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A7D990, 36 bytes.
// Identity: retail RTTI places 0x00A7D990 in slot 0 of CNavBlockedQuadTreeNode's vftable 0x0129DD3C (rebuild/manifest/rtti-vtables.tsv; ghidra_out/labels_rtti_port_dtors.tsv),
//   and FableWin names the class (the tracker reads this spelling as agree_pdb). The body is scalar (`test byte ptr [esp+4],1`), so the
//   kind is ??_G; retail has no ICF (GOTCHAS 458), so this address is CNavBlockedQuadTreeNode's own copy, not ??_GCANavQuadTreeNode@@UAEPAXI@Z's.
// Option S thin row (owner ruling 2026-11-24; the rtti_conflict route, EXTRA_RULES 2026-12-15): the landed unit 0x00A76900 constructs CNavBlockedQuadTreeNode,
//   stores its vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail's here; it is included
//   below with no code of its own, and compiled with that unit's catalog flags.
// Naming kit K02 (PLAN3): was ??_GCANavQuadTreeNode@@UAEPAXI@Z, a generated copy of another class's deleting destructor
//   (its Leaf line read `(none)`); its row-local class model is gone with it.
#include "../src/compiled/00/a7/CNavBlockedQuadTreeNode_CNavBlockedQuadTreeNode_00a76900.cpp"
