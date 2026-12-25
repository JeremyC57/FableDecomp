// PKCTRList<CCodaPlayback>::MorphToArray -- the list forwards to its container implementation (+4)
// Leaf: ?MorphToArray@?$PKCTRList@UCCodaPlayback@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23880, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 5 of the abstract table 0x012B39F8.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?MorphToArray_00c23880@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

struct CCodaPlayback;

template <class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CCodaPlayback>::MorphToArray();
