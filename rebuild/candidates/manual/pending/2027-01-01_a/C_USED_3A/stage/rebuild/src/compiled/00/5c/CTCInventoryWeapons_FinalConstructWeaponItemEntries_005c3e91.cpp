// CTCInventoryWeapons::FinalConstructWeaponItemEntries(std::vector<std::pair<long, long> >& items, NUISystem::CList* list, CCountedPointer<NUISystem::CComponent>& augmentationEntry, NUISystem::CComponent* parent, NUISystem::CManager* manager, NUISystem::CViewport* viewport, CDefPointer<const NUISystem::CUIMiscThingsDef>& miscDef, float damage, CCountedPointer<NUISystem::CComponent>& title, CCountedPointer<NUISystem::CComponent>& wieldEntry, unsigned long offset) -- adds one console menu entry per weapon item to the list: marks the active melee / ranged weapon's entry as the list default (with the assigned-weapon icon), and gives each entry its mesh, description and name actions
// Leaf: ?FinalConstructWeaponItemEntries@CTCInventoryWeapons@@AAEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCList@NUISystem@@AAV?$CCountedPointer@VCComponent@NUISystem@@@@PAVCComponent@5@PAVCManager@5@PAVCViewport@5@AAV?$CDefPointer@$$CBVCUIMiscThingsDef@NUISystem@@@@M22K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C3E91, 1641 bytes, thiscall `ret 2Ch`, no EH frame; plain ebp frame (`push ebp ; mov ebp,esp ; sub esp,98h`): optimize("s",on) alone (the PC twin 0x005C47D5 gets the biased frame from the same pragma).
// Identity: Ego_r.pdb / FableWin.pdb ?FinalConstructWeaponItemEntries@CTCInventoryWeapons@@AAE... (private; Ego_r donor 0x00625B29,
//   FableWin 0x02381802); callers: the landed ConstructWeaponItemEntries 0x005C66B2 (two calls, the second with the entry offset).
// Callees: RefreshActiveWeaponData 0x005C30D3, the expanded CThing::PeekTC<CTCHero> (bitset test 0x00410DE0, const LowerBound 0x004365B0),
//   CManager::CreateMenuEntryComponent 0x00428494 / CreateComponent 0x0041DB1D, CCountedPointer<CComponent>(T*) 0x00429C15 / ReleaseData
//   0x004291DE, IS_THING_ALIVE 0x004CC340, CBaseIntelligentPointer::GetPItem 0x00A01B50, CTCInventoryItem::GetEngineGraphic(long)
//   0x005D96A0 (static __fastcall, by value), CAction() 0x0042BE50 + CCountedPointer<CAction>(T*) 0x0042AA29 / ReleaseData 0x00429160,
//   operator new 0x00BFEA1A, list<CActionParam*>::push_back 0x0042B646, CAction::AddParam(CActionParam*, CCountedPointer<CAction>&)
//   0x0053FDE0, CActionParamString(CWideString&) 0x0054DAE0, CActionParamCCountedPointer<CComponent>(CCountedPointer<CComponent>&)
//   0x004854DF; inline CActionParamSLONG (vtable 0x012366F4) / CActionParamEBOOL (0x012366FC). Virtual slots: CList 158
//   SetDefaultChild(long) +0x278, 152 AddScrollingChildAndSetOffsets +0x260; CSprite 145 SetGraphicIndex +0x244; CComponent 59 AddChild
//   +0xEC, 67 AddActionOnSelected +0x10C; CMenuEntry 150 AddThingActionParam +0x258, 151 AddUIActionParam +0x25C, 152 AddActionOnUnselected
//   +0x260, 153 AddActionOnVisible +0x264 (vtable 0x0124662C).
// Data: L"INVALID NAME" 0x0123029C, "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW" 0x01237208, "PC_BUTTON_BASTARD" 0x01236ED0, "" 0x0122D70E,
//   "UI_ASSIGNED_WEAPON_ICON" 0x01254268, L"UI_WEAPON_MODEL_NEW" 0x01254240.
// Shape: the entry name and template arguments are implicit conversions (VC7.1 builds both reference temporaries before the by-value
//   pushes, retail 0x005C3F1A..0x005C3F31; an explicit CWideString(...) is built in the push sequence instead); the def index is compared
//   on the left (`cmp edi,eax`, 0x005C3FBA); the melee half sets the list default before storing the assigned entry / list, the ranged
//   half after (0x005C3FCC v 0x005C40A3); the static GetEngineGraphic returns a non-POD CEngineGraphic (FABLE_RETAIL_CENGINEGRAPHIC_CTOR:
//   hidden result in ecx). VC7.1 hoists the viewport's CActionParam (null-guarded) out of the loop and keeps offset + i in the dead
//   viewport argument slot. miscDef, damage and parent are unused (as in retail).
// CActionParam ??_G copies (DEF49, R48-3): the FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27 opt-in(s) define the derived dtor inline, as retail's
//   deleting destructors expand it (one CActionParam vftable store; 0x0041C88F / 0x0041C8C5 / 0x0047CE87 / 0x0047CEBD); this row's own code is unchanged.
// This file holds the nine functions of CTCInventoryWeapons that build the weapon menus, in the order of Fable.exe: 0x005C3E91, 0x005C47D5, 0x005C4F42,
//   0x005C574E, 0x005C5F11, 0x005C66B2, 0x005C8176, 0x005C8459, 0x005C9A95. Fable.exe has other functions of the class between some of them. Each calls the
//   ones above it, and VC7.1 uses what it has read of them, so they stand together. The other eight rows include this file; their notes stand in those files.
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27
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
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_VISIBLE_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_STATICENGINEGRAPHIC
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CTCHERO_TITLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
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
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY   // GetDef<T>(long, ...) from the shared header (PLAN3 S2_TBD1; was a same-TU copy of the template)
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY   // NF349: GetDef<CThingBaseDef> pick-any copy = size-mode owner 0x0042AF3C (scaffolding, not retail)
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCWEAPON
#define FABLE_RETAIL_CTCWEAPON_DAMAGE
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26   // 0x0053FD00 as in Fable.exe
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27   // 0x004365B0 as in Fable.exe
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CAUGMENTATIONDEF
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_CTCINVENTORYITEM_DETAILS
#define FABLE_RETAIL_CACTIONPARAMULONG
#define FABLE_RETAIL_CACTIONPARAMULONG_SIZE_OWNER   // the deleting destructor as in Fable.exe (0x0041C8C5): size mode at the class
#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR   // DEF52: the class's inline dtor (both PDBs: user-declared public virtual); this TU's ??_G copy expands it
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_NOINLINE
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CTCINVENTORYITEM_ISAUGMENTATION
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_PAIR_LONG_FILL_N_SPEED_OWNER
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CVectorMap.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryWeapons.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCHero.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CMenuEntry.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamString.h"
#include "engine/NUISystem_CActionParamEBOOL.h"
#include "engine/NUISystem_CActionParamCCountedPointer.h"
#include "engine/CTCWeapon.h"
#include "engine/CWeaponDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCInventoryStats.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CAugmentationDef.h"
#include "stlport/fable_map.h"
#include "engine/EObjectAugmentationType.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_CActionParamULONG.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/CThingShotDef.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

