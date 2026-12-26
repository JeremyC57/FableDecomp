// CNamedItem::GetName() -- slot 2 of 0x012B3600: the kept name
// Leaf: ?GetName@CNamedItem@@UAEABVCString@@XZ
// Name: descriptive; class and functions are those of libpk/CItem.h.
// Naming (kit C_PKTABLES_5): the self was ?GetMemberAddress_00c202b0@T@@QAEPAUSub@@XZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C202B0.
#define FABLE_RETAIL_CNAMEDITEM_CTOR
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

const CString& CNamedItem::GetName()
{
    return m_name;
}
