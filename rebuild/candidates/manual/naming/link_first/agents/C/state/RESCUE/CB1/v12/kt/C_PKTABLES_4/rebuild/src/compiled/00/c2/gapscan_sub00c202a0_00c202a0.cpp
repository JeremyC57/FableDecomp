// CNamedItem::GetKeyType() -- slot 4 of 0x012B3600: 3, the item is kept by name
// Leaf: ?GetKeyType@CNamedItem@@UAEKXZ
// Name: descriptive; class and functions are those of libpk/CItem.h.
// Naming (kit C_PKTABLES_5): the self was ?GetIntMember_00c202a0@T@@QAEHXZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C202A0.
#define FABLE_RETAIL_CNAMEDITEM_CTOR
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#define FABLE_RETAIL_CITEM_TABLES
#include "libpk/CItem.h"

unsigned long CNamedItem::GetKeyType()
{
    return 3;
}
