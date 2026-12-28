// CTCInventoryWeapons::ConstructWeaponItemEntriesPC(std::vector<std::pair<long,long> >& items, NUISystem::CList* list, CCountedPointer<NUISystem::CComponent>& augmentationEntry, NUISystem::CComponent* parent, NUISystem::CManager* manager, NUISystem::CViewport* viewport, CDefPointer<const NUISystem::CUIMiscThingsDef>& miscDef, float damage, CCountedPointer<NUISystem::CComponent>& title) -- fills a PC weapon sub-list: splits the weapon items by the first item's kind (melee: light weapons, then the rest; ranged: weapons of type 3, then the rest) and hands both groups to FinalConstructWeaponItemEntriesPC with an empty wield entry, the second with the entry offset
// Leaf: ?ConstructWeaponItemEntriesPC@CTCInventoryWeapons@@AAEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCList@NUISystem@@AAV?$CCountedPointer@VCComponent@NUISystem@@@@PAVCComponent@5@PAVCManager@5@PAVCViewport@5@AAV?$CDefPointer@$$CBVCUIMiscThingsDef@NUISystem@@@@M2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C8176, 737 bytes, thiscall `ret 24h`. Frame-pointer size TU: optimize("s", on).
// Identity: Ego_r.pdb / FableWin.pdb ?ConstructWeaponItemEntriesPC@CTCInventoryWeapons@@AAE... (private; called by the landed
//   ConstructScreenPC 0x005C9A95); Ego_r donor 0x0062C1D1. The PC twin of ConstructWeaponItemEntries 0x005C66B2: the same body with
//   a default-constructed (empty) wield entry instead of ConstructWieldEntry and the PC builder 0x005C47D5.
// Callees: CTCBase::GetDefinitionManager 0x006869D0, GetDef<CThingBaseDef> 0x0042AF3C, GetSubDef<CWeaponDef> 0x0042B1A6,
//   CTCWeapon::IsMeleeWeaponClass 0x005DA510, vector<pair<long,long> >::push_back 0x005947B6, FinalConstructWeaponItemEntriesPC
//   0x005C47D5, CCountedPointer<CComponent>::ReleaseData 0x004291DE, free 0x00BFEA14.
// Shape: as 0x005C66B2 (same-TU template bodies; FinalConstructWeaponItemEntriesPC, which retail's TU defines above this row, is visible
//   with its real body and called: that keeps the second group's end in ebx across the first call; the empty wield entry lives in its own block).
// Name fix (agentNF7 2026-11-10): 0x0042AF3C is CDefinitionManager::GetDef<CThingBaseDef> (FableWin.pdb; NF5/NF6 STATUS): the out handle retyped CDefPointer<const CThingBaseDef> (shared engine/CThingBaseDef.h), so the template binds that instantiation.
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
// GetTC / PeekTC test UsingComponents themselves (bitset test 0x00410DE0): no copy of HasTC 0x004118C0 in this unit.
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY   // GetDef<T>(long, ...) from the shared header (PLAN3 S2_TBD1; was a same-TU copy of the template)
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // NF349: GetDef<CThingBaseDef> pick-any copy = size-mode owner 0x0042AF3C (scaffolding, not retail)
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_STATICENGINEGRAPHIC
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_CCLICKABLE_SHARED_ACTION
#define FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#define FABLE_RETAIL_CMENUENTRY_ACTIONLISTS
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CACTIONPARAMEBOOL
#define FABLE_RETAIL_CACTIONPARAMEBOOL_INLINE_DTOR   // DEF51: the inline ~CActionParamEBOOL; this /Os TU's ??_GCActionParamEBOOL copy is retail's 0x0047CEF3 body
#define FABLE_RETAIL_CACTIONPARAMCCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYWEAPONS_METHODS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_DAMAGE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
// vector<pair<long,long> >: _M_insert_overflow 0x0059400C and push_back 0x005947B6 with their bodies visible, out of line
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_PAIR_LONG_FILL_N_SPEED_OWNER
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27   // LowerBound const 0x004365B0 is the /O2 /Oy body
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26   // ~CAction 0x0053FD00 is called
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
// The bodies above end with optimize("", on), the command-line mode: the size setting of this row starts here.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCHero.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CMenuEntry.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamString.h"
#include "engine/NUISystem_CActionParamEBOOL.h"
#include "engine/NUISystem_CActionParamCCountedPointer.h"
#include "engine/CTCWeapon.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CWeaponDef.h"
#include "engine/CThingBaseDef.h"
#pragma optimize("s", on)   // the TU's optimize pragmas again: the NF349 GetDef<CThingBaseDef> block above ends with optimize("", on)

// Same-TU bodies of the def lookups retail's TU holds (out of line in retail: GetDef<CThingBaseDef> 0x0042AF3C, GetSubDef<CWeaponDef>
// 0x0042B1A6): VC7.1 sees that they only write through the out pointer, so the CDefPointer locals stay unaliased.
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

