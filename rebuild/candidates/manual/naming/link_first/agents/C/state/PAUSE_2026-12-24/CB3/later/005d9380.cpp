// CTCInventoryItem::OnCreate() -- takes the inventory item part of the thing's definition into PDef
// Leaf: ?OnCreate@CTCInventoryItem@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D9380, 44 bytes, thiscall; slot 4 of the class table 0x01240004.
// Name: Ego_r.pdb and FableWin.pdb. The row had a derived class of its own.
// Callee: CDefClassBase::GetSubDef<CInventoryItemDef> @ 0x005BADE1 (the result ignored); the thing's definition is copied and released in place.
// engine/CTCInventoryItem.h does not declare this function.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
class CInventoryItemDef;
class CPersistContext;
namespace NInventory { class CTCInventoryBase; }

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
    CDefPointer<const CInventoryItemDef> PDef;          // +0x0c
    NInventory::CTCInventoryBase* PInventory;           // +0x10
    unsigned __int64 InventoryUIDToAttachTo;            // +0x18
    bool DefaultItem;                                   // +0x20
};

void CTCInventoryItem::OnCreate()
{
    ParentThing->GetPBaseDef()->GetSubDef(&PDef);
}
