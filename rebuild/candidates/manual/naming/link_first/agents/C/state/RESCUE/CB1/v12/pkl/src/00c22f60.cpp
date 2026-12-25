// PKCTRList<CStreamBuffer>::Find -- the list forwards to its container implementation (+4)
// Leaf: ?Find@?$PKCTRList@UCStreamBuffer@@@@UAEPAUCStreamBuffer@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22F60, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 7 of the abstract table 0x012B3A38.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?Find@?$PKCTRList@VCUnprovenListItem_012b3a38@@@@UAEPAVCUnprovenListItem_012b3a38@@PBV2@@Z.
#include "libpk/PKCTRList.h"

struct CStreamBuffer;

template <class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CStreamBuffer* PKCTRList<CStreamBuffer>::Find(const CStreamBuffer* item);