// The builder that retail's unit defines above this row (0x005C47D5), with its real body, out of line: VC7.1 sees that it keeps none of its references.
// Inline-budget: auto_inline(off) -- FinalConstructWeaponItemEntriesPC; Fable.exe calls 0x005C47D5 from this function.
template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);          // 0x004CC340 (CIntelligentPointer<CThing>)
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
inline void CTCInventoryWeapons::FinalConstructWeaponItemEntriesPC(std::vector<std::pair<long, long> >& items, NUISystem::CList* list,
    CCountedPointer<NUISystem::CComponent>& augmentationEntry, NUISystem::CComponent* parent, NUISystem::CManager* manager,
    NUISystem::CViewport* viewport, CDefPointer<const NUISystem::CUIMiscThingsDef>& miscDef, float damage,
    CCountedPointer<NUISystem::CComponent>& title, CCountedPointer<NUISystem::CComponent>& wieldEntry, unsigned long offset)
{
    RefreshActiveWeaponData();
    NUISystem::CComponent* frame = parent->FindChild("PC_UI_FRAME");
    bool weaponsUsable = true;
    const CTCHero* hero;
    if (ParentThing->PeekTC(&hero) && !hero->WeaponsUsable)
        weaponsUsable = false;
    for (unsigned long i = 0; i < items.size(); ++i) {
        long defIndex = items[i].first;
        CDefPointer<const CThingBaseDef> def;
        GetDefinitionManager().GetDef(defIndex, &def);
        CDefPointer<const CWeaponDef> weaponDef;
        def->GetSubDef(&weaponDef);
        // the wield entry of this weapon's kind
        if (CTCWeapon::IsMeleeWeaponClass(weaponDef->Class))
            wieldEntry = ConstructWieldEntryPC(true, viewport, frame, defIndex);
        else
            wieldEntry = ConstructWieldEntryPC(false, viewport, frame, defIndex);
        CCountedPointer<NUISystem::CComponent> entry(manager->CreateMenuEntryComponent(L"INVALID NAME", 0.0f, 1.0f,
            "PC_MENU_ENTRY_BRANCH_TEMPLATE", 0.0f, CCharString(""), 0.0f, CCharString("PC_BUTTON_BASTARD")));
        // the entry of the wielded weapon becomes its list's default, with the assigned-weapon icon
        if (IS_THING_ALIVE(PActiveMeleeWeapon) && defIndex == PActiveMeleeWeapon.Get()->GetDefGlobalIndex()) {
            list->SetDefaultChild(offset + i);
            PAssignedMeleeMenuEntry = entry.Get();
            PMeleeList = list;
            if (CTCInventoryItem::GetEngineGraphic(defIndex).BankIndex != 0) {
                CCountedPointer<NUISystem::CComponent> icon(manager->CreateComponent("UI_ASSIGNED_WEAPON_ICON", false));
                static_cast<NUISystem::CSprite*>(icon.Get())->SetGraphicIndex(CTCInventoryItem::GetEngineGraphic(defIndex).BankIndex);
                entry->AddChild(icon);
                PAssignedMeleeIcon = icon.Get();
            }
        } else if (IS_THING_ALIVE(PActiveRangedWeapon) && defIndex == PActiveRangedWeapon.Get()->GetDefGlobalIndex()) {
            PAssignedRangedMenuEntry = entry.Get();
            PRangedList = list;
            list->SetDefaultChild(offset + i);
            if (CTCInventoryItem::GetEngineGraphic(defIndex).BankIndex != 0) {
                CCountedPointer<NUISystem::CComponent> icon(manager->CreateComponent("UI_ASSIGNED_WEAPON_ICON", false));
                static_cast<NUISystem::CSprite*>(icon.Get())->SetGraphicIndex(CTCInventoryItem::GetEngineGraphic(defIndex).BankIndex);
                entry->AddChild(icon);
                PAssignedRangedIcon = icon.Get();
            }
        }
        NUISystem::CMenuEntry* menuEntry = static_cast<NUISystem::CMenuEntry*>(entry.Get());
        NUISystem::CComponent* uiFrame = parent->FindChild("PC_UI_FRAME");
        // selected: show the weapon's mesh
        CCountedPointer<NUISystem::CAction> addMesh(new NUISystem::CAction);
        addMesh->ActionType = NUISystem::UI_ACTION_ADD_MESH_CHILD;
        addMesh->UIActionParams.push_back(new NUISystem::CActionParamSLONG(defIndex));
        addMesh->AddParam(entry.Get(), addMesh);
        CWideString modelName(L"PC_MODEL");
        addMesh->UIActionParams.push_back(new NUISystem::CActionParamString(modelName));
        addMesh->AddParam(uiFrame, addMesh);
        entry->AddActionOnSelected(addMesh);
        // unselected: remove it
        CCountedPointer<NUISystem::CAction> removeMesh(new NUISystem::CAction);
        removeMesh->ActionType = NUISystem::UI_ACTION_REMOVE_MESH_CHILD;
        removeMesh->AddParam(entry.Get(), removeMesh);
        menuEntry->AddActionOnUnselected(removeMesh);
        // selected: the weapon's description in the viewport
        CCountedPointer<NUISystem::CAction> loadDescription(new NUISystem::CAction);
        loadDescription->ActionType = NUISystem::UI_ACTION_LOAD_WEAPON_DESC;
        loadDescription->UIActionParams.push_back(new NUISystem::CActionParamSLONG(defIndex));
        loadDescription->AddParam(viewport, loadDescription);
        loadDescription->AddParam(entry.Get(), loadDescription);
        loadDescription->AddParam(uiFrame, loadDescription);
        entry->AddActionOnSelected(loadDescription);
        CCountedPointer<NUISystem::CAction> unloadDescription(new NUISystem::CAction);
        unloadDescription->ActionType = NUISystem::UI_ACTION_UNLOAD_WEAPON_DESC;
        unloadDescription->AddParam(entry.Get(), unloadDescription);
        menuEntry->AddActionOnUnselected(unloadDescription);
        // visible: the entry's name (with the title, augmentation and wield entries)
        CCountedPointer<NUISystem::CAction> loadName(new NUISystem::CAction);
        loadName->ActionType = NUISystem::UI_ACTION_LOAD_WEAPON_MENU_ENTRY_NAME;
        loadName->UIActionParams.push_back(new NUISystem::CActionParamSLONG(defIndex));
        loadName->AddParam(entry.Get(), loadName);
        loadName->UIActionParams.push_back(new NUISystem::CActionParamCCountedPointer<NUISystem::CComponent>(title));
        loadName->UIActionParams.push_back(new NUISystem::CActionParamCCountedPointer<NUISystem::CComponent>(augmentationEntry));
        loadName->UIActionParams.push_back(new NUISystem::CActionParamEBOOL(weaponsUsable));
        loadName->UIActionParams.push_back(new NUISystem::CActionParamCCountedPointer<NUISystem::CComponent>(wieldEntry));
        loadName->AddParam(uiFrame, loadName);
        menuEntry->AddActionOnVisible(loadName);
        list->AddScrollingChildAndSetOffsets(entry);
        menuEntry->AddThingActionParam(defIndex);
        menuEntry->AddUIActionParam(entry.Get());
    }
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif

void CTCInventoryWeapons::ConstructWeaponItemEntriesPC(std::vector<std::pair<long, long> >& items, NUISystem::CList* list,
    CCountedPointer<NUISystem::CComponent>& augmentationEntry, NUISystem::CComponent* parent, NUISystem::CManager* manager,
    NUISystem::CViewport* viewport, CDefPointer<const NUISystem::CUIMiscThingsDef>& miscDef, float damage,
    CCountedPointer<NUISystem::CComponent>& title)
{
    if (items.empty())
        return;
    CDefPointer<const CThingBaseDef> def;
    GetDefinitionManager().GetDef(items[0].first, &def);
    CDefPointer<const CWeaponDef> weaponDef;
    def->GetSubDef(&weaponDef);
    if (CTCWeapon::IsMeleeWeaponClass(weaponDef->Class)) {
        // melee: the light weapons first, then the heavy ones
        std::vector<std::pair<long, long> > lightItems;
        std::vector<std::pair<long, long> > otherItems;
        for (unsigned long i = 0; i < items.size(); ++i) {
            CDefPointer<const CThingBaseDef> itemDef;
            GetDefinitionManager().GetDef(items[i].first, &itemDef);
            CDefPointer<const CWeaponDef> itemWeaponDef;
            itemDef->GetSubDef(&itemWeaponDef);
            if (itemWeaponDef->Class == WC_LIGHT)
                lightItems.push_back(items[i]);
            else
                otherItems.push_back(items[i]);
        }
        {
            CCountedPointer<NUISystem::CComponent> wieldEntry;
            FinalConstructWeaponItemEntriesPC(lightItems, list, augmentationEntry, parent, manager, viewport, miscDef, damage, title, wieldEntry, 0);
            FinalConstructWeaponItemEntriesPC(otherItems, list, augmentationEntry, parent, manager, viewport, miscDef, damage, title, wieldEntry,
                                            lightItems.size());
        }
    } else {
        // ranged: the weapons of type 3 first, then the rest
        std::vector<std::pair<long, long> > typeItems;
        std::vector<std::pair<long, long> > otherItems;
        for (unsigned long i = 0; i < items.size(); ++i) {
            CDefPointer<const CThingBaseDef> itemDef;
            GetDefinitionManager().GetDef(items[i].first, &itemDef);
            CDefPointer<const CWeaponDef> itemWeaponDef;
            itemDef->GetSubDef(&itemWeaponDef);
            if (itemWeaponDef->Type == 3)
                typeItems.push_back(items[i]);
            else
                otherItems.push_back(items[i]);
        }
        {
            CCountedPointer<NUISystem::CComponent> wieldEntry;
            FinalConstructWeaponItemEntriesPC(typeItems, list, augmentationEntry, parent, manager, viewport, miscDef, damage, title, wieldEntry, 0);
            FinalConstructWeaponItemEntriesPC(otherItems, list, augmentationEntry, parent, manager, viewport, miscDef, damage, title, wieldEntry,
                                            otherItems.size());
        }
    }
}