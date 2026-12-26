// PKCTRList<CSoundAtmosChannel>::Find -- hands the call to the container (+4)
// Leaf: ?Find@?$PKCTRList@VCSoundAtmosChannel@@@@UAEPAVCSoundAtmosChannel@@PBV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C151C0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 7 of the table 0x012B2848, and of the four over it, 0x012B2968, 0x012B28D8, 0x012B4670 and 0x012B46B8. Class: libpk/PKCTRList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?Find_00c151c0@T@@QAE_NPAX@Z.
#include "libpk/PKCTRList.h"

class CSoundAtmosChannel;

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CSoundAtmosChannel* PKCTRList<CSoundAtmosChannel>::Find(const CSoundAtmosChannel* item);
