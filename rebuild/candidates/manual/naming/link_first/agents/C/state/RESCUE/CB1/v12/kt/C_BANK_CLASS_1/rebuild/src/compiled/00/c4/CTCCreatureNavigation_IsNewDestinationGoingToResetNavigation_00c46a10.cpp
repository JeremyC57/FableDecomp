// PKCTRList<SRegionNode>::Find -- the list forwards to its container implementation (+4)
// Leaf: ?Find@?$PKCTRList@USRegionNode@@@@UAEPAUSRegionNode@@PBU2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46A10, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 7 of the abstract table 0x012B7D68.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?Find_00c46a10@T@@QAE_NPAX@Z.
#include "libpk/PKCTRList.h"

struct SRegionNode;

template <class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template SRegionNode* PKCTRList<SRegionNode>::Find(const SRegionNode* item);