namespace NUISystem {
template <class T>
CActionParamCCountedPointer<T>::CActionParamCCountedPointer(CCountedPointer<T>& value)   // CComponent: 0x004854DF, called
    : CActionParam(UI_ACTION_PARAM_TYPE_COUNTED_POINTER)
    , Value(value)
{
}
template <class T>
inline CActionParamCCountedPointer<T>::~CActionParamCCountedPointer()
{
}
}

template <class T> bool FABLE_FASTCALL IS_THING_ALIVE(const T& thing);          // 0x004CC340 (CIntelligentPointer<CThing>)

void CTCInventoryWeapons::FinalConstructWeaponItemEntries(std::vector<std::pair<long, long> >& items, NUISystem::CList* list,
    CCountedPointer<NUISystem::CComponent>& augmentationEntry, NUISystem::CComponent* parent, NUISystem::CManager* manager,
    NUISystem::CViewport* viewport, CDefPointer<const NUISystem::CUIMiscThingsDef>& miscDef, float damage,
    CCountedPointer<NUISystem::CComponent>& title, CCountedPointer<NUISystem::CComponent>& wieldEntry, unsigned long offset)
{
    RefreshActiveWeaponData();
    bool weaponsUsable = true;
    const CTCHero* hero;
    if (ParentThing->PeekTC(&hero) && !hero->WeaponsUsable)
        weaponsUsable = false;
    for (unsigned long i = 0; i < items.size(); ++i) {
        long defIndex = items[i].first;
        CCountedPointer<NUISystem::CComponent> entry(manager->CreateMenuEntryComponent(L"INVALID NAME", 0.0f, 1.0f,
            "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW", 0.0f, CCharString(""), 0.0f, CCharString("PC_BUTTON_BASTARD")));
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
        // selected: show the weapon's mesh
        CCountedPointer<NUISystem::CAction> addMesh(new NUISystem::CAction);
        addMesh->ActionType = NUISystem::UI_ACTION_ADD_MESH_CHILD;
        addMesh->UIActionParams.push_back(new NUISystem::CActionParamSLONG(defIndex));
        addMesh->AddParam(entry.Get(), addMesh);
        CWideString modelName(L"UI_WEAPON_MODEL_NEW");
        addMesh->UIActionParams.push_back(new NUISystem::CActionParamString(modelName));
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
        menuEntry->AddActionOnVisible(loadName);
        list->AddScrollingChildAndSetOffsets(entry);
        menuEntry->AddThingActionParam(defIndex);
        menuEntry->AddUIActionParam(entry.Get());
    }
}

// Same-TU bodies of the def lookups retail's TU holds (out of line in retail: GetDef<CThingBaseDef> 0x0042AF3C, GetSubDef<CWeaponDef>
// 0x0042B1A6): VC7.1 sees that they only write through the out pointer, so the CDefPointer locals stay unaliased.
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

