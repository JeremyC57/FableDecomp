// PKCTRList<CResourceWorld>::Find -- the list forwards to its container implementation (+4)
// Leaf: ?Find@?$PKCTRList@UCResourceWorld@@@@UAEPAUCResourceWorld@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AE50, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 7 of the abstract table 0x012B41D0.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?Find_00c2ae50@T@@QAE_NPAX@Z.
#include "libpk/PKCTRList.h"

struct CResourceWorld;

template <class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CResourceWorld* PKCTRList<CResourceWorld>::Find(const CResourceWorld* item);
