// PKCTRList<CQueuedEvent>::Remove(CQueuedEvent* item) -- take the item out of the container implementation (+4, its slot 6)
// Leaf: ?Remove@?$PKCTRList@UCQueuedEvent@@@@UAEXPAUCQueuedEvent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F2F0, thiscall, `ret 4`.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of the list tables 0x012b22c8, 0x012b23a0, 0x012b24d0; slot 10 of the same tables, 0x00C0F8E0, is landed as PKCTRList<CQueuedEvent>::ForEach.
//   Slot order and method names: libpk/PKCTRList.h. Was the generated link-only name Remove_00c0f2f0.
#include "libpk/PKCTRList.h"

struct CQueuedEvent;

template <class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CQueuedEvent>::Remove(CQueuedEvent* item);
