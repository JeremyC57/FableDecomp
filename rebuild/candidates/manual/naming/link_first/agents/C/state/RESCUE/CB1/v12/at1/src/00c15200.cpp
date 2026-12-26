// PKCTRList<CSoundAtmosChannel>::Add -- hands the call to the container (+4)
// Leaf: ?Add@?$PKCTRList@VCSoundAtmosChannel@@@@UAEXPAVCSoundAtmosChannel@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C15200, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 9 of the table 0x012B2848, and of the four over it, 0x012B2968, 0x012B28D8, 0x012B4670 and 0x012B46B8. Class: libpk/PKCTRList.h.
// Naming (kit C_EVENT_LISTS_1, 2026-12-23): the self was ?Add_00c15200@T@@QAEXH@Z.
#include "libpk/PKCTRList.h"

class CSoundAtmosChannel;

template<class T> void PKCTRList<T>::Add(T* item)
{
    m_pImpl->Add(this, item);
}

template void PKCTRList<CSoundAtmosChannel>::Add(CSoundAtmosChannel* item);
