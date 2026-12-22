// PKCTRKeyedList<CSegment, CString, &CSegment::GetName>::~PKCTRKeyedList -- nothing to release: the store of the base table 0x012B1AB0 (CTypedListBase) is all that is left
// Leaf: ??1?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2DDE0.
// Identity (descriptive; libpk has no PDB or RTTI): destructor called by slot 4 (0x00C2DFC0) of the keyed list table 0x012B4788. Class, slot map and evidence: libpk/PKCTRKeyedList.h and libpk/CSegmentFile.h.
// Shape: an empty body; the class's own vtable store and that of PKCTRList<CSegment> are dead (the base destructor is inline here).
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ??1?$PKCTRList@UCSegment@@@@UAE@XZ.
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR
#include "libpk/CSegmentFile.h"

template <class T, class V, const V& (T::*Getter)() const>
PKCTRKeyedList<T, V, Getter>::~PKCTRKeyedList()
{
}
template PKCTRKeyedList<CSegment, CString, &CSegment::GetName>::~PKCTRKeyedList();
