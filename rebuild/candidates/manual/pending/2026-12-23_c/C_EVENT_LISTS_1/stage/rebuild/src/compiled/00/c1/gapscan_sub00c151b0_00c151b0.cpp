// PKCTRList<CSoundAtmosChannel>::MorphToTree -- hands the call to the container (+4)
// Leaf: ?MorphToTree@?$PKCTRList@VCSoundAtmosChannel@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C151B0, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 6 of the table 0x012B2848, and of the four over it, 0x012B2968, 0x012B28D8, 0x012B4670 and 0x012B46B8. Class: libpk/PKCTRList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?MorphToTree_00c151b0@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

class CSoundAtmosChannel;

template<class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<CSoundAtmosChannel>::MorphToTree();
