// PKCTRList<CDeferredTrigger>::GetFirst -- hands the call to the container (+4)
// Leaf: ?GetFirst@?$PKCTRList@UCDeferredTrigger@@@@UAEPAUCDeferredTrigger@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F330, 8 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 11 of the table 0x012B22C8, and of the two lists over it, 0x012B24D0 and 0x012B23A0. Class: libpk/PKCTRList.h; the item is what the bank's member 0x00C0E9E0 adds to the list.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?GetFirst@?$PKCTRList@VCUnprovenListItem_012b22c8@@@@UAEPAVCUnprovenListItem_012b22c8@@XZ.
#include "libpk/PKCTRList.h"

struct CDeferredTrigger;

template <class T> T* PKCTRList<T>::GetFirst()
{
    return static_cast<T*>(m_pImpl->GetFirst());
}

template CDeferredTrigger* PKCTRList<CDeferredTrigger>::GetFirst();