// NInventory::CItem::GetItemThings(std::vector<std::pair<long, long> >& items) const -- when the slot holds items, push its (type, count) pair
// Leaf: ?GetItemThings@CItem@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BF03C, length 36 bytes, `ret 4`.
// Name: Ego_r.pdb 0x006225D9 and FableWin.pdb 0x0236006F.
// Callee: vector<pair<long, long> >::push_back 0x005947B6. Shape: the EBP frame with the 8-byte pair at [ebp-8], `jle`, `leave`.
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with CTCInventoryBase::GetResurrectionItemInInventory 0x005BF77D, whose file holds the body; this row adds
//   no code. Both PDBs put the four functions of the chain in tc_inventory_base.obj, one after the other.
#include "../src/compiled/00/5b/CTCInventoryBase_GetResurrectionItemInInventory_005bf77d.cpp"
