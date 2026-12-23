// CItemAction::CItemAction(CItemDispatcher* dispatcher, CItem* item) -- keeps the two pointers
// Leaf: ??0CItemAction@@QAE@PAUCItemDispatcher@@PAUCItem@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1EE00, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Its only caller, CItemDispatcher::RunAllItems 0x00C10400, builds the object with itself and the item and calls CItemAction::Run 0x00C1F480 on it.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the self was ?StoreMembersReturnThis_00c1ee00@T@@QAEPAU1@HH@Z, a generated link-only stand-in.
#include "libpk/CItemList.h"

CItemAction::CItemAction(CItemDispatcher* dispatcher, CItem* item)
    : m_pDispatcher(dispatcher)
    , m_pItem(item)
{
}
