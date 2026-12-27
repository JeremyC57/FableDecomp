// PKCTRList<CSoundEvent>::MorphToArray -- the list forwards to its container implementation (+4)
// Leaf: ?MorphToArray@?$PKCTRList@UCSoundEvent@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C23770, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 5 of the abstract table 0x012B39B8.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?MorphToArray_00c23770@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

struct CSoundEvent;

template <class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CSoundEvent>::MorphToArray();
