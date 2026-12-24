// PKCTRList<CDeferredTrigger>::Find -- hands the call to the container (+4)
// Leaf: ?Find@?$PKCTRList@UCDeferredTrigger@@@@UAEPAUCDeferredTrigger@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F2D0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 7 of the table 0x012B22C8, and of the two lists over it, 0x012B24D0 and 0x012B23A0. Class: libpk/PKCTRList.h; the item is what the bank's member 0x00C0E9E0 adds to the list.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?Find_00c0f2d0@T@@QAE_NPAX@Z.
#include "libpk/PKCTRList.h"

struct CDeferredTrigger;

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CDeferredTrigger* PKCTRList<CDeferredTrigger>::Find(const CDeferredTrigger* item);
