// PKCTRList<CDeferredTrigger>::MorphToArray -- hands the call to the container (+4)
// Leaf: ?MorphToArray@?$PKCTRList@UCDeferredTrigger@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F2B0, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 5 of the table 0x012B22C8, and of the two lists over it, 0x012B24D0 and 0x012B23A0. Class: libpk/PKCTRList.h; the item is what the bank's member 0x00C0E9E0 adds to the list.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?MorphToArray_00c0f2b0@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

struct CDeferredTrigger;

template<class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CDeferredTrigger>::MorphToArray();