// 0x005C47D5, notes in CTCInventoryWeapons_FinalConstructWeaponItemEntriesPC_005c47d5.cpp
void CTCInventoryWeapons::FinalConstructWeaponItemEntriesPC(std::vector<std::pair<long, long> >& items, NUISystem::CList* list,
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

CWideString FABLE_FASTCALL GFIntToWideString(long value);                       // 0x00405F00

namespace { extern const CWideString NEWLINE; }                  // 0x013B8BA8 (`anonymous namespace'::NEWLINE of this TU, L"\n")

// 0x005C4F42, notes in CTCInventoryWeapons_ConstructAugmentationsLeftDescription_005c4f42.cpp
void CTCInventoryWeapons::ConstructAugmentationsLeftDescription(CWideString& text, std::vector<std::pair<long, long> >& augmentations, bool melee)
{
    const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
    CWideString x = CTCInventoryStats::GetXString();
    // count the owned augmentations per type
    std::map<EObjectAugmentationType, long> counts;
    for (unsigned long i = 0; i < augmentations.size(); ++i) {
        CDefPointer<const CThingBaseDef> def;
        GetDefinitionManager().GetDef(augmentations[i].first, &def);
        CDefPointer<const CAugmentationDef> augmentationDef;
        if (def->GetSubDef(&augmentationDef)) {
            std::map<EObjectAugmentationType, long>::iterator it = counts.find(augmentationDef->Type);
            if (it != counts.end())
                it->second += augmentations[i].second;
            else
                counts.insert(std::make_pair(augmentationDef->Type, augmentations[i].second));
        }
    }
    // one "<title> x<count>" line per type
    for (std::map<EObjectAugmentationType, long>::iterator it = counts.begin(); it != counts.end(); ++it) {
        if (it->second > 0) {
            switch (it->first) {
            case OBJECT_AUGMENTATION_TYPE_LIGHTNING:
                text += bank.GetTextBySymbol("TEXT_OBJECT_AUGMENTATION_LIGHTNING_TITLE") + x + GFIntToWideString(it->second) + NEWLINE;
                break;
            case OBJECT_AUGMENTATION_TYPE_FLAME:
                text += bank.GetTextBySymbol("TEXT_OBJECT_AUGMENTATION_FLAME_TITLE") + x + GFIntToWideString(it->second) + NEWLINE;
                break;
            case OBJECT_AUGMENTATION_TYPE_SILVER:
                text += bank.GetTextBySymbol("TEXT_OBJECT_AUGMENTATION_SILVER_TITLE") + x + GFIntToWideString(it->second) + NEWLINE;
                break;
            case OBJECT_AUGMENTATION_TYPE_SHARPENING:
                text += bank.GetTextBySymbol("TEXT_OBJECT_AUGMENTATION_SHARPENING_TITLE") + x + GFIntToWideString(it->second) + NEWLINE;
                break;
            case OBJECT_AUGMENTATION_TYPE_PIERCING:
                text += bank.GetTextBySymbol("TEXT_OBJECT_AUGMENTATION_PIERCING_TITLE") + x + GFIntToWideString(it->second) + NEWLINE;
                break;
            case OBJECT_AUGMENTATION_TYPE_EXPERIENCE:
                text += bank.GetTextBySymbol("TEXT_OBJECT_AUGMENTATION_EXPERIENCE_TITLE") + x + GFIntToWideString(it->second) + NEWLINE;
                break;
            case OBJECT_AUGMENTATION_TYPE_WILL_REGENERATION:
                text += bank.GetTextBySymbol("TEXT_OBJECT_AUGMENTATION_WILL_REGENERATION_TITLE") + x + GFIntToWideString(it->second) + NEWLINE;
                break;
            case OBJECT_AUGMENTATION_TYPE_HEALTH_REGENERATION:
                text += bank.GetTextBySymbol("TEXT_OBJECT_AUGMENTATION_HEALTH_REGENERATION_TITLE") + x + GFIntToWideString(it->second) + NEWLINE;
                break;
            }
        }
    }
    CCharString guide(melee ? "TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_AUGMENT" : "TEXT_GUI_MENUGUIDE_WEAPONS_RANGED_AUGMENT");
    text += bank.GetTextBySymbol(guide);
}

namespace {                                                         // this TU's anonymous-namespace strings (Ego_r.pdb initializer names)
extern const CCharString AUGMENTATIONS_LEFT_DESCRIPTION_STRING_M;   // 0x013B8BB8 "Augmentations_Left_Description_M"
extern const CCharString AUGMENTATIONS_LEFT_DESCRIPTION_STRING_R;   // 0x013B8BBC "Augmentations_Left_Description_R"
extern const CCharString AUGMENTATIONS_MENU_ENTRY_NAME;             // 0x013B8BC0 "Augmentations_Menu_Entry_Name"
extern const CCharString AUG_DESCRIPTION_STRING;                    // 0x013B8BB0 "Augmentation_Descriptions"
}

// 0x005C574E, notes in CTCInventoryWeapons_ConstructAugEntry_005c574e.cpp
CCountedPointer<NUISystem::CComponent> CTCInventoryWeapons::ConstructAugEntry(bool melee, std::vector<std::pair<long, long> >& augmentations, NUISystem::CViewport* viewport)
{
    const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    CCountedPointer<NUISystem::CComponent> subListComponent;
    CCountedPointer<NUISystem::CList> subList;
    CWideString leftDescription;
    ConstructAugmentationsLeftDescription(leftDescription, augmentations, melee);
    CCountedPointer<NUISystem::CComponent> description(manager->CreateComponent("UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF", false));
    description->SetName(melee ? AUGMENTATIONS_LEFT_DESCRIPTION_STRING_M : AUGMENTATIONS_LEFT_DESCRIPTION_STRING_R);
    viewport->AddFakeChild(description.Get());
    static_cast<NUISystem::CText*>(description.Get())->SetValue(leftDescription, true, true);
    // "Augment x<total>"
    CWideString title = bank.GetTextBySymbol("TEXT_GUI_MENU_AUGMENT");
    title += CTCInventoryStats::GetXString();
    long total = 0;
    for (unsigned long i = 0; i < augmentations.size(); ++i)
        total += augmentations[i].second;
    title += GFIntToWideString(total);
    CCountedPointer<NUISystem::CComponent> entry(manager->CreateMenuEntryComponent(title, 25.0f, 0.6666667f,
        "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW", 0.0f, CCharString(""), 0.0f, CCharString("PC_BUTTON_BASTARD")));
    entry->SetName(AUGMENTATIONS_MENU_ENTRY_NAME);
    subListComponent.Reset(manager->CreateComponent("UI_SUB_LIST", false));
    subList.SetStaticCast(subListComponent);
    CCountedPointer<NUISystem::CComponent> back(manager->CreateComponent("UI_BACK_FOR_LIST", false));
    CCountedPointer<NUISystem::CComponent> select(manager->CreateComponent("UI_SELECT_FOR_LIST", false));
    subList->AddNonScrollingChild(back);
    subList->AddNonScrollingChild(select);
    CCountedPointer<NUISystem::CComponent> augTitle(manager->CreateComponent("UI_TITLE_AUGMENTATIONS_NEW", false));
    augTitle->SetName("Aug Title");
    subList->AddNonScrollingChild(augTitle);
    entry->AddChild(subListComponent);
    entry->AddChild(description);
    CCountedPointer<NUISystem::CComponent> name(manager->CreateComponent("UI_TEXT_TRADE_NAME_TEMPLATE_NEW_ONE_OFF", false));
    static_cast<NUISystem::CText*>(name.Get())->SetValue(title, true, true);
    entry->AddChild(name);
    subList->InitialiseOffsets(total);
    // one entry per owned augmentation item
    for (unsigned long i = 0; i < augmentations.size(); ++i) {
        for (long j = 0; j < augmentations[i].second; ++j) {
            CWideString itemName;
            CDefPointer<const CThingBaseDef> def;
            GetDefinitionManager().GetDef(augmentations[i].first, &def);
            CDefPointer<const CAugmentationDef> augmentationDef;
            def->GetSubDef(&augmentationDef);
            itemName = CTCInventoryItem::GetDescription(augmentations[i].first);
            CCountedPointer<NUISystem::CComponent> itemEntry(manager->CreateMenuEntryComponent(itemName, 0.0f, 1.0f,
                "UI_WEAPON_MENU_ENTRY_ACTION_TEMPLATE_NEW", 0.0f, CCharString(""), 0.0f, CCharString("PC_BUTTON_BASTARD")));
            CCountedPointer<NUISystem::CComponent> itemNameComponent(manager->CreateComponent("UI_TEXT_AUGMENTATION_NAME_TEMPLATE_NEW", false));
            CCountedPointer<NUISystem::CText> itemNameText;
            itemNameText.SetStaticCast(itemNameComponent);
            itemNameText->SetValue(itemName, true, true);
            itemEntry->AddChild(itemNameComponent);
            CCountedPointer<NUISystem::CComponent> sprite(manager->CreateComponent("UI_AUGMENTATION_SPRITE_TEMPLATE", false));
            if (sprite->GetType() == NUISystem::UI_TYPE_SPRITE)
                static_cast<NUISystem::CSprite*>(sprite.Get())->SetGraphicIndex(augmentationDef->InventoryGraphic);
            itemEntry->AddChild(sprite);
            CWideString details = CTCInventoryItem::GetDetails(augmentations[i].first);
            CCountedPointer<NUISystem::CComponent> itemDescription(manager->CreateComponent("UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF", false));
            CCountedPointer<NUISystem::CText> itemDescriptionText;
            itemDescription->SetName(AUG_DESCRIPTION_STRING);
            viewport->AddFakeChild(itemDescription.Get());
            itemDescriptionText.SetStaticCast(itemDescription);
            itemDescriptionText->SetValue(details, true, true);
            itemEntry->AddChild(itemDescription);
            CCountedPointer<NUISystem::CAction> showAction(new NUISystem::CAction);
            showAction->ActionType = NUISystem::UI_ACTION_TYPE_ADD_CHILD_AUGMENTATION;
            showAction->UIActionParams.push_back(new NUISystem::CActionParamULONG(augmentationDef->InventoryGraphic));
            itemEntry->AddAction(showAction);
            CCountedPointer<NUISystem::CAction> deleteAction(new NUISystem::CAction);
            deleteAction->ActionType = NUISystem::UI_ACTION_TYPE_DELETE_ALL;
            deleteAction->UIActionParams.push_back(itemEntry.Get());
            itemEntry->AddAction(deleteAction);
            CCountedPointer<NUISystem::CAction> augmentAction(new NUISystem::CAction);
            augmentAction->ActionType = NUISystem::UI_ACTION_TYPE_AUGMENT;
            augmentAction->ThingActionParams.push_back(augmentations[i].first);
            augmentAction->UIActionParams.push_back(&static_cast<NUISystem::CActionParam&>(*entry));
            itemEntry->AddAction(augmentAction);
            subList->AddScrollingChildAndSetOffsets(itemEntry);
        }
    }
    return entry;
}

// 0x005C5F11, notes in CTCInventoryWeapons_ConstructAugEntryPC_005c5f11.cpp
CCountedPointer<NUISystem::CComponent> CTCInventoryWeapons::ConstructAugEntryPC(bool melee, std::vector<std::pair<long, long> >& augmentations, NUISystem::CViewport* viewport, NUISystem::CComponent* parent)
{
    const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    CCountedPointer<NUISystem::CComponent> subListComponent;
    CCountedPointer<NUISystem::CList> subList;
    CWideString leftDescription;
    ConstructAugmentationsLeftDescription(leftDescription, augmentations, melee);
    CCountedPointer<NUISystem::CComponent> description(manager->CreateComponent("PC_DESCRIPTION", false));
    description->SetName(melee ? AUGMENTATIONS_LEFT_DESCRIPTION_STRING_M : AUGMENTATIONS_LEFT_DESCRIPTION_STRING_R);
    viewport->AddFakeChild(description.Get());
    static_cast<NUISystem::CText*>(description.Get())->SetValue(leftDescription, true, true);
    // "Augment x<total>"
    CWideString title = bank.GetTextBySymbol("TEXT_GUI_MENU_AUGMENT");
    title += CTCInventoryStats::GetXString();
    long total = 0;
    for (unsigned long i = 0; i < augmentations.size(); ++i)
        total += augmentations[i].second;
    title += GFIntToWideString(total);
    CCountedPointer<NUISystem::CComponent> entry(manager->CreateMenuEntryComponent(title, 0.0f, 1.0f,
        "PC_MENU_ENTRY_BRANCH_TEMPLATE", 0.0f, CCharString(""), 0.0f, CCharString("PC_BUTTON_BASTARD")));
    entry->SetName(AUGMENTATIONS_MENU_ENTRY_NAME);
    subListComponent.Reset(manager->CreateComponent("PC_SUB_LIST", false));
    subList.SetStaticCast(subListComponent);
    CCountedPointer<NUISystem::CComponent> augTitle(manager->CreateComponent("PC_TITLE_AUGMENTATIONS", false));
    augTitle->SetName("Aug Title");
    subList->AddNonScrollingChild(augTitle);
    if (parent)
        parent->AddPositionChild(augTitle.Get());
    entry->AddChild(subListComponent);
    entry->AddChild(description);
    if (parent)
        parent->AddPositionChild(description.Get());
    CCountedPointer<NUISystem::CComponent> name(manager->CreateComponent("PC_SUBTITLE", false));
    static_cast<NUISystem::CText*>(name.Get())->SetValue(title, true, true);
    entry->AddChild(name);
    if (parent)
        parent->AddPositionChild(name.Get());
    subList->InitialiseOffsets(total);
    // one entry per owned augmentation item
    for (unsigned long i = 0; i < augmentations.size(); ++i) {
        for (long j = 0; j < augmentations[i].second; ++j) {
            CWideString itemName;
            CDefPointer<const CThingBaseDef> def;
            GetDefinitionManager().GetDef(augmentations[i].first, &def);
            CDefPointer<const CAugmentationDef> augmentationDef;
            def->GetSubDef(&augmentationDef);
            itemName = CTCInventoryItem::GetDescription(augmentations[i].first);
            CCountedPointer<NUISystem::CComponent> itemEntry(manager->CreateMenuEntryComponent(itemName, 0.0f, 1.0f,
                "PC_MENU_ENTRY_TEMPLATE", 0.0f, CCharString(""), 0.0f, CCharString("PC_BUTTON_BASTARD")));
            CCountedPointer<NUISystem::CComponent> itemNameComponent(manager->CreateComponent("PC_SUBTITLE", false));
            CCountedPointer<NUISystem::CText> itemNameText;
            itemNameText.SetStaticCast(itemNameComponent);
            itemNameText->SetValue(itemName, true, true);
            itemEntry->AddChild(itemNameComponent);
            if (parent)
                parent->AddPositionChild(itemNameComponent.Get());
            CCountedPointer<NUISystem::CComponent> sprite(manager->CreateComponent("PC_ICON", false));
            if (sprite->GetType() == NUISystem::UI_TYPE_SPRITE)
                static_cast<NUISystem::CSprite*>(sprite.Get())->SetGraphicIndex(augmentationDef->InventoryGraphic);
            itemEntry->AddChild(sprite);
            if (parent)
                parent->AddPositionChild(sprite.Get());
            CWideString details = CTCInventoryItem::GetDetails(augmentations[i].first);
            CCountedPointer<NUISystem::CComponent> itemDescription(manager->CreateComponent("PC_DESCRIPTION", false));
            CCountedPointer<NUISystem::CText> itemDescriptionText;
            itemDescription->SetName(AUG_DESCRIPTION_STRING);
            viewport->AddFakeChild(itemDescription.Get());
            itemDescriptionText.SetStaticCast(itemDescription);
            itemDescriptionText->SetValue(details, true, true);
            itemEntry->AddChild(itemDescription);
            if (parent)
                parent->AddPositionChild(itemDescription.Get());
            CCountedPointer<NUISystem::CAction> showAction(new NUISystem::CAction);
            showAction->ActionType = NUISystem::UI_ACTION_TYPE_ADD_CHILD_AUGMENTATION;
            showAction->UIActionParams.push_back(new NUISystem::CActionParamULONG(augmentationDef->InventoryGraphic));
            showAction->AddParam(parent, showAction);
            itemEntry->AddAction(showAction);
            CCountedPointer<NUISystem::CAction> deleteAction(new NUISystem::CAction);
            deleteAction->ActionType = NUISystem::UI_ACTION_TYPE_DELETE_ALL;
            deleteAction->UIActionParams.push_back(itemEntry.Get());
            itemEntry->AddAction(deleteAction);
            CCountedPointer<NUISystem::CAction> augmentAction(new NUISystem::CAction);
            augmentAction->ActionType = NUISystem::UI_ACTION_TYPE_AUGMENT;
            augmentAction->ThingActionParams.push_back(augmentations[i].first);
            augmentAction->UIActionParams.push_back(&static_cast<NUISystem::CActionParam&>(*entry));
            itemEntry->AddAction(augmentAction);
            subList->AddScrollingChildAndSetOffsets(itemEntry);
        }
    }
    return entry;
}

// 0x005C66B2, notes in CTCInventoryWeapons_ConstructWeaponItemEntries_005c66b2.cpp
void CTCInventoryWeapons::ConstructWeaponItemEntries(std::vector<std::pair<long, long> >& items, NUISystem::CList* list,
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
            CCountedPointer<NUISystem::CComponent> wieldEntry = ConstructWieldEntry(true, viewport);
            FinalConstructWeaponItemEntries(lightItems, list, augmentationEntry, parent, manager, viewport, miscDef, damage, title, wieldEntry, 0);
            FinalConstructWeaponItemEntries(otherItems, list, augmentationEntry, parent, manager, viewport, miscDef, damage, title, wieldEntry,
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
            CCountedPointer<NUISystem::CComponent> wieldEntry = ConstructWieldEntry(false, viewport);
            FinalConstructWeaponItemEntries(typeItems, list, augmentationEntry, parent, manager, viewport, miscDef, damage, title, wieldEntry, 0);
            FinalConstructWeaponItemEntries(otherItems, list, augmentationEntry, parent, manager, viewport, miscDef, damage, title, wieldEntry,
                                            otherItems.size());
        }
    }
}

