// PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::IsKeyEqual -- whether the load message has the sequence number given as the key
// Leaf: ?IsKeyEqual@?$PKCTRMultiKeyedList@UCLoadMessage@@K$1?GetSequence@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30D70, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B4CC0 (CLoadMessageList) and 0x012B4C78, the keyed list below it. Classes: libpk/CLoadMessageList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyEqual_00c30d70@@YG_NPAUA@@PAUB@@@Z.
#include "libpk/CLoadMessageList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::IsKeyEqual(const void* key, const void* item) const;
