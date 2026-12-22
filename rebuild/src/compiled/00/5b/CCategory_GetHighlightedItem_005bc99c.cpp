// NInventory::CCategory::GetSelectedItem() const -- the item type of the selected stack, 0 when none is selected
// Leaf: ?GetSelectedItem@CCategory@NInventory@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC99C, 20 bytes.
// Name: Ego_r.pdb 0x0061F7C5 + FableWin.pdb 0x023637CB. The caller 0x005BCA87 is IsItemSelected. GetHighlightedItem (Ego_r.pdb 0x0061F7B1, just before it) is the
//   neighbour 0x005BC988; this row was landed under that name.
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with 0x005BCA87, whose file holds the body; this row adds no code. Both PDBs put the two in tc_inventory_base.obj.
#include "../src/compiled/00/5b/CTCInventoryBase_IsItemSelected_005bca87.cpp"
