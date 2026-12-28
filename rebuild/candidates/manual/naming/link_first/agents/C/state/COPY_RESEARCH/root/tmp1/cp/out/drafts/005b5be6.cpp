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
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // GetDef<CThingBaseDef> 0x0042AF3C, frame-pointer size body
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CHEROSUITDEF_STATGETTYPENAME
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY          // operator[] 0x005BBBF3
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHeroSuitDef.h"
#include "engine/CAppearanceModifierDef.h"
// The bodies above have the command-line mode: the size setting of this row starts here.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
// Same-TU bodies of the def lookups retail's TU holds (out of line in retail: GetDef<CThingBaseDef> 0x0042AF3C,
// GetSubDef<CHeroSuitDef> 0x005935C4, GetSubDef<CAppearanceModifierDef> 0x0057FF92): visible bodies keep the CDefPointer locals uncaptured.
// Inline-budget: auto_inline(off) -- CDefClassBase::GetSubDef, two sites; Fable.exe calls 0x005935C4 and 0x0057FF92.
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
template <class T>
bool CDefClassBase::GetSubDef(CDefPointer<const T>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(T::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif

class CThing;
class CTCBase { public:                              // the component base (members this row reads)
    virtual ~CTCBase();
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0 (Ego_r.pdb / FableWin.pdb IBE)
};
namespace NInventory {
class CTCInventoryBase : public CTCBase { public:
    virtual void OnItemHighlighted(long itemDefIndex);   // 0x005BC4C0 (Ego_r.pdb UAE; the empty base body, called qualified)
};
}
class CTCInventoryClothing : public NInventory::CTCInventoryBase { public:
    unsigned char _pad_0x004[0x58 - 0x4];
    bool InventoryOpen;                              // +0x58
    unsigned char _pad_0x059[0x140 - 0x59];
    std::map<EClothingSuitPart, long> CurrentClothingSelected;            // +0x140
    unsigned char _pad_0x14c[0x158 - 0x14c];
    CThing* PMannequin;                              // +0x158
    bool UseMannequin;                               // +0x15c
    virtual void OnItemHighlighted(long itemDefIndex);   // Ego_r.pdb ?OnItemHighlighted@CTCInventoryClothing@@UAEXJ@Z
private:
    void SetThingAsWearingClothingSuit(CThing& thing, long suitDefIndex);   // 0x005B3D7A (Ego_r.pdb AAE)
    void SetUpSelectedClothes();                     // 0x005B4795 (Ego_r.pdb AAE)
    void SetThingAsWearingSelectedClothes(CThing& thing);   // 0x005B406D (Ego_r.pdb AAE)
};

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
