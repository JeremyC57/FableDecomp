// PKCTRList<CStreamBuffer>::Remove -- the list forwards to its container implementation (+4)
// Leaf: ?Remove@?$PKCTRList@UCStreamBuffer@@@@UAEXPAUCStreamBuffer@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22F80, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 8 of the abstract table 0x012B3A38.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?Remove@?$PKCTRList@VCUnprovenListItem_012b3a38@@@@UAEXPAVCUnprovenListItem_012b3a38@@@Z.
#include "libpk/PKCTRList.h"

struct CStreamBuffer;

template <class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CStreamBuffer>::Remove(CStreamBuffer* item);
