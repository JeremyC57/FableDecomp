// PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::FindByKey -- asks the container (+4, its slot 8) for the first driver index node with this index
// Leaf: ?FindByKey@?$PKCTRKeyedList@USDriverIndexNode@@K$1?GetKey@1@QBEABKXZ@@UAEPAUSDriverIndexNode@@ABK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3AF20, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B5578 (CDriverIndexList) and 0x012B5530, the keyed list below it. Classes: libpk/CIndexNodeLists.h, libpk/PKCTRKeyedList.h.
// Naming (kit C_PKLISTS_2, 2026-12-25): the self was ?ForwardToMemberVirtual_00c3af20@T@@QAEXH@Z.
#include "libpk/CIndexNodeLists.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template SDriverIndexNode* PKCTRKeyedList<SDriverIndexNode, unsigned long, &SDriverIndexNode::GetKey>::FindByKey(const unsigned long& key);
