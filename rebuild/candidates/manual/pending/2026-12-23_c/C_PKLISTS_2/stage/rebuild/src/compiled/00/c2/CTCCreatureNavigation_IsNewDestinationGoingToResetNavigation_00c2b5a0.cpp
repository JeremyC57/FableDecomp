// PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::FindByKey -- asks the container (+4, its slot 8) for the first resource entry with this owner
// Leaf: ?FindByKey@?$PKCTRMultiKeyedList@UCResourceWorld@@PAX$1?GetOwner@1@QBEABQAXXZ@@UAEPAUCResourceWorld@@ABQAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2B5A0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B42F8 (CResourceOwnerIndex) and 0x012B4418, the keyed list below it. Classes: libpk/CResourceLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?ForwardToMemberVirtual_00c2b5a0@T@@QAEXH@Z.
#include "libpk/CResourceLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRMultiKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CResourceWorld* PKCTRMultiKeyedList<CResourceWorld, void*, &CResourceWorld::GetOwner>::FindByKey(void* const& key);
