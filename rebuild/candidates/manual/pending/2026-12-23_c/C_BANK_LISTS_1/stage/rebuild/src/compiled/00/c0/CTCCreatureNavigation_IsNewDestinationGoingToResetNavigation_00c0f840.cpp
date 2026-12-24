// PKCTRKeyedList<CDeferredTrigger, unsigned long, &CDeferredTrigger::GetKey>::FindByKey -- asks the container (+4, its slot 8) for the first deferred trigger with this key
// Leaf: ?FindByKey@?$PKCTRKeyedList@UCDeferredTrigger@@K$1?GetKey@1@QBEABKXZ@@UAEPAUCDeferredTrigger@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0F840, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B23A0 (CDeferredTriggerList) and 0x012B24D0, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?ForwardToMemberVirtual_00c0f840@T@@QAEXH@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CDeferredTrigger* PKCTRKeyedList<CDeferredTrigger, unsigned long, &CDeferredTrigger::GetKey>::FindByKey(const unsigned long& key);
