// PKCTRKeyedList<CDeferredTrigger, unsigned long, &CDeferredTrigger::GetKey>::IsKeyEqual -- whether the deferred trigger has the key given as the key
// Leaf: ?IsKeyEqual@?$PKCTRKeyedList@UCDeferredTrigger@@K$1?GetKey@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F8A0, 20 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 2 of the tables 0x012B23A0 (CDeferredTriggerList) and 0x012B24D0, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?PKCTRList_IsKeyEqual_00c0f8a0@@YG_NPAUT@@0@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsKeyEqual(const void* key, const void* item) const
{
    return *static_cast<const V*>(key) == (static_cast<const T*>(item)->*Getter)();
}

template int PKCTRKeyedList<CDeferredTrigger, unsigned long, &CDeferredTrigger::GetKey>::IsKeyEqual(const void* key, const void* item) const;
