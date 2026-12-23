// PKCTRList<CItem>::MorphToArray -- the list forwards to its container implementation (+4): container slot 2 (+0x08) with the list as the comparator
// Leaf: ?MorphToArray@?$PKCTRList@UCItem@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09BC0, `mov eax,ecx ; mov ecx,[eax+4] ; mov edx,[ecx] ; push eax ; call [edx+8] ; ret`, 12 bytes.
// Identity (descriptive; libpk has no PDB or RTTI): slot 5 of PKCTRList<CItem>'s abstract vtable 0x012B1BC0 (stored by its
//   constructor 0x00C09DE0; slot 4 its deleting destructor 0x00C09E00, slot 11 the landed GetFirst 0x00C09C40), inherited unchanged
//   by the concrete lists 0x012B1B78 (CItemList), 0x012B1C40 (CItemKeyList), 0x012B1D50, 0x012B1D98. The member is the libpk/PKCTRList.h slot-5
//   forwarder (slot map there); body as the landed instance 0x00C22F40 of the same member. Was a shared gap-scan stand-in.
// Naming (kit NE3_ITEM_LISTS_1, 2026-12-23): the item type was CListItem, a second model of CItem (libpk/CItem.h).
#include "libpk/PKCTRList.h"

struct CItem;                              // the item type of this list instance (as the landed forwarders 0x00C09C40 .. 0x00C09C80)

template<class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CItem>::MorphToArray();
