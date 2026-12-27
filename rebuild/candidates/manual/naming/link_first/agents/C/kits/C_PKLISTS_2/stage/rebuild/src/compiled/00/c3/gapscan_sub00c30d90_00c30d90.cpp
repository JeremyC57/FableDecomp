// PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::IsKeyLess -- whether the key is below the load message's sequence number
// Leaf: ?IsKeyLess@?$PKCTRMultiKeyedList@UCLoadMessage@@K$1?GetSequence@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C30D90, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B4CC0 (CLoadMessageList) and 0x012B4C78, the keyed list below it. Classes: libpk/CLoadMessageList.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?PKCTRList_IsKeyLess_00c30d90@@YGHPAUA@@PAUB@@@Z.
#include "libpk/CLoadMessageList.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CLoadMessage, unsigned long, &CLoadMessage::GetSequence>::IsKeyLess(const void* key, const void* item) const;
