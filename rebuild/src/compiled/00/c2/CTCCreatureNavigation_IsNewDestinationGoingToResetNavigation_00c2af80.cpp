// PKCTRList<CGridCursor>::Remove -- the list forwards to its container implementation at +4 (container slot 6, the list itself first)
// Leaf: ?Remove@?$PKCTRList@UCGridCursor@@@@UAEXPAUCGridCursor@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2AF80.
// Identity (descriptive; libpk has no PDB or RTTI): slot 8 of the abstract list vtable 0x012B4210 (slots 0..3 _purecall, slot 4 its deleting destructor 0x00C2B010). The item type is
//   that of the landed PKCTRList<CGridCursor>::ForEach 0x00C2B180 in slot 10 of the same table. Template, slot map and name evidence: libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?Remove_00c2af80@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z.
#include "libpk/PKCTRList.h"

struct CGridCursor;           // the item type: the landed PKCTRList<CGridCursor>::ForEach 0x00C2B180 in slot 10 of the same table

template<class T> void PKCTRList<T>::Remove(T* item)
{
    m_pImpl->Remove(this, item);
}

template void PKCTRList<CGridCursor>::Remove(CGridCursor* item);
