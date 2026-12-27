// `dynamic initializer for 'CTCInventoryItem::MostRecentInventoryItemDef'' -- the static (0x013B8C18) has nothing to construct at run time; registers its exit destructor with atexit
// Leaf: _$E1
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0121AE30, 12 bytes: `push 0x01229060 ; call _atexit ; pop ecx ; ret`. Name: FableWin.pdb 0x03FE0750, Ego_r.pdb 0x0100DCE0
//   (tc_inventory_item.obj).
// Shape: the variable is defined in the file of its exit destructor; the compiler writes both functions from that definition.
#include "../src/compiled/01/22/StaticDestruction_DestroysCachedItemDef_01229060.cpp"
