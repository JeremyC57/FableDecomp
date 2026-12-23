// NInventory::CTCInventoryBase::GetAllItems(std::vector<std::pair<long,long> >& items) const -- appends every category's items (type, count) to `items`
// Leaf: ?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BF482, length 33 bytes; size TU (rotated loop entered by `jmp` to the test).
// Name: Ego_r.pdb 0x00622624 and FableWin.pdb 0x0236809E.
// Callee: CCategory::GetAllItemsInCategory 0x005BF2C6. Shape: a pointer walk over Categories (+0x20) with `last` re-read every iteration.
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with CTCInventoryBase::GetResurrectionItemInInventory 0x005BF77D, whose file holds the body; this row adds
//   no code. Both PDBs put the four functions of the chain in tc_inventory_base.obj, one after the other.
#include "../src/compiled/00/5b/CTCInventoryBase_GetResurrectionItemInInventory_005bf77d.cpp"
