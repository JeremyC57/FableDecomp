// CTCQuickAccessMenu::GetItemsListUI(long& numItems, NUISystem::CComponent* parent) -- build the quick-access items list: sort the hero's inventory (expressions skipped) into trophies / potions / gifts / produce / others by UI category, count the items, and when any category is non-empty create the list component and add one category entry per tab (gifts checked for a usable target)
// Leaf: ?GetItemsListUI@CTCQuickAccessMenu@@AAEPAVCComponent@NUISystem@@AAJPAV23@@Z
// Flags: /O2 /Oy /W3 /d2inlT59
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006276F0, length 1260 bytes, `ret 8`.
// Callees: CManager::GetInstance @ 0x0041E5F2, CManager::CreateComponent @ 0x0041DB1D, CThing::GetTC<CTCInventory>
//   (expanded, interface 0x11; it calls CVectorMap::LowerBound), NInventory::CTCInventoryBase::GetAllItems @ 0x005BF482,
//   CTCInventoryItem::IsExpression @ 0x005D9830, CTCInventoryItem::GetUIInventoryCategory @ 0x005D96F0, std::vector::push_back
//   (STLport 4.6, _M_insert_overflow out of class), NUISystem::CList::InitialiseOffsets (vtable +0x270),
//   NGameText::CDataBank::GetTextBySymbol @ 0x009C95E0 via CMainGameComponent::Get() @ 0x013B86A0 (PTextBank +0x14),
//   CWideString ctor/dtor/operator= @ 0x0099AED0 / 0x0099B510 / 0x0099B7D0, ConstructItemCategoryList @ 0x00626E40 (same TU).
// Names (PDB): every function, member and class here is spelled from FableWin.pdb / Ego_r.pdb; mangled leaf identical to FableWin.
// Layout: Ego_r.pdb CTCQuickAccessMenu : CTCBase (ParentThing via engine/CTCBase.h); retail CThing interface bitset +0x20 / map +0x44.
// Unit: the body is in the file of ConstructItemCategoryList 0x00626E40, which this function needs visible; the row is that file, on the shared headers. Bytes unchanged.
#include "../src/compiled/00/62/CTCQuickAccessMenu_ConstructItemCategoryList_00626e40.cpp"
