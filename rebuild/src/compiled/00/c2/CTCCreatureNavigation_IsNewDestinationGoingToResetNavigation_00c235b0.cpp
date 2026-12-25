// PKCTRList<CPooledResource>::Add -- the list forwards to its container implementation (+4)
// Leaf: ?Add@?$PKCTRList@VCPooledResource@@@@UAEXPAVCPooledResource@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C235B0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 9 of the abstract table 0x012B3938.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?Add_00c235b0@T@@QAEXH@Z.
#include "libpk/PKCTRList.h"

class CPooledResource;

template <class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CPooledResource>::Add(CPooledResource* item);
