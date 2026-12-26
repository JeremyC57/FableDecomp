// PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>::FindByKey -- asks the container (+4, its slot 8) for the first region node with this key
// Leaf: ?FindByKey@?$PKCTRKeyedList@USRegionNode@@USRegionLookupKey@@$1?GetKey@1@QBEABU2@XZ@@UAEPAUSRegionNode@@ABUSRegionLookupKey@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C46C20, 21 bytes.
// Identity: descriptive, libpk has no PDB or RTTI. Slot 17 of the tables 0x012B7DF8 (CRegionNodeList) and 0x012B7DB0, the keyed list below it. Classes: libpk/CRegionNodeList.h, libpk/PKCTRKeyedList.h.
// Naming (kit R1_LIST_CLASSES, 2026-12-24): the self was ?ForwardToMemberVirtual_00c46c20@T@@QAEXH@Z.
#include "libpk/CRegionNodeList.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template SRegionNode* PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>::FindByKey(const SRegionLookupKey& key);
