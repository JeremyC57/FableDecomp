// PKCTRKeyedList<CSegment, CString, &CSegment::GetName>::TransferAllFrom -- reserves room for both counts, then takes every item out of the source and adds it here
// Leaf: ?TransferAllFrom@?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEXPAV?$PKCTRList@UCSegment@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2DEB0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 16 of the keyed list table 0x012B4788 and of 0x012B47D0, the table of the derived CSegmentList. Class, slot map and evidence: libpk/PKCTRKeyedList.h and libpk/CSegmentFile.h.
// Shape: as the landed text, a member of the keyed list now.
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ?TransferAllFrom@CSegmentList@@UAEXPAV?$PKCTRList@UCSegment@@@@@Z.
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#include "libpk/CSegmentFile.h"

template <class T, class V, const V& (T::*Getter)() const>
void PKCTRKeyedList<T, V, Getter>::TransferAllFrom(PKCTRList<T>* source)
{
    m_pImpl->Reserve(source->GetCount() + m_pImpl->GetCount());
    for (T* item = source->GetFirst(); item; item = source->GetFirst()) {
        source->Remove(item);
        Add(item);
    }
}

template void PKCTRKeyedList<CSegment, CString, &CSegment::GetName>::TransferAllFrom(PKCTRList<CSegment>* source);
