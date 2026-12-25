// PKCTRList<CSoundControl>::Find -- the list forwards to its container implementation (+4)
// Leaf: ?Find@?$PKCTRList@VCSoundControl@@@@UAEPAVCSoundControl@@PBV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23680, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 7 of the abstract table 0x012B3978.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?Find_00c23680@T@@QAE_NPAX@Z.
#include "libpk/PKCTRList.h"

class CSoundControl;

template <class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CSoundControl* PKCTRList<CSoundControl>::Find(const CSoundControl* item);
