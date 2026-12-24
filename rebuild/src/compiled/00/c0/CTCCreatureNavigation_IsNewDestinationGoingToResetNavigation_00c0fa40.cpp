// PKCTRKeyedList<CDriverGroup, unsigned long, &CDriverGroup::GetNumber>::FindByKey -- asks the container (+4, its slot 8) for the first driver group with this number
// Leaf: ?FindByKey@?$PKCTRKeyedList@UCDriverGroup@@K$1?GetNumber@1@QBEABKXZ@@UAEPAUCDriverGroup@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C0FA40, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B23F0 (CDriverGroupList) and 0x012B2518, the keyed list below it. Class: libpk/PKCTRKeyedList.h; item, key and list: libpk/CStreamSoundBank.h.
// Naming (kit C_BANK_LISTS_1, 2026-12-23): the self was ?ForwardToMemberVirtual_00c0fa40@T@@QAEXH@Z.
#define FABLE_RETAIL_BANK_LISTS
#include "libpk/CStreamSoundBank.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CDriverGroup* PKCTRKeyedList<CDriverGroup, unsigned long, &CDriverGroup::GetNumber>::FindByKey(const unsigned long& key);
