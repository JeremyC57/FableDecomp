// PKCTRList<CSoundAtmosChannel>::MorphToArray -- hands the call to the container (+4)
// Leaf: ?MorphToArray@?$PKCTRList@VCSoundAtmosChannel@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C151A0, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 5 of the table 0x012B2848, and of the four over it, 0x012B2968, 0x012B28D8, 0x012B4670 and 0x012B46B8. Class: libpk/PKCTRList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?MorphToArray_00c151a0@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

class CSoundAtmosChannel;

template<class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<CSoundAtmosChannel>::MorphToArray();
