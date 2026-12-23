// NInventory::CCategory::GetAllItemsInCategory(std::vector<std::pair<long, long> >& items) const -- append every non-empty slot's (type, count) pair
// Leaf: ?GetAllItemsInCategory@CCategory@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BF2C6, length 39 bytes, `ret 4`.
// Name: Ego_r.pdb 0x006225FD and FableWin.pdb 0x02363D71.
// Callee: CItem::GetItemThings 0x005BF03C. The slot test reads CItem +0x04 (`cmp dword ptr [esi+4],0`).
// TU (strong-copy rows, 2026-12-22): Option S, one compiland with CTCInventoryBase::GetResurrectionItemInInventory 0x005BF77D, whose file holds the body; this row adds
//   no code. Both PDBs put the four functions of the chain in tc_inventory_base.obj, one after the other.
#include "../src/compiled/00/5b/CTCInventoryBase_GetResurrectionItemInInventory_005bf77d.cpp"
