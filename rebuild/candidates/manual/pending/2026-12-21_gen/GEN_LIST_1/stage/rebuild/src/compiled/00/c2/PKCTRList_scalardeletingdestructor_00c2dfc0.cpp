// PKCTRKeyedList<CSegment, CString, &CSegment::GetName>::`scalar deleting destructor' -- runs the destructor 0x00C2DDE0 and frees the object when bit 0 of the flags is set
// Leaf: ??_G?$PKCTRKeyedList@UCSegment@@VCString@@$1?GetName@1@QBEABV2@XZ@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C2DFC0.
// Identity (descriptive; libpk has no PDB or RTTI): slot 4 of the keyed list table 0x012B4788; slot 16 of the same table is the landed TransferAllFrom 0x00C2DEB0. Class, slot map and evidence: libpk/PKCTRKeyedList.h and libpk/CSegmentFile.h.
// Shape: the explicit instantiation emits the vtable and with it this function; both destructors are declared out of line, as retail calls them. Default flags (no /EHsc).
// Naming (GEN5, 2026-12-22, kit GEN_LIST_1): the self was ??_G?$PKCTRList@UCSegment@@@@UAEPAXI@Z.
#define FABLE_RETAIL_CSEGMENTFILE_PASS23
#define FABLE_RETAIL_PKCTRLIST_DTOR
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR
#include "libpk/CSegmentFile.h"

template class PKCTRKeyedList<CSegment, CString, &CSegment::GetName>;
