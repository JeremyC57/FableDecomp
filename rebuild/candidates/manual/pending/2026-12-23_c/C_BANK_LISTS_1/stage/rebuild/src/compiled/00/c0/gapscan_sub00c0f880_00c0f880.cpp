// PKCTRKeyedList<CDeferredTrigger, unsigned long, &CDeferredTrigger::GetKey>::IsLess -- whether the first deferred trigger's key is below the second's (unsigned)
// Leaf: ?IsLess@?$PKCTRKeyedList@UCDeferredTrigger@@K$1?GetKey@1@QBEABKXZ@@UBEHPBX0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F880, 19 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 1 of the tables 0x012B23A0 (CDeferredTriggerList) and 0x012B24D0, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?PKCTRList_IsLess_00c0f880@@YGHPAUT@@0@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
int PKCTRKeyedList<T, V, Getter>::IsLess(const void* a, const void* b) const
{
    return (static_cast<const T*>(a)->*Getter)() < (static_cast<const T*>(b)->*Getter)();
}

template int PKCTRKeyedList<CDeferredTrigger, unsigned long, &CDeferredTrigger::GetKey>::IsLess(const void* a, const void* b) const;
