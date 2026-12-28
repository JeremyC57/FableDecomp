// CNamedListItem::`scalar deleting destructor'(unsigned int) -- calls the destructor and frees the object when bit 0 is set
// CNamedListItem deleting destructor (slot 8 of 0x012B35B8)
// Leaf: ??_GCNamedListItem@@UAEPAXI@Z
// Name: compiler-generated; the class is that of libpk/CItem.h.
// Naming (kit C_PKTABLES_5): the self was ?ScalarDeletingDestructor_00c20130@T@@QAEPAXI@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C20130.
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_DEFAULT_CTOR
#define FABLE_RETAIL_CNAMEDITEM_CTOR
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#define FABLE_RETAIL_CITEM_ITEM_DTORS          // the destructors are called out of line
#define FABLE_RETAIL_CITEM_EMIT_VFTABLE
#include "libpk/CItem.h"

namespace {   // Fidelity: scaffolding, not retail
CNamedListItem* EmitCNamedListItem()
{
    return new CNamedListItem(static_cast<CItemEmitVftable*>(0));
}
}
