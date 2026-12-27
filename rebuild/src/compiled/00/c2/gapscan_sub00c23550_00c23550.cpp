// PKCTRList<CPooledResource>::MorphToArray -- the list forwards to its container implementation (+4)
// Leaf: ?MorphToArray@?$PKCTRList@VCPooledResource@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23550, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 5 of the abstract table 0x012B3938.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?MorphToArray_00c23550@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

class CPooledResource;

template <class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CPooledResource>::MorphToArray();
