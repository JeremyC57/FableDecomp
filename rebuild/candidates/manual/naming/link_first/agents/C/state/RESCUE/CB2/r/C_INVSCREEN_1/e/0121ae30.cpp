// `dynamic initializer for 'CTCInventoryItem::MostRecentInventoryItemDef'' -- the static (0x013B8C18) has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121AE30, 12 bytes: `push 0x01229060 ; call _atexit ; pop ecx ; ret`.
// Name: Ego_r.pdb tc_inventory_item.obj and FableWin.pdb have `dynamic initializer for 'CTCInventoryItem::MostRecentInventoryItemDef''; the landed exit destructor 0x01229060 names the same static (kit E4_INVSTAT_1; was g_CStatic_01229060_01229060).
// Shape: the variable is defined in the row of its exit destructor; the compiler writes both functions from that definition.
// Pick-any: ??1?$CDefPointer@$$CBVCInventoryItemDef@@@@QAE@XZ -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the copy of the included row 0x01229060 (EXTRA_RULES 2026-12-18 pick-any debt)
#include "../src/compiled/01/22/StaticDestruction_DestroysCachedItemDef_01229060.cpp"
