// CTCShop::IsTattooShop() const -- query the original shop subdefinition and return its category flag.
// Leaf: ?IsTattooShop@CTCShop@@QBE_NXZ
// Identity: proven; Original const CTCShop query PDB and own field/caller. Full actual CDefClassBase/CSubDef/CParentDef/CThingBaseDef/ShopDef/Resource/CIV hierarchy, private Def default constructor with original friend classes, real CDefPointer storage/SetDynamicCast/lifetimes. Own005130a0 real GetSubDef body: StatGetTypeName CShopDef literal, const GetPSubDefInfo virtualslot14, original nested CSubDefInfo.DefIndex/OriginalParentDefIndex, mutable protected CDefinitionManager::GetPDefFromGlobalIndex009ada10 distinct from const009ad9e0. Source-visible genuine body exposes out-pointer lifetime; no fake callee. Full typed ShopDef prefix through own bools and correct genuine protected STLport vector/list/map storage; inactive ShopDef/manager suffix omitted without totalsizeclaim. CThing real CClass/CBaseObject/CBaseClass ancestry and correct DefGlobalIndex140, unused Thing prefix explicit opaque. Shared original headers aliased unchanged.
// Layout: full original base chains and known typed data, context-only unused prefixes/suffixes explicit.
#define FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE   // PLAN3 N2 S2_SIZE2: inline StatGetTypeName, so the GetSubDef<CShopDef> pick-any copy equals the home 0x005130A0 (was a call)
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // NF349: GetDef<T> copies = retail (the re-reading SetDynamicCast, owner 0x0066C340; as 0x0066B370)
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // NF349: GetDef<CThingBaseDef> pick-any copy = size-mode owner 0x0042AF3C (scaffolding, not retail)
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CTCSHOP_SHOPTYPE
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CShopDef.h"
#include "engine/CTCShop.h"
#include "engine/CGameDefinitionManager.h"

bool CTCShop::IsTattooShop() const
{
    CDefPointer<const CThingBaseDef> thingDef;
    GetDefinitionManager().GetDef(ParentThing->GetDefGlobalIndex(), &thingDef);
    CDefPointer<const CShopDef> shopDef;
    return thingDef->GetSubDef(&shopDef) && shopDef->IsTattooShop;
}
