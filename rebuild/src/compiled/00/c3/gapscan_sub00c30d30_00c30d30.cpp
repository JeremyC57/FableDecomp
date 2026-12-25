// PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::IsEqual -- whether the two are one object
// Leaf: ?IsEqual@?$PKCTRMultiKeyedList@UCLoadMessage@@K$1?GetSequence@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30D30, 18 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 0 of the tables 0x012B4CC0 (CLoadMessageList) and 0x012B4C78, the keyed list below it. Classes: libpk/CLoadMessageList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsEqual_00c30d30@@YG_NPAX0@Z.
#include "libpk/CLoadMessageList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsEqual(const void* a, const void* b) const
{
    return a == b;
}

template int PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::IsEqual(const void* a, const void* b) const;
