// PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::IsKeyLess -- whether the key is below the ambient trigger's due time
// Leaf: ?IsKeyLess@?$PKCTRMultiKeyedList@VCAmbientTrigger@@K$1?GetTime@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C47A90, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 3 of the tables 0x012B7F88 (CAmbientTriggerList) and 0x012B7EF8, the keyed list below it. Classes: libpk/CAmbientTriggerLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?PKCTRList_IsKeyLess_00c47a90@@YGHPAUA@@PAUB@@@Z.
#include "libpk/CAmbientTriggerLists.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRMultiKeyedList<T, V, Getter>::IsKeyLess(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) < (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>::IsKeyLess(const void* key, const void* item) const;
