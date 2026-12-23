// Flags: 
// NInventory::CItem::GetItemThings(std::vector<std::pair<long, long> >& items) const -- when the slot holds items, push its (type, count) pair
// Leaf: ?GetItemThings@CItem@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z
// TU: Option S thin row: the text is in 0x005BF77D; tc_inventory_base.obj in both PDBs.
#include "../src/compiled/00/5b/CTCInventoryBase_GetResurrectionItemInInventory_005bf77d.cpp"
