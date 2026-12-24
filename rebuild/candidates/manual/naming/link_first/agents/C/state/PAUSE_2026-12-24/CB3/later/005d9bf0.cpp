// CTCInventoryItem::OnSerialise(CPersistContext&, bool) -- persists "InventoryUID": when saving, the UID of the inventory's owner (0 when unattached); when loading, into InventoryUIDToAttachTo
// Leaf: ?OnSerialise@CTCInventoryItem@@UAEXAAVCPersistContext@@_N@Z
// Name: Ego_r.pdb and FableWin.pdb. The row was called Persist, a made-up name, and had a derived class of its own.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005D9BF0, length 81 bytes (+ int3 padding). Vtable 0x01240004 (CTCInventoryItem) slot 1.
// Callees: CPersistContext::Transfer<unsigned __int64>(name, value, default) @ 0x0044BB00 (manifest "Transfer<signed_char>", folded).
// Shape: two Transfer calls (save / load arms) that VC7.1 tail-merges into one call on a selected pointer (`lea eax,[esp]` / `add eax,18h`); the 64-bit
// zero default is a temporary bound to the const reference ([esp+8]). Context mode +0x18: 1 and 3 are the save modes.
// Layout: CTCInventoryItem PInventory +0x10, InventoryUIDToAttachTo +0x18 (engine header); CTCInventoryBase ParentThing +0x04;
// CThing UID +0x18 (local models).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CPersistContext { public:
    unsigned char _pad_0x00[0x18];
    long Mode;                                                // +0x18
    bool IsSaving() const { return Mode == 1 || Mode == 3; }
    template <class T> void Transfer(const char* name, T& value, const T& defaultValue);   // CPersistContext::Transfer<T> (member template, PDB)
    //   instances here: unsigned __int64 0x0044BB00
};
struct CThing_Persist {
    unsigned char _pad_0x00[0x18];
    unsigned __int64 UID;                                     // +0x18
};
struct CTCInventoryBase_Persist {
    void* __vftable;
    CThing_Persist* ParentThing;                              // +0x04
};

class CDefPointeeBase;
class CTCInventoryItem : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual void OnDie();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext &, bool);
private:
    CDefPointeeBase* PDef_Object;                       // +0x0c CDefPointer<const CInventoryItemDef>
    CTCInventoryBase_Persist* PInventory;               // +0x10
    unsigned __int64 InventoryUIDToAttachTo;            // +0x18
    bool DefaultItem;                                   // +0x20
};

void CTCInventoryItem::OnSerialise(CPersistContext& context, bool)
{
    if (context.IsSaving()) {
        unsigned __int64 uid = 0;
        if (PInventory)
            uid = PInventory->ParentThing->UID;
        context.Transfer<unsigned __int64>("InventoryUID", uid, 0);
    } else
        context.Transfer<unsigned __int64>("InventoryUID", InventoryUIDToAttachTo, 0);
}
