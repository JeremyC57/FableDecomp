// PROBE ONLY (WN1B): CTCInventoryItem::RemoveFromInventory on 0x005D8EC0's row-local friend model (not for landing: R520 / header lane).
// Leaf: ?RemoveFromInventory@CTCInventoryItem@@QAEXXZ
class CThing;
class CTCInventoryItem;
namespace NInventory {
class CTCInventoryBase {
    friend class CTCInventoryItem;
protected:
    void RemoveItemFromInventory(CThing& thing);           // 0x005BC499
};
}
class CTCInventoryItem { public:
    void*   __vftable;                                     // +0x00
    CThing* ParentThing;                                   // +0x04
    long    field8;                                        // +0x08
    long    fieldC;                                        // +0x0C
    NInventory::CTCInventoryBase* PInventory;              // +0x10
    void RemoveFromInventory();
};
void CTCInventoryItem::RemoveFromInventory()
{
    if (PInventory) {
        PInventory->RemoveItemFromInventory(*ParentThing);
        PInventory = 0;
    }
}
