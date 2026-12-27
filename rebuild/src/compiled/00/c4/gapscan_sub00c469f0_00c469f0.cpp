// PKCTRList<SRegionNode>::MorphToArray -- the list forwards to its container implementation (+4)
// Leaf: ?MorphToArray@?$PKCTRList@USRegionNode@@@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C469F0, 12 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 5 of the abstract table 0x012B7D68.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?MorphToArray_00c469f0@T@@QAEXXZ.
#include "libpk/PKCTRList.h"

struct SRegionNode;

template <class T> void PKCTRList<T>::MorphToArray()
{
    m_pImpl->MorphToArray(this);
}

template void PKCTRList<SRegionNode>::MorphToArray();
