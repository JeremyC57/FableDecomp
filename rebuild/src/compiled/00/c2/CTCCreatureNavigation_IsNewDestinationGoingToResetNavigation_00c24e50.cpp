// PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::FindByKey -- asks the container (+4, its slot 8) for the first sound control with this index
// Leaf: ?FindByKey@?$PKCTRKeyedList@VCSoundControl@@K$1??_9@$BA@AE@@UAEPAVCSoundControl@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C24E50, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B3F10 (CSoundControlList) and 0x012B3C40, the keyed list below it. Classes: libpk/CSoundEventLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?ForwardToMemberVirtual_00c24e50@T@@QAEXH@Z.
#include "libpk/CSoundEventLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CSoundControl* PKCTRKeyedList<CSoundControl, unsigned long, &CSoundControl::GetIndexSlot>::FindByKey(const unsigned long& key);
