// CGameScriptInterface::GetStealDuration(const CScriptThing& thing) const -- for a stealable thing (component 0x33) whose item has a stealable sub-def and whose own def has a creature-stats sub-def: the steal duration interpolated linearly from MinDuration (skill 0) to MaxDuration (skill MaxStealSkill), clamped to MaxDuration above MaxStealSkill; 2 otherwise
// Leaf: ?GetStealDuration@CGameScriptInterface@@UBEJABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008A1360, length 553 bytes (virtual, `ret 4`).
// Callees: CScriptThing slot 11 GetThing, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const 0x004365B0, GetPItem 0x00A01B50,
//   CDefClassBase::GetSubDef<CShopDef> 0x005130A0 / <CStockItemDef> 0x0059350C, __ftol2 0x00BFEA70, the defs' slot 1.
// Shared headers (ED2 2026-12-23): GetSubDef<T> is the shared body of engine/CDefClassBase_GetSubDef.h, called out of line.
//   Component 0x33 is TCI_OWNED_ENTITY (engine/ETCInterfaceType.h): CTCOwnedEntity::POwner +0x0D; CShopDef MaxPriceToDisplay +0xA4,
//   MinTimeToSteal +0xA8, MaxTimeToSteal +0xAC; CStockItemDef DefaultPrice +0x28 (Ego_r.pdb members of the shared headers).
// Shape: the owner def is a named copy, the item's def is fetched twice by value in one && condition (retail's flag word); the three
//   floats are named locals in retail's load order.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY
#define FABLE_RETAIL_CSTOCKITEMDEF
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#include "engine/CGameScriptInterface.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CShopDef.h"
#include "engine/CStockItemDef.h"
#include "engine/CTCOwnedEntity.h"
#include "engine/CDefClassBase_GetSubDef.h"

long CGameScriptInterface::GetStealDuration(const CScriptThing& thing) const
{
    CThing* p_thing = thing.GetPThing();
    const CTCOwnedEntity* owned_entity;
    if (p_thing && p_thing->PeekTC(&owned_entity)) {
        if (owned_entity->GetPOwner()) {
            CDefPointer<const CThingBaseDef> owner_def = owned_entity->GetPOwner()->GetPBaseDef();
            CDefPointer<const CShopDef> shop_def;
            if (!owner_def.IsNull() && owner_def->GetSubDef(&shop_def)) {
                float min_time = shop_def->MinTimeToSteal;
                float max_time = shop_def->MaxTimeToSteal;
                float max_price = shop_def->MaxPriceToDisplay;
                CDefPointer<const CStockItemDef> stock_def;
                if (!p_thing->GetPBaseDef().IsNull() && p_thing->GetPBaseDef()->GetSubDef(&stock_def)) {
                    float price = (float)stock_def->DefaultPrice;
                    if (price > max_price)
                        return (long)max_time;
                    return (long)((max_time - min_time) / max_price * price + min_time);
                }
            }
        }
    }
    return 2;
}
