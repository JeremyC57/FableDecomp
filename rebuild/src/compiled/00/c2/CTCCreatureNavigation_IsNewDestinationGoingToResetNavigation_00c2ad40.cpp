// PKCTRList<CSoundResource>::Find -- the list forwards to its container implementation (+4)
// Leaf: ?Find@?$PKCTRList@UCSoundResource@@@@UAEPAUCSoundResource@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AD40, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 7 of the abstract table 0x012B4190.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?Find_00c2ad40@T@@QAE_NPAX@Z.
#include "libpk/PKCTRList.h"

struct CSoundResource;

template <class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CSoundResource* PKCTRList<CSoundResource>::Find(const CSoundResource* item);