// 0x005C8176, notes in CTCInventoryWeapons_ConstructWeaponItemEntriesPC_005c8176.cpp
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

// 0x005C8459, notes in CTCInventoryWeapons_ConstructScreen_005c8459.cpp
NUISystem::CComponent* CTCInventoryWeapons::ConstructScreen(NUISystem::CComponent* parent)
{
    CDefPointer<const NUISystem::CUIMiscThingsDef> miscDef;
    long miscIndex = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CGameDefinitionManager::Get().GetDef(miscIndex, &miscDef);
    PAssignedRangedIcon = 0;
    PAssignedMeleeIcon = 0;
    PAssignedRangedMenuEntry = 0;
    PAssignedMeleeMenuEntry = 0;
    PRangedList = 0;
    PMeleeList = 0;
    AvailableWeaponsEntries.clear();

    // sort the owned items into melee weapons, ranged weapons and augmentations
    std::vector<std::pair<long, long> > items;
    std::vector<std::pair<long, long> > meleeItems;
    std::vector<std::pair<long, long> > rangedItems;
    std::vector<std::pair<long, long> > augmentations;
    GetAllItems(items);
    long augmentationCount = 0;
    for (unsigned long i = 0; i < items.size(); ++i) {
        CDefPointer<const CThingBaseDef> def;
        GetDefinitionManager().GetDef(items[i].first, &def);
        CDefPointer<const CWeaponDef> weaponDef;
        if (def->GetSubDef(&weaponDef)) {
            if (CTCWeapon::IsMeleeWeaponClass(weaponDef->Class))
                meleeItems.push_back(items[i]);
            else
                rangedItems.push_back(items[i]);
        } else if (CTCInventoryItem::IsAugmentation(items[i].first)) {
            augmentations.push_back(items[i]);
            augmentationCount += items[i].second;
        }
    }

    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    manager->SetNumberAugmentations(augmentationCount);
    CCountedPointer<NUISystem::CComponent> augmentationEntry;
    NUISystem::CComponent* list = manager->CreateComponent("UI_LIST_WEAPONS", false);
    NUISystem::CViewport* viewport = static_cast<NUISystem::CViewport*>(list->FindChild("UI_SCROLLING_VIEWPORT_TEXT_AREA"));
    if (augmentations.size() > 0)
        augmentationEntry = ConstructAugEntry(true, augmentations, viewport);
    CCountedPointer<NUISystem::CComponent> title(manager->CreateComponent("UI_TITLE_WEAPONS_NEW", false));
    title->SetName("Weapon Title");
    WeaponMenuItemMap.clear();
    NUISystem::CList* weaponsList = static_cast<NUISystem::CList*>(list);

    // melee entry
    CWideString meleeText = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol(miscDef->WeaponCatMeleeString.ToCharString());
    if (!meleeItems.empty()) {
        meleeText += CTCInventoryStats::GetXString();
        meleeText += GFIntToWideString(meleeItems.size());
    }
    CCountedPointer<NUISystem::CComponent> meleeEntry(manager->CreateMenuEntryComponent(meleeText, 0.0f, 1.0f,
        "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW", 0.0f, CCharString(""), 0.0f, CCharString("PC_BUTTON_BASTARD")));
    weaponsList->AddScrollingChild(meleeEntry);
    CCountedPointer<NUISystem::CComponent> description(manager->CreateComponent("UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF", false));
    NUISystem::CText* descriptionText = static_cast<NUISystem::CText*>(description.Get());
    const NGameText::CDataBank& guideBank = CMainGameComponent::Get()->GetTextBank();
    descriptionText->SetValue(guideBank.GetTextBySymbol("TEXT_GUI_MENUGUIDE_WEAPONS_MELEE"), true, true);
    meleeEntry->AddChild(description);
    viewport->AddFakeChild(description.Get());
    CCountedPointer<NUISystem::CComponent> meleeSubtitle(manager->CreateComponent("UI_ONE_OFF_SUBTITLE", false));
    static_cast<NUISystem::CText*>(meleeSubtitle.Get())->SetValue(meleeText, true, true);
    meleeEntry->AddChild(meleeSubtitle);

    // ranged entry
    CWideString rangedText = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol(miscDef->WeaponCatRangedString.ToCharString());
    if (!rangedItems.empty()) {
        rangedText += CTCInventoryStats::GetXString();
        rangedText += GFIntToWideString(rangedItems.size());
    }
    CCountedPointer<NUISystem::CComponent> rangedEntry(manager->CreateMenuEntryComponent(rangedText, 25.0f, 0.6666667f,
        "UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW", 0.0f, CCharString(""), 0.0f, CCharString("PC_BUTTON_BASTARD")));
    weaponsList->AddScrollingChild(rangedEntry);
    description.Reset(manager->CreateComponent("UI_TEXT_WEAPONS_DESCRIPTION_TEMPLATE_NEW_ONE_OFF", false));
    descriptionText = static_cast<NUISystem::CText*>(description.Get());
    descriptionText->SetValue(guideBank.GetTextBySymbol("TEXT_GUI_MENUGUIDE_WEAPONS_RANGED"), true, true);
    rangedEntry->AddChild(description);
    viewport->AddFakeChild(description.Get());
    CCountedPointer<NUISystem::CComponent> rangedSubtitle(manager->CreateComponent("UI_ONE_OFF_SUBTITLE", false));
    static_cast<NUISystem::CText*>(rangedSubtitle.Get())->SetValue(rangedText, true, true);
    rangedEntry->AddChild(rangedSubtitle);

    CCountedPointer<NUISystem::CComponent> meleeTitle(manager->CreateComponent("UI_TITLE_WEAPONS_NEW", false));
    NUISystem::CText* meleeTitleText = static_cast<NUISystem::CText*>(meleeTitle.Get());
    if (meleeTitleText)
        meleeTitleText->SetValue("TEXT_GUI_MENU_MELEE", true, true);
    CCountedPointer<NUISystem::CComponent> meleeItemTitle(manager->CreateComponent("UI_TITLE_WEAPONS_NEW", false));
    if (!meleeItemTitle.IsNull())
        static_cast<NUISystem::CText*>(meleeItemTitle.Get())->SetValue("TEXT_GUI_MENU_MELEE", true, true);
    title->SetName("Weapon Title");
    CCountedPointer<NUISystem::CComponent> back(manager->CreateComponent("UI_BACK_FOR_LIST", false));
    CCountedPointer<NUISystem::CComponent> select(manager->CreateComponent("UI_SELECT_FOR_LIST", false));
    CCountedPointer<NUISystem::CComponent> meleeRing(manager->CreateComponent("UI_RING_PIC_MELEE", false));
    meleeEntry->AddChild(meleeRing);
    CCountedPointer<NUISystem::CComponent> rangedRing(manager->CreateComponent("UI_RING_PIC_RANGED", false));
    rangedEntry->AddChild(rangedRing);

    // melee weapons: an unavailable entry without its arrow, or the melee sub-list
    if (meleeItems.empty()) {
        NUISystem::CComponent* arrow = meleeEntry->FindChild("UI_SELECTION_ARROW_RIGHT");
        if (arrow) {
            NUISystem::CDeletion deletion;
            deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
            arrow->SetDeletion(deletion);
        }
        meleeEntry->MakeUnavailable();
    } else {
        CCountedPointer<NUISystem::CComponent> meleeList(manager->CreateComponent("UI_SUB_LIST", false));
        NUISystem::CList* subList = static_cast<NUISystem::CList*>(meleeList.Get());
        subList->AddNonScrollingChild(back);
        subList->AddNonScrollingChild(select);
        meleeEntry->AddChild(meleeList);
        subList->AddNonScrollingChild(meleeTitle);
        subList->InitialiseOffsets(meleeItems.size());
        float damage = 0.0f;
        if (IS_THING_ALIVE(PActiveMeleeWeapon)) {
            const CTCWeapon* weapon;
            static_cast<CThing*>(PActiveMeleeWeapon.GetPItem())->PeekTC(&weapon);
            damage = weapon->GetDamage();
        }
        ConstructWeaponItemEntries(meleeItems, subList, augmentationEntry, parent, manager, viewport, miscDef, damage, meleeItemTitle);
    }

    CCountedPointer<NUISystem::CComponent> rangedTitle(manager->CreateComponent("UI_TITLE_WEAPONS_NEW", false));
    NUISystem::CText* rangedTitleText = static_cast<NUISystem::CText*>(rangedTitle.Get());
    if (rangedTitleText)
        rangedTitleText->SetValue("TEXT_GUI_MENU_RANGED", true, true);
    CCountedPointer<NUISystem::CComponent> rangedItemTitle(manager->CreateComponent("UI_TITLE_WEAPONS_NEW", false));
    NUISystem::CText* rangedItemTitleText = static_cast<NUISystem::CText*>(rangedItemTitle.Get());
    if (rangedItemTitleText)
        rangedItemTitleText->SetValue("TEXT_GUI_MENU_RANGED", true, true);

    // ranged weapons
    if (rangedItems.empty()) {
        NUISystem::CComponent* arrow = rangedEntry->FindChild("UI_SELECTION_ARROW_RIGHT");
        if (arrow) {
            NUISystem::CDeletion deletion;
            deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
            arrow->SetDeletion(deletion);
        }
        rangedEntry->MakeUnavailable();
    } else {
        CCountedPointer<NUISystem::CComponent> rangedList(manager->CreateComponent("UI_SUB_LIST", false));
        NUISystem::CList* subList = static_cast<NUISystem::CList*>(rangedList.Get());
        subList->AddNonScrollingChild(back);
        subList->AddNonScrollingChild(select);
        rangedEntry->AddChild(rangedList);
        subList->AddNonScrollingChild(rangedTitle);
        float damage = 0.0f;
        if (IS_THING_ALIVE(PActiveRangedWeapon)) {
            CDefPointer<const CWeaponDef> weaponDef;
            static_cast<CThing*>(PActiveRangedWeapon.GetPItem())->GetPBaseDef()->GetSubDef(&weaponDef);
            CDefPointer<const CThingShotDef> shot(GetDefinitionManager().GetPDefFromGlobalIndex(weaponDef->Shot));
            damage = shot->HitThingDamage;
        }
        subList->InitialiseOffsets(rangedItems.size());
        ConstructWeaponItemEntries(rangedItems, subList, augmentationEntry, parent, manager, viewport, miscDef, damage, rangedItemTitle);
    }
    WeaponsList = list;
    return list;
}

