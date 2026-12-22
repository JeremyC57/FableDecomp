// PKCTRKeyedList<CSegment, CString, &CSegment::GetName>::FindByKey -- asks the container implementation (+4, its slot 8) for the item with this key
// Leaf: ?FindByKey@?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEPAUCSegment@@ABVCString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2DF20.
// Identity (descriptive; libpk has no PDB or RTTI): slot 17 of the keyed list table 0x012B4788. Class, slot map and evidence: libpk/PKCTRKeyedList.h and libpk/CSegmentFile.h.
// Shape: `this` goes first as the comparator, then the key address.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?ForwardToMemberVirtual_00c2df20@T@@QAEXH@Z.
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#include "libpk/CSegmentFile.h"

template <class T, class V, const V& (T::*Getter)() const>
T* PKCTRKeyedList<T, V, Getter>::FindByKey(const V& key)
{
    return static_cast<T*>(m_pImpl->FindByKey(this, &key));
}

template CSegment* PKCTRKeyedList<CSegment, CString, &CSegment::GetName>::FindByKey(const CString& key);
