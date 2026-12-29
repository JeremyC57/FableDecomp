// Leaf: ?OnItemHighlighted@CTCInventoryClothing@@UAEXJ@Z
// CTCInventoryClothing::OnItemHighlighted(long itemDefIndex) -- while the inventory is open, previews the highlighted clothing on the mannequin: a whole suit directly, otherwise the selected clothes with the highlighted piece in its suit part
// Retail 0x005B5BE6, 274 bytes, `ret 4`. Frame-pointer size TU: optimize("s", on).
// Callees: NInventory::CTCInventoryBase::OnItemHighlighted(long) 0x005BC4C0 (manifest "$E2"), CTCBase::GetDefinitionManager
// const 0x006869D0, CDefinitionManager::GetDef<CThingBaseDef>(long, CDefPointer<const CThingBaseDef>*) const 0x0042AF3C,
// CDefClassBase::GetSubDef<CHeroSuitDef> 0x005935C4 and GetSubDef<CAppearanceModifierDef> 0x0057FF92,
// SetThingAsWearingClothingSuit(CThing&, long) 0x005B3D7A, SetUpSelectedClothes() 0x005B4795, map<EClothingSuitPart, long>::
// operator[] 0x005BBBF3, SetThingAsWearingSelectedClothes(CThing&) 0x005B406D, the defs' slot 1 on release.
// Shape: the def, the suit sub-def and the appearance modifier are CDefPointer locals; a non-positive index only re-applies the selected clothes.
// Layout (retail): InventoryOpen +0x58, CurrentClothingSelected +0x140, PMannequin +0x158, UseMannequin +0x15C (as the
// landed ctor 0x005B7049); CAppearanceModifierDef suit part +0x4C.
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CHEROSUITDEF_STATGETTYPENAME
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CLOTHING_LIFETIME_PASS33
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_CALCULATE
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SCREEN
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SELECT
#define FABLE_RETAIL_CTCINVENTORYCLOTHING_SETTHINGASWEARINGCLOTHINGSUIT
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryClothing.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHeroSuitDef.h"
#include "engine/CAppearanceModifierDef.h"
// The definition lookups 0x005935C4 and 0x0057FF92 with the text and the settings of their own rows; strong definitions there, as at HEAD here.
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template<> bool CDefClassBase::GetSubDef<CHeroSuitDef>(CDefPointer<const CHeroSuitDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CHeroSuitDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
template<> bool CDefClassBase::GetSubDef<CAppearanceModifierDef>(CDefPointer<const CAppearanceModifierDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CAppearanceModifierDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#pragma optimize("s", on)   // the size setting of this row starts here
#endif

void CTCInventoryClothing::OnItemHighlighted(long itemDefIndex)
{
    if (!InventoryOpen)
        return;
    NInventory::CTCInventoryBase::OnItemHighlighted(itemDefIndex);
    if (!PMannequin)
        return;
    if (itemDefIndex > 0) {
        CDefPointer<const CThingBaseDef> def;
        GetDefinitionManager().GetDef(itemDefIndex, &def);
        CDefPointer<const CHeroSuitDef> suit;
        if (def->GetSubDef(&suit)) {
            if (UseMannequin)
                SetThingAsWearingClothingSuit(*PMannequin, itemDefIndex);
        } else {
            SetUpSelectedClothes();
            CDefPointer<const CAppearanceModifierDef> modifier;
            def->GetSubDef(&modifier);
            if (modifier->SuitPart != 0)
                CurrentClothingSelected[modifier->SuitPart] = itemDefIndex;
            if (UseMannequin)
                SetThingAsWearingSelectedClothes(*PMannequin);
        }
    } else {
        SetUpSelectedClothes();
        if (UseMannequin)
            SetThingAsWearingSelectedClothes(*PMannequin);
    }
}
