// CFactory::Create(unsigned long type, CItem* source) -- an item of the asked type with the key, the hash or the name of source, and the entries of source's table
// Leaf: ?Create@CFactory@@SIPAUCItem@@KPAU2@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C1EFC0, length 853 bytes, __fastcall (type in ecx, source in edx), /EHsc.
// Type codes 0x10101 .. 0x20203: byte 0 the kind (1 key, 2 hash, 3 name), byte 1 and byte 2 the table (single, row, list, table).
// Callees: operator new 0x00BFEA1A, the constructors of the twelve item classes (libpk/CItem.h has their addresses), CItemTable::CopyFrom 0x00C34870.
// An unknown code leaves a null item, which is then used, as in retail. The class name CFactory is descriptive (libpk has no PDB).
#define FABLE_RETAIL_CNAMEDITEM_CTOR
#define FABLE_RETAIL_CITEM_ITEM_CLASSES
#define FABLE_RETAIL_CITEM_ITEM_CTORS
#include "libpk/CItem.h"

struct CFactory {
    static CItem* __fastcall Create(unsigned long type, CItem* source);
};

CItem* __fastcall CFactory::Create(unsigned long type, CItem* source)
{
    CItem* item = 0;
    switch (type) {
    case 0x10101:
        item = new CKeyedItem(source->GetKey());
        break;
    case 0x20101:
        item = new CKeyedRowItem(source->GetKey());
        break;
    case 0x10201:
        item = new CKeyedListItem(source->GetKey());
        break;
    case 0x20201:
        item = new CKeyedTableItem(source->GetKey());
        break;
    case 0x10102:
        item = new CHashedItem(source->GetHash());
        break;
    case 0x20102:
        item = new CHashedRowItem(source->GetHash());
        break;
    case 0x10202:
        item = new CHashedListItem(source->GetHash());
        break;
    case 0x20202:
        item = new CHashedTableItem(source->GetHash());
        break;
    case 0x10103:
        item = new CNamedItem(source->GetName(), source->GetHash());
        break;
    case 0x20103:
        item = new CNamedRowItem(source->GetName(), source->GetHash());
        break;
    case 0x10203:
        item = new CNamedListItem(source->GetName(), source->GetHash());
        break;
    case 0x20203:
        item = new CNamedTableItem(source->GetName(), source->GetHash());
        break;
    }
    item->GetTable()->CopyFrom(*source->GetTable());
    return item;
}
