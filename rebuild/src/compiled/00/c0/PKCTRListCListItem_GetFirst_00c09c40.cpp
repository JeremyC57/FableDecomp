// PKCTRList<CItem>::GetFirst() -- the list's first item: asks its container implementation (+4) for its first item (container slot 11)
// Leaf: ?GetFirst@?$PKCTRList@UCItem@@@@UAEPAUCItem@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09C40, 8 bytes, thiscall, a tail call: `mov ecx, [ecx+4] ; mov eax, [ecx] ; jmp [eax+0x2c]`;
//   split from the 72-byte gap-scan row 0x00C09C40 (five 8-byte forwarders 16 bytes apart, int3 padding between).
// Identity (descriptive; libpk has no PDB or RTTI): slot 11 of the abstract list vtable 0x012B1BC0 (cell 0x012B1BEC: slots 0..3 _purecall,
//   slot 4 its deleting destructor), the PKCTRList instance whose slot-11 forwarder this copy is; the concrete lists
//   0x012B1B78 (CItemList), 0x012B1C40 (CItemKeyList), 0x012B1D50, 0x012B1D98 inherit it unchanged (their own cells at the same slot). The body reads
//   container slot 11 (+0x2C) of the +4 implementation, the landed PKCContainer_00c17b70 GetFirst; the class family, slot map and
//   name evidence are in libpk/PKCTRList.h. Every list instance has its own copy of the five forwarders 0x2C / 0x30 / 0x24 /
//   0x10 / 0x28 (slots 11..15, 29 instances), byte-identical copies: one template instance per item type.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item type was CListItem, a second model of CItem (libpk/CItem.h).
#include "libpk/PKCTRList.h"

struct CItem;                              // the item type of this list instance: the item CItemList (0x012B1B78)
                                               // holds (landed CCollectAllItems::Visit(CItem*) 0x00C10720, CItemDispatcher::
                                               // RunAllItems 0x00C10400; reloc binding ??0CItemAction@@QAE@PAUCItemDispatcher@@PAUCItem@@@Z)

template <class T> T* PKCTRList<T>::GetFirst()
{
    return static_cast<T*>(m_pImpl->GetFirst());
}

template CItem* PKCTRList<CItem>::GetFirst();