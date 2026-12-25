// PKCTRList<CSoundEvent>::Find -- the list forwards to its container implementation (+4)
// Leaf: ?Find@?$PKCTRList@UCSoundEvent@@@@UAEPAUCSoundEvent@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23790, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 7 of the abstract table 0x012B39B8.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?Find_00c23790@T@@QAE_NPAX@Z.
#include "libpk/PKCTRList.h"

struct CSoundEvent;

template <class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CSoundEvent* PKCTRList<CSoundEvent>::Find(const CSoundEvent* item);
