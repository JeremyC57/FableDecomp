// PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::FindByKey -- asks the container (+4, its slot 8) for the first sample index node with this index
// Leaf: ?FindByKey@?$PKCTRKeyedList@USSampleIndexNode@@K$1?GetKey@1@QBEABKXZ@@UAEPAUSSampleIndexNode@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3B4B0, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B5650 (CSampleIndexList) and 0x012B5608, the keyed list below it. Classes: libpk/CIndexNodeLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_1, 2026-12-25): the self was ?ForwardToMemberVirtual_00c3b4b0@T@@QAEXH@Z.
#include "libpk/CIndexNodeLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template SSampleIndexNode* PKCTRKeyedList<SSampleIndexNode, unsigned long, &SSampleIndexNode::GetKey>::FindByKey(const unsigned long& key);
