// PKCTRList<CDeferredTrigger>::Reserve -- hands the call to the container (+4)
// Leaf: ?Reserve@?$PKCTRList@UCDeferredTrigger@@@@UAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F360, 8 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 14 of the table 0x012B22C8, and of the two lists over it, 0x012B24D0 and 0x012B23A0. Class: libpk/PKCTRList.h; the item is what the bank's member 0x00C0E9E0 adds to the list.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?Reserve@?$PKCTRList@VCUnprovenListItem_012b22c8@@@@UAEXJ@Z.
#include "libpk/PKCTRList.h"

struct CDeferredTrigger;

template <class T> void PKCTRList<T>::Reserve(long count)
{
    m_pImpl->Reserve(count);
}

template void PKCTRList<CDeferredTrigger>::Reserve(long);