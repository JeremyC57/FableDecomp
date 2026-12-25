// PKCTRList<CStreamBuffer>::Add -- the list forwards to its container implementation (+4)
// Leaf: ?Add@?$PKCTRList@UCStreamBuffer@@@@UAEXPAUCStreamBuffer@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C22FA0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 9 of the abstract table 0x012B3A38.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?Add@?$PKCTRList@VCUnprovenListItem_012b3a38@@@@UAEXPAVCUnprovenListItem_012b3a38@@@Z.
#include "libpk/PKCTRList.h"

struct CStreamBuffer;

template <class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CStreamBuffer>::Add(CStreamBuffer* item);
