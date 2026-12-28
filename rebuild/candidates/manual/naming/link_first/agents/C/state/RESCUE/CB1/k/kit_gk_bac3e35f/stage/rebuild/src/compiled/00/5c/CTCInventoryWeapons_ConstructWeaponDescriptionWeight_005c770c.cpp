// CTCInventoryWeapons::ConstructWeaponDescriptionWeight(CWideString& text, long itemDefIndex, float damage) const -- appends the weight line of a melee weapon (and "heavy" or "light") to the description of the item
// Leaf: ?ConstructWeaponDescriptionWeight@CTCInventoryWeapons@@QBEXAAVCWideString@@JM@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Retail 0x005C770C, 519 bytes, `ret 0Ch`. Frame-pointer size TU: optimize("s", on). `damage` is not used.
// Callees: RefreshActiveWeaponData 0x005C30D3, CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::GetGlobalIndexFromClassIndex
//   0x009AD390, GetDef<NUISystem::CUIMiscThingsDef> 0x0042B312 (called at 0x005C7758), CTCBase::GetDefinitionManager 0x006869D0,
//   GetPDefFromGlobalIndex 0x009AD9E0, CDefClassBase::GetSubDef<CWeaponDef> 0x0042B1A6 / <CObjectAugmentationsDef> 0x0042AF9E,
//   vector<long>::resize 0x004428F0, CTCWeapon::IsMeleeWeaponClass 0x005DA510, CDataBank::GetTextBySymbol 0x009C95E0, operator+
//   0x0099BE70, CWideString::operator+= 0x0099B8D0 / ~CWideString 0x0099B510, CCharString 0x0099EBF0 / ~CCharString 0x0099EAE0,
//   free 0x00BFEA14.
// Shape: the first part is that of its neighbours 0x005C71AA and 0x005C7452. The augmentation copy is written as a guarded do-while with the size of
//   the destination read once (Fable.exe keeps it in the dead argument slot, 0x005C77D9), because vector<long>::_M_fill_insert is only declared here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDOWNED
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA
#define FABLE_RETAIL_CTCINVENTORYBASE_PERITEMDATA_CTOR
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CUIMISCTHINGSDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_DAMAGE
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"   // the size body of GetDef<CUIMiscThingsDef> ends with the default optimize state
#include "engine/CGameDefinitionManager.h"
#pragma optimize("s", on)
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CWeaponDef.h"
#include "engine/CObjectAugmentationsDef.h"
#include "engine/CTCWeapon.h"

// Fidelity: scaffolding, not retail. Fable.exe kept the size-compiled copies of these two lookups (homes 0x0042B1A6 and 0x0042AF9E, frame pointer) beside the
// /O2 copies of vector<long>; an explicit specialisation takes the optimize state at its place. The body is the template's of engine/CDefinitionManager.h.
// Both are strong definitions as before: seven other rows define the lookup of CWeaponDef strongly too, and all of them have to turn to inline copies together.
#if defined(_MSC_VER)
#pragma optimize("y", off)
#pragma optimize("s", on)
#define GETSUBDEF_NOINLINE __declspec(noinline)
#else
#define GETSUBDEF_NOINLINE
#endif
template<> GETSUBDEF_NOINLINE bool CDefClassBase::GetSubDef<CWeaponDef>(CDefPointer<const CWeaponDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CWeaponDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
template<> GETSUBDEF_NOINLINE bool CDefClassBase::GetSubDef<CObjectAugmentationsDef>(CDefPointer<const CObjectAugmentationsDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CObjectAugmentationsDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
void CTCInventoryWeapons::ConstructWeaponDescriptionWeight(CWideString& text, long itemDefIndex, float damage) const
{
    RefreshActiveWeaponData();
    CDefPointer<const NUISystem::CUIMiscThingsDef> miscDef;
    long miscIndex = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CGameDefinitionManager::Get().GetDef(miscIndex, &miscDef);
    CDefPointer<const CDefClassBase> def = GetDefinitionManager().GetPDefFromGlobalIndex(itemDefIndex);
    CDefPointer<const CWeaponDef> weaponDef;
    def->GetSubDef(&weaponDef);
    NInventory::CPerItemData data;
    {
        CDefPointer<const CObjectAugmentationsDef> augmentationsDef;
        if (def->GetSubDef(&augmentationsDef)) {
            const CObjectAugmentationsDef* a = augmentationsDef.Get();
            data.Augmentations.resize(a->NumberOfSlots, 0);
            unsigned long i = 0;
            if (i < a->InitialAugmentations.size()) {
                unsigned long count = data.Augmentations.size();
                do {
                    if (i >= count)
                        break;
                    data.Augmentations[i] = a->InitialAugmentations[i];
                    ++i;
                } while (i < a->InitialAugmentations.size());
            }
        }
    }
    const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
    if (CTCWeapon::IsMeleeWeaponClass(weaponDef->Class)) {
        text += bank.GetTextBySymbol("TEXT_GUI_MENU_WEAPON_WEIGHT") + miscDef->SpaceSeparator;
        if (weaponDef->Class == 2)
            text += bank.GetTextBySymbol("TEXT_GUI_MENU_HEAVY");
        else if (weaponDef->Class == 1)
            text += bank.GetTextBySymbol("TEXT_GUI_MENU_LIGHT");
    }
}
#pragma optimize("", on)
