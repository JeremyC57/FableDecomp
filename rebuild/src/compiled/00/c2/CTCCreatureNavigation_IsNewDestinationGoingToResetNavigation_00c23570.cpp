// PKCTRList<CPooledResource>::Find -- the list forwards to its container implementation (+4)
// Leaf: ?Find@?$PKCTRList@VCPooledResource@@@@UAEPAVCPooledResource@@PBV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23570, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 7 of the abstract table 0x012B3938.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?Find_00c23570@T@@QAE_NPAX@Z.
#include "libpk/PKCTRList.h"

class CPooledResource;

template <class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CPooledResource* PKCTRList<CPooledResource>::Find(const CPooledResource* item);
