// NInventory::CItem::GetInventoryItemDef() const -- the counted CInventoryItemDef of a non-empty slot: the item type's def from the global definition manager, narrowed with GetSubDef; a null pointer for an empty slot
// Leaf: ?GetInventoryItemDef@CItem@NInventory@@ABE?AV?$CDefPointer@$$CBVCInventoryItemDef@@@@XZ
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BD82E, length 114 bytes.
// Callees: CDefinitionManager::GetDef<CThingBaseDef>(long, CDefPointer<const CThingBaseDef>*) const @ 0x0042AF3C (the manager at
// CMainGameComponent::Get()(0x013B86A0) +0x24 -> +0x10), CDefClassBase::GetSubDef<CInventoryItemDef>(CDefPointer<const ..>*) const @ 0x005BADE1
// (both landed); the defs' virtual slot 1 (Delete) on the last release.
// Model: NInventory::CItem over engine/CItem.h (ItemType +0, NumberOfItems +4; the landed 0x005BD931 pattern); the defs, the manager
//   and CMainGameComponent are the shared headers. Pragmas: the frame-pointer size TU of the CItem module (`optimize("s", on)`).
// Shape: both def pointers are zeroed frame words (`and [ebp-4],0`); `CDefPtr sub; ...; return sub;` copies out with the
// merged `inc ; dec ; jne` (VC7.1 has no NRVO); the base def is read once into esi and released by hand after the copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CINVENTORYITEMDEF_STATGETTYPENAME
#define FABLE_RETAIL_CINVENTORYITEMDEF_TYPENAME_INLINE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#include "fable_string.h"
#include "engine/CItem.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingBaseDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#pragma optimize("s", on)
namespace NInventory {
class CItem : public ::CItem {                     // NInventory::CItem (Ego_r.pdb / FableWin.pdb) over the shared engine/CItem.h layout
private:
    CDefPointer<const CInventoryItemDef> GetInventoryItemDef() const;   // Ego_r.pdb
};
}

CDefPointer<const CInventoryItemDef> NInventory::CItem::GetInventoryItemDef() const
{
    if (NumberOfItems > 0) {
        CDefPointer<const CThingBaseDef> def;
        CMainGameComponent::Get()->PeekWorld().PeekDefinitionManager().GetDef(ItemType, &def);
        CDefPointer<const CInventoryItemDef> sub;
        def->GetSubDef(&sub);
        return sub;
    }
    return CDefPointer<const CInventoryItemDef>();
}
