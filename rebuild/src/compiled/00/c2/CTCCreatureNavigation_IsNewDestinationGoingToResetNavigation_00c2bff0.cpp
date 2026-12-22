// PKCTRList<CSoundEmitter>::Find -- the list forwards to its container implementation at +4 (container slot 7, the list itself as the comparator)
// Leaf: ?Find@?$PKCTRList@VCSoundEmitter@@@@UAEPAVCSoundEmitter@@PBV2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2BFF0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 7 of the abstract list vtable 0x012B44C8 (slots 0..3 _purecall, slot 4 its deleting destructor 0x00C2C0A0). The item type is
//   that of the landed PKCTRList<CSoundEmitter>::ForEach 0x00C2C0D0 in slot 10 of the same table. Template, slot map and name evidence: libpk/PKCTRList.h.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?Find_00c2bff0@T@@QAE_NPAX@Z.
#include "libpk/PKCTRList.h"

class CSoundEmitter;           // the item type: the landed PKCTRList<CSoundEmitter>::ForEach 0x00C2C0D0 in slot 10 of the same table

template<class T> T* PKCTRList<T>::Find(const T* item)
{
    return static_cast<T*>(m_pImpl->Find(this, item));
}

template CSoundEmitter* PKCTRList<CSoundEmitter>::Find(const CSoundEmitter* item);
