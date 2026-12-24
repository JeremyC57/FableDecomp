// PKCTRList<CDeferredTrigger>::Add -- hands the call to the container (+4)
// Leaf: ?Add@?$PKCTRList@UCDeferredTrigger@@@@UAEXPAUCDeferredTrigger@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F310, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 9 of the table 0x012B22C8, and of the two lists over it, 0x012B24D0 and 0x012B23A0. Class: libpk/PKCTRList.h; the item is what the bank's member 0x00C0E9E0 adds to the list.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?Add_00c0f310@T@@QAEXH@Z.
#include "libpk/PKCTRList.h"

struct CDeferredTrigger;

template<class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CDeferredTrigger>::Add(CDeferredTrigger* item);
