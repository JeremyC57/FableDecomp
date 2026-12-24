// CTCShop::IsBarberShop() const -- look up the parent thing's CShopDef sub-definition and return its IsBarberShop flag.
// Leaf: ?IsBarberShop@CTCShop@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00772490, length 127 bytes, __fastcall (twin of 0x00772510).
// Identity: byte twin of the landed 0x00772510 CTCShop::IsTattooShop; the only non-relocation difference is the flag byte read, `mov al,[ecx+99h]` (retail 0x007724D9) for IsTattooShop's +0x9A: CShopDef::IsBarberShop sits one byte before IsTattooShop (struct_layouts_egor.tsv IsBarberShop 169 / IsTattooShop 170, Dinkumware-shifted; retail +0x99 / +0x9A). Both PDB name sets hold ?IsBarberShop@CTCShop@@QBE_NXZ; same callees as the twin (GetDefinitionManager 0x0042AF3C, GetDef<CThingBaseDef> 0x006869D0, GetSubDef<CShopDef> 0x005130A0). Retail: Fable.exe (TLC, VC7.1) @ 0x00772490, 127 bytes, thiscall.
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

bool CTCShop::IsBarberShop() const
{
    CDefPointer<const CThingBaseDef> thingDef;
    GetDefinitionManager().GetDef(ParentThing->GetDefGlobalIndex(), &thingDef);
    CDefPointer<const CShopDef> shopDef;
    return thingDef->GetSubDef(&shopDef) && shopDef->IsBarberShop;
}
