// PKCTRList<CStreamSoundBank>::MorphToTree -- hands the call to the container (+4)
// Leaf: ?MorphToTree@?$PKCTRList@VCStreamSoundBank@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C09E50, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 6 of the table 0x012B1C00, and of the two over it, 0x012B1DE0 and 0x012B1C98. Class: libpk/PKCTRList.h.
// Naming (kit C_BANK_CLASS_1, 2026-12-26): the self was ?MorphToTree_00c09e50@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

class CStreamSoundBank;

template<class T> void PKCTRList<T>::MorphToTree()
{
    m_pImpl->MorphToTree(this);
}

template void PKCTRList<CStreamSoundBank>::MorphToTree();
