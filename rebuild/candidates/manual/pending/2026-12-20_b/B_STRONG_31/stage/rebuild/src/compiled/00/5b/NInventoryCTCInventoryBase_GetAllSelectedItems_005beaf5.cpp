// NInventory::CTCInventoryBase::GetAllSelectedItems(std::vector<long>& items) const -- refill items with each category's selected item, in
//   category order
// Leaf: ?GetAllSelectedItems@CTCInventoryBase@NInventory@@IBEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BEAF5, 98 bytes, `ret 4`; size-optimised TU with frame pointer.
// Name (NF90, q11185): Ego_r.pdb 0x006213AB ?GetAllSelectedItems@CTCInventoryBase@NInventory@@IBEXAAV?$vector@JV?$allocator@J@std@@@std@@@Z
//   (protected const), right after GetBoughtPrice 0x00621385 (= retail 0x005BEAD5 -> 0x005BEAF5); the landed caller
//   CTCInventoryClothing::SetUpSelectedClothes 0x005B4795 already binds exactly this protected spelling. The old row defined the public QBE form.
// Callees: vector<long>::erase(first, last) 0x00440590 (clear() expanded to the out-of-line range erase), CCategory::GetSelectedItem
//   0x005BC99C (Ego_r.pdb / FableWin.pdb, public const; was bound as the neighbour GetHighlightedItem), vector<long>::push_back 0x00485FF3 (out of line; the item homed in a local).
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with CTCInventoryBase::OnSerialise 0x005BFD5E, whose file holds the body; this row adds no code.
//   Both PDBs put the two in tc_inventory_base.obj.
#include "../src/compiled/00/5b/NInventoryCTCInventoryBase_OnSerialise_005bfd5e.cpp"