// 0x005C9A95, notes in CTCInventoryWeapons_ConstructScreenPC_005c9a95.cpp
NUISystem::CComponent* CTCInventoryWeapons::ConstructScreenPC(NUISystem::CComponent* parent)
{
    NUISystem::CManager::GetInstance()->SetWeaponsInventory(this);
    NUISystem::CManager::GetInstance()->SetPlayerThing(ParentThing);
    CDefPointer<const NUISystem::CUIMiscThingsDef> miscDef;
    long miscIndex = CGameDefinitionManager::Get().GetGlobalIndexFromClassIndex("UI_MISC_THINGS_DEF", 1);
    CGameDefinitionManager::Get().GetDef(miscIndex, &miscDef);
    PAssignedRangedIcon = 0;
    PAssignedMeleeIcon = 0;
    PAssignedRangedMenuEntry = 0;
    PAssignedMeleeMenuEntry = 0;
    PRangedList = 0;
    PMeleeList = 0;
    AvailableWeaponsEntries.clear();

    // sort the owned items into melee weapons, ranged weapons and augmentations
    std::vector<std::pair<long, long> > items;
    std::vector<std::pair<long, long> > meleeItems;
    std::vector<std::pair<long, long> > rangedItems;
    std::vector<std::pair<long, long> > augmentations;
    GetAllItems(items);
    long augmentationCount = 0;
    for (unsigned long i = 0; i < items.size(); ++i) {
        CDefPointer<const CThingBaseDef> def;
        GetDefinitionManager().GetDef(items[i].first, &def);
        CDefPointer<const CWeaponDef> weaponDef;
        if (def->GetSubDef(&weaponDef)) {
            if (CTCWeapon::IsMeleeWeaponClass(weaponDef->Class))
                meleeItems.push_back(items[i]);
            else
                rangedItems.push_back(items[i]);
        } else if (CTCInventoryItem::IsAugmentation(items[i].first)) {
            augmentations.push_back(items[i]);
            augmentationCount += items[i].second;
        }
    }

    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    NUISystem::CComponent* frame = parent->FindChild("PC_UI_FRAME");
    manager->SetNumberAugmentations(augmentationCount);
    CCountedPointer<NUISystem::CComponent> augmentationEntry;
    NUISystem::CList* list = static_cast<NUISystem::CList*>(manager->CreateComponent("PC_SUB_LIST", false));
    NUISystem::CViewport* viewport = static_cast<NUISystem::CViewport*>(parent->FindChild("PC_DESCRIPTION_VIEWPORT"));
    frame->AddPositionChild(viewport);
    if (augmentations.size() > 0)
        augmentationEntry = ConstructAugEntryPC(true, augmentations, viewport, frame);
    CCountedPointer<NUISystem::CComponent> title(manager->CreateComponent("PC_TITLE_WEAPONS", false));
    list->AddNonScrollingChild(title);
    frame->AddPositionChild(title.Get());
    WeaponMenuItemMap.clear();

    // melee entry
    CWideString meleeText = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol(miscDef->WeaponCatMeleeString.ToCharString());
    if (!meleeItems.empty()) {
        meleeText += CTCInventoryStats::GetXString();
        meleeText += GFIntToWideString(meleeItems.size());
    }
    CCountedPointer<NUISystem::CComponent> meleeEntry(manager->CreateMenuEntryComponent(meleeText, 0.0f, 1.0f,
        "PC_MENU_ENTRY_BRANCH_TEMPLATE", 0.0f, CCharString(""), 0.0f, CCharString("PC_BUTTON_BASTARD")));
    list->AddScrollingChildAndSetOffsets(meleeEntry);
    CCountedPointer<NUISystem::CComponent> description(manager->CreateComponent("PC_DESCRIPTION", false));
    NUISystem::CText* descriptionText = static_cast<NUISystem::CText*>(description.Get());
    const NGameText::CDataBank& guideBank = CMainGameComponent::Get()->GetTextBank();
    descriptionText->SetValue(guideBank.GetTextBySymbol("TEXT_GUI_MENUGUIDE_WEAPONS_MELEE_PC"), true, true);
    meleeEntry->AddChild(description);
    viewport->AddFakeChild(description.Get());
    frame->AddPositionChild(description.Get());
    CCountedPointer<NUISystem::CComponent> meleeSubtitle(manager->CreateComponent("PC_SUBTITLE", false));
    static_cast<NUISystem::CText*>(meleeSubtitle.Get())->SetValue(meleeText, true, true);
    meleeEntry->AddChild(meleeSubtitle);
    frame->AddPositionChild(meleeSubtitle.Get());

    // ranged entry
    CWideString rangedText = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol(miscDef->WeaponCatRangedString.ToCharString());
    if (!rangedItems.empty()) {
        rangedText += CTCInventoryStats::GetXString();
        rangedText += GFIntToWideString(rangedItems.size());
    }
    CCountedPointer<NUISystem::CComponent> rangedEntry(manager->CreateMenuEntryComponent(rangedText, 0.0f, 1.0f,
        "PC_MENU_ENTRY_BRANCH_TEMPLATE", 0.0f, CCharString(""), 0.0f, CCharString("PC_BUTTON_BASTARD")));
    list->AddScrollingChildAndSetOffsets(rangedEntry);
    description.Reset(manager->CreateComponent("PC_DESCRIPTION", false));
    descriptionText = static_cast<NUISystem::CText*>(description.Get());
    descriptionText->SetValue(guideBank.GetTextBySymbol("TEXT_GUI_MENUGUIDE_WEAPONS_RANGED_PC"), true, true);
    rangedEntry->AddChild(description);
    viewport->AddFakeChild(description.Get());
    frame->AddPositionChild(description.Get());
    CCountedPointer<NUISystem::CComponent> rangedSubtitle(manager->CreateComponent("PC_SUBTITLE", false));
    static_cast<NUISystem::CText*>(rangedSubtitle.Get())->SetValue(rangedText, true, true);
    rangedEntry->AddChild(rangedSubtitle);
    frame->AddPositionChild(rangedSubtitle.Get());

    CCountedPointer<NUISystem::CComponent> meleeTitle(manager->CreateComponent("PC_TITLE", false));
    NUISystem::CText* meleeTitleText = static_cast<NUISystem::CText*>(meleeTitle.Get());
    if (meleeTitleText)
        meleeTitleText->SetValue("TEXT_GUI_MENU_MELEE", true, true);
    frame->AddPositionChild(meleeTitle.Get());
    CCountedPointer<NUISystem::CComponent> meleeItemTitle(manager->CreateComponent("PC_TITLE", false));
    if (!meleeItemTitle.IsNull())
        static_cast<NUISystem::CText*>(meleeItemTitle.Get())->SetValue("TEXT_GUI_MENU_MELEE", true, true);
    frame->AddPositionChild(meleeItemTitle.Get());
    CCountedPointer<NUISystem::CComponent> meleeRing(manager->CreateComponent("PC_RING_PIC_MELEE", false));
    meleeEntry->AddChild(meleeRing);
    frame->AddPositionChild(meleeRing.Get());
    CCountedPointer<NUISystem::CComponent> rangedRing(manager->CreateComponent("PC_RING_PIC_RANGED", false));
    rangedEntry->AddChild(rangedRing);
    frame->AddPositionChild(rangedRing.Get());

    // melee weapons: an unavailable entry, or the melee sub-list
    if (meleeItems.empty()) {
        meleeEntry->MakeUnavailable();
    } else {
        CCountedPointer<NUISystem::CComponent> meleeList(manager->CreateComponent("PC_SUB_LIST", false));
        NUISystem::CList* subList = static_cast<NUISystem::CList*>(meleeList.Get());
        meleeEntry->AddChild(meleeList);
        subList->AddNonScrollingChild(meleeTitle);
        subList->InitialiseOffsets(meleeItems.size());
        float damage = 0.0f;
        if (IS_THING_ALIVE(PActiveMeleeWeapon)) {
            const CTCWeapon* weapon;
            static_cast<CThing*>(PActiveMeleeWeapon.GetPItem())->PeekTC(&weapon);
            damage = weapon->GetDamage();
        }
        ConstructWeaponItemEntriesPC(meleeItems, subList, augmentationEntry, parent, manager, viewport, miscDef, damage, meleeItemTitle);
    }

    CCountedPointer<NUISystem::CComponent> rangedTitle(manager->CreateComponent("PC_TITLE", false));
    NUISystem::CText* rangedTitleText = static_cast<NUISystem::CText*>(rangedTitle.Get());
    if (rangedTitleText)
        rangedTitleText->SetValue("TEXT_GUI_MENU_RANGED", true, true);
    frame->AddPositionChild(rangedTitle.Get());
    CCountedPointer<NUISystem::CComponent> rangedItemTitle(manager->CreateComponent("PC_TITLE", false));
    NUISystem::CText* rangedItemTitleText = static_cast<NUISystem::CText*>(rangedItemTitle.Get());
    if (rangedItemTitleText)
        rangedItemTitleText->SetValue("TEXT_GUI_MENU_RANGED", true, true);
    frame->AddPositionChild(rangedItemTitle.Get());

    // ranged weapons
    if (rangedItems.empty()) {
        rangedEntry->MakeUnavailable();
    } else {
        CCountedPointer<NUISystem::CComponent> rangedList(manager->CreateComponent("PC_SUB_LIST", false));
        NUISystem::CList* subList = static_cast<NUISystem::CList*>(rangedList.Get());
        rangedEntry->AddChild(rangedList);
        subList->AddNonScrollingChild(rangedTitle);
        subList->InitialiseOffsets(rangedItems.size());
        float damage = 0.0f;
        if (IS_THING_ALIVE(PActiveRangedWeapon)) {
            CDefPointer<const CWeaponDef> weaponDef;
            static_cast<CThing*>(PActiveRangedWeapon.GetPItem())->GetPBaseDef()->GetSubDef(&weaponDef);
            CDefPointer<const CThingShotDef> shot(GetDefinitionManager().GetPDefFromGlobalIndex(weaponDef->Shot));
            damage = shot->HitThingDamage;
        }
        ConstructWeaponItemEntriesPC(rangedItems, subList, augmentationEntry, parent, manager, viewport, miscDef, damage, rangedItemTitle);
    }
    WeaponsList = list;
    return list;
}
