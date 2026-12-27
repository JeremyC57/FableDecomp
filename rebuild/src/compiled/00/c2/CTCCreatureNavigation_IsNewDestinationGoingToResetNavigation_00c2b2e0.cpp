// PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::FindByKey -- asks the container (+4, its slot 8) for the first sound resource with this number
// Leaf: ?FindByKey@?$PKCTRKeyedList@UCSoundResource@@K$1?GetNumber@1@QBEABKXZ@@UAEPAUCSoundResource@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B2E0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B4268 (CResourceSoundList) and 0x012B4388, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?ForwardToMemberVirtual_00c2b2e0@T@@QAEXH@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CSoundResource* PKCTRKeyedList<CSoundResource, unsigned long, &CSoundResource::GetNumber>::FindByKey(const unsigned long& key);
