// PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::FindByKey -- asks the container (+4, its slot 8) for the first ambient event with this due time
// Leaf: ?FindByKey@?$PKCTRMultiKeyedList@VCAmbientEvent@@K$1?GetDueTime@1@QBEABKXZ@@UAEPAVCAmbientEvent@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C45360, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B7CA0 (CAmbientEventList) and 0x012B7C10, the keyed list below it. Classes: libpk/CAmbientEventList.h, libpk/PKCTRKeyedList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?ForwardToMemberVirtual_00c45360@T@@QAEXH@Z.
#include "libpk/CAmbientEventList.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CAmbientEvent* PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>::FindByKey(const unsigned long& key);
