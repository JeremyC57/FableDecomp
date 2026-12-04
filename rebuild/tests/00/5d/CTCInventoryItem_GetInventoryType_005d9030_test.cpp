#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_INVENTORYACCESS
#define FABLE_RETAIL_CTCINVENTORYITEM_PDEF
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINVENTORYITEMDEF_INVENTORY_TYPE
#define FABLE_RETAIL_CLOTHING_DEFS
#include "engine/CInventoryItemDef.h"
#include "engine/CTCInventoryItem.h"

#include <cstdio>
#include <cstring>
#include <cstdlib>

namespace {
unsigned calls;
class DeleteProbe {
public:
    void Delete() const {
        ++calls;
        unsigned char* storage = reinterpret_cast<unsigned char*>(const_cast<DeleteProbe*>(this));
        ETCInterfaceType replacement = static_cast<ETCInterfaceType>(0);
        std::memcpy(storage + 0x50, &replacement, sizeof(replacement));
    }
};
}
int main() {
    union { unsigned long align; unsigned char bytes[sizeof(CInventoryItemDef)]; } definition;
    union { unsigned long align; unsigned char bytes[sizeof(CTCInventoryItem)]; } component;
    const CTCInventoryItem* item = reinterpret_cast<const CTCInventoryItem*>(component.bytes);
    unsigned long vtable[4] = {0,0,0,0};
    void (DeleteProbe::*deleted)()const = &DeleteProbe::Delete;
    unsigned entry;
    std::memcpy(&entry,&deleted,sizeof(entry));
#ifdef _MSC_VER
    vtable[1] = entry;
#else
    vtable[2] = entry;
#endif
    unsigned long* slots = vtable;
    for (int i=0; i<64; ++i) {
        std::memset(&definition,0,sizeof(definition)); std::memset(&component,0,sizeof(component));
        CInventoryItemDef* def = reinterpret_cast<CInventoryItemDef*>(definition.bytes);
        ETCInterfaceType id = static_cast<ETCInterfaceType>(i+1);
        unsigned initial = i % 4;
        std::memcpy(&reinterpret_cast<CTCInventoryItem*>(component.bytes)->PDef,&def,sizeof(def));
        std::memcpy(definition.bytes,&slots,sizeof(slots));
        std::memcpy(definition.bytes+4,&initial,sizeof(initial));
        def->InventoryType = id; calls=0;
        if (item->GetInventoryType()!=id || calls!=(initial==0 ? 1U : 0U)) return 1;
        unsigned finalCount; std::memcpy(&finalCount,definition.bytes+4,sizeof(finalCount));
        if (finalCount!=initial || def->InventoryType!=(initial==0 ? static_cast<ETCInterfaceType>(0) : id)) return 1;
    }
    std::puts("005d9030_TEST PASS 64 typed inventory and final release cases");
    return 0;
}
