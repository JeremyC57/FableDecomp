// CTCShop::IsOpeningHours() -- false with no live shopkeeper; true when the shop def says the shop is always open; otherwise a villager shopkeeper keeps the village's hours (IsWorkTime), anyone else is always open
// Leaf: ?IsOpeningHours@CTCShop@@QBE_NXZ
// Lever (chunk 840): `if (alwaysOpen) return true;` ahead of the villager block (instead of nesting the block under
//   `if (!alwaysOpen)`) flips VC7.1's tie-break in the inline GetTC: the key address `lea ecx,[esp+18h]` now precedes
//   `lea esi,[eax+44h]` as in retail (an IR-numbering tie; no GetTC/LowerBound spelling alone moved it). Same bytes otherwise.
// Names (chunk 840): IsOpeningHours is const (Ego_r.pdb ?IsOpeningHours@CTCShop@@QBE_NXZ, engine/CTCShop.h); interface 0x23 is
//   TCI_VILLAGE_MEMBER and 0x007EE540 is ?GetPVillage@CTCVillageMember@@QBEPAVCTCVillage@@XZ (engine/CTCVillageMember.h; the
//   parked rows' free `GFGetPVillageInterface(CTCVillager*)` was descriptive: NAME_FIXES); CTCVillage::IsWorkTime is const
//   (?IsWorkTime@CTCVillage@@QBE_NXZ; agentNF25b: was spelled IsCookTime, which is 0x00658B6B); the always-open byte is Ego_r.pdb CShopDef::AlwaysOpen (+0xAC in Ego_r, +0x9C in retail
//   whose STLport containers are 12 bytes).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00773950, 324 bytes (plain `ret`).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50; CDefClassBase::GetSubDef(CDefPointer<const CShopDef>*)
//          0x005130A0 (manifest label is a propagated byte twin; landed GetName 0x00772610 names it); CVectorMap<
//          ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020 (interface 0x23 = word 1 bit 3, villager);
//          CTCVillage::IsWorkTime() 0x00658B20; the defs' virtual slot 1 on release.
// Layout (retail CTCShop, as the landed IsShopKeeperAvailable 0x00773AA0): ParentThing +0x04, PShopKeeper
//          (CIntelligentPointer<CThingCreatureBase>) +0x10; CThing PDef +0x70; CShopDef always-open flag +0x9c (name
//          unverified); the thing's interface bitset +0x20, map +0x44, dead flag bit 0 of +0x91.
// Shape: `GetPBaseDef()` returns a CDefPointer BY VALUE: the two conditionally built temporaries get construction flags in ebx (1, then 3)
//        tested before their releases; the shop def is read once from its out slot and held in ebp.
// Shared headers (ED2 2026-12-23): GetSubDef<T> is the shared body of engine/CDefClassBase_GetSubDef.h, called out of line.
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_ISWORKTIME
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
#define FABLE_RETAIL_CTCSHOP
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CShopDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ThingAlive.h"
#include "engine/CTCShop.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CDefClassBase_GetSubDef.h"
bool CTCShop::IsOpeningHours() const
{
    if (!IS_THING_ALIVE(PShopKeeper))
        return false;
    CDefPointer<const CShopDef> shopDef;
    bool alwaysOpen = !ParentThing->GetPBaseDef().IsNull() && ParentThing->GetPBaseDef()->GetSubDef(&shopDef) && shopDef->AlwaysOpen;
    if (alwaysOpen)
        return true;
    CTCVillageMember* ptc_member;
    if (PShopKeeper->GetTC(&ptc_member)) {
        if (CTCVillage* village = ptc_member->GetPVillage())
            return village->IsWorkTime();
    }
    return true;
}
