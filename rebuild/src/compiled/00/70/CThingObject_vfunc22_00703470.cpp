// CThingObject::IsEntitySerialisable() const -- an object held in an inventory is saved with it, not on its own: false when its inventory-item
//   component (interface 26) has an owning inventory; otherwise serialisable unless it was created by its owner thing
// Leaf: ?IsEntitySerialisable@CThingObject@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00703470, 85 bytes, plain `ret`. ??_7CThingObject 0x01264DCC slot 22. Callee: the CVectorMap LowerBound
//   0x004365B0 (the inline PeekTC lookup).
// Respell (agent BEH26, 2026-12-06, for the 0x007031C0 ctor unit, landing beh25_uTN ruling 2): was the made-up ?vfunc_22@CThingObject@@UAE_NXZ over
//   local CTCBase / CThing / CThingObject models; Ego_r.pdb + FableWin.pdb ?IsEntitySerialisable@CThingObject@@UBE_NXZ, the public virtual const
//   override of CThing's slot 22 (engine/CThingObject.h FABLE_RETAIL_CTHINGOBJECT_VSLOTS2), on the shared engine/CThing.h PeekTC
//   (FABLE_RETAIL_CTHING_GETTC_EXPANDED) and engine/CTCInventoryItem.h (StatGetInterfaceType TCI_INVENTORY_ITEM = 26, GetPInventory = PInventory +0x10).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTHINGOBJECTDEF_VALIDATE
#define FABLE_RETAIL_CTHINGOBJECT_DEFINITION
#define FABLE_RETAIL_CTHINGOBJECT_VSLOTS
#define FABLE_RETAIL_CTHINGOBJECT_VSLOTS2
#define FABLE_RETAIL_CTHINGOBJECT_ONCOLLISION
#define FABLE_RETAIL_CTHINGOBJECT_ISFRAMEUPDATED
#define FABLE_RETAIL_CTHINGOBJECT_ONHIT
#define FABLE_RETAIL_CTHINGOBJECT_OVERRIDES
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_GIVE_ITEM_ACTION_PASS26
#include "fable_string.h"
#include "engine/CThingObject.h"
#include "engine/CTCInventoryItem.h"

bool CThingObject::IsEntitySerialisable() const
{
    const CTCInventoryItem* item;
    if (PeekTC(&item) && item->GetPInventory())
        return false;
    return !CreatedByOwnerThingCreation;
}
