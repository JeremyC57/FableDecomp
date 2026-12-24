// CTCBuyableHouse::GetValueOfTrophies() const -- sum the value of every live trophy mounted in the house (the trophy def's value, or 50 when the trophy has no trophy def)
// Leaf: ?GetValueOfTrophies@CTCBuyableHouse@@QBEJXZ
// Retail 0x006BFFD0, 336 bytes, `ret`.
// Callees: CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound (const) 0x004365B0 (interfaces 0x21 thing list, 0xDA wall
// mount), CBaseIntelligentPointer::GetPItem 0x00A01B50, the wall mount's mounted-thing accessor 0x007DE4F0,
// CDefClassBase::GetSubDef<CStockItemDef> 0x0059350C; the defs' slot 1 release.
// Layout: CTCBase ParentThing +4; the interface-0x21 component's list header +0x0C (landed CountMoneyBags 0x006C04D0
// model); CThing bitset +0x20 (0xDA = word 6 bit 26), map +0x44, def +0x70, dead flag +0x91; CStockItemDef value +0x28.
// Shape: the list walk of CountMoneyBags; the trophy's def is an inline-copied CDefPointer (add-ref after the out pointer
// is zeroed, register-held, released right after GetSubDef); the out CDefPointer is re-read from the frame for the value
// and its release.
// GetSubDef<CStockItemDef> is the shared template's size body and the const LowerBound the shared speed body: both visible, both out of line.
// ED2 2026-12-23: on the shared headers (was: local stand-in classes and stand-in template bodies).
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CSTOCKITEMDEF_SIZE_BODY
#define FABLE_RETAIL_CSTOCKITEMDEF
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTCTHINGOWNER
#define FABLE_RETAIL_WALLMOUNT_PERFORM_PASS30
#define FABLE_RETAIL_CTCBUYABLEHOUSE
#define FABLE_RETAIL_CTCBUYABLEHOUSE_GETVALUEOFTROPHIES
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/ThingAlive.h"
#include "engine/CStockItemDef.h"
#include "engine/CTCThingOwner.h"
#include "engine/CTCWallMount.h"
#include "engine/CTCBuyableHouse.h"
#include "engine/CDefClassBase_GetSubDef.h"

long CTCBuyableHouse::GetValueOfTrophies() const
{
    long value = 0;
    const CTCThingOwner* tc_thing_owner;
    if (ParentThing->PeekTC(&tc_thing_owner)) {
        const std::list<CIntelligentPointer<CThing> >& objects = tc_thing_owner->GetObjectList();
        for (std::list<CIntelligentPointer<CThing> >::const_iterator it = objects.begin(); it != objects.end(); ++it) {
            const CTCWallMount* wall_mount;
            if (IS_THING_ALIVE(*it) && (*it)->PeekTC(&wall_mount)) {
                const CThing* trophy = wall_mount->PeekObjectAttached();
                if (IS_THING_ALIVE(trophy)) {
                    CDefPointer<const CStockItemDef> stock_def;
                    if (wall_mount->PeekObjectAttached()->GetPBaseDef()->GetSubDef(&stock_def))
                        value += stock_def->DefaultPrice;
                    else
                        value += 50;
                }
            }
        }
    }
    return value;
}
