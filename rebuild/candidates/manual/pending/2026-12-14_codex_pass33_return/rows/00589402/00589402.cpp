#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY_SON_TU
#define FABLE_RETAIL_STLP_ACTION_PARAM_LIST_SIZE_OWNERS_PASS26
#define FABLE_RETAIL_STLP_ACTION_PARAM_LIST_ALLOCATE_INLINE_PASS26
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#ifdef _MSC_VER
#pragma optimize("s",on)
#pragma optimize("y",on)
#endif
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_CCLICKABLE_SHARED_ACTION
#define FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#define FABLE_RETAIL_CMENUENTRY_UNSELECTED_VISIBLE
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_ECLOTHINGCOVERSAREA_ENUM
#define FABLE_RETAIL_UI_TEXT_GETVALUE_MUTABLE_PASS29
// Leaf: ?GetStyleCardsListUIComponentPC@CTCInventory@@QAEXJJJPAVCComponent@NUISystem@@@Z
// Flags: /O2 /Oy /W3
// Retail: Fable.exe 0x00589402, 1582 bytes, thiscall.

#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR

#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CCOMPONENT
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR

#define FABLE_RETAIL_CTCINVENTORY_STYLEENTRY
#define FABLE_RETAIL_CTCINVENTORY_STYLECARDS_LIST
#define FABLE_RETAIL_CTCINVENTORY_STYLECARDS_PC_PASS32
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_CTCINVENTORYITEM_CARDDEFS
#define FABLE_RETAIL_CTATTOODEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CHAIRCARDDEF
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#include "fable_compiler.h"
#include "engine/GFDebugPDynamicCast.h"
#include "fable_string.h"
#include "stlport/fable_action_params_list.h"
#ifdef _MSC_VER
#pragma optimize("t",on)
#pragma optimize("y",on)
#endif
namespace std {
template<> inline pair<long,long>* FABLE_FASTCALL __uninitialized_fill_n<pair<long,long>*,unsigned int,pair<long,long> >(pair<long,long>* first,unsigned int n,const pair<long,long>& x,const __false_type&) {
    pair<long,long>* cur=first;
    for(;n>0;--n,++cur) _Construct(&*cur,x);
    return cur;
}
}

#ifdef _MSC_VER
#pragma optimize("s",on)
#pragma optimize("y",on)
#endif

#include "stlport/fable_map.h"
#include "engine/CTCBase.h"
#include "engine/CCountedPointer.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInventoryStats.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CText.h"
#define FABLE_RETAIL_PASS22_INVENTORY_ITEMS_ORIGINAL_ENUM
#include "engine/EUIInventoryCategory.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CHairCardDef.h"
#include "engine/CTattooDef.h"
#include "engine/fable_nscript_forward.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CGameDefinitionManager.h"

#include "engine/NUISystem_CMenuEntry.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_EActionType.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamString.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
using namespace NUISystem;
#define FABLE_RETAIL_GFINTTOWIDESTRING_DECL_ONLY_PASS29
#include "engine/GFIntToWideString.h"
#ifdef GAME_COMP_DEBUG
#define FABLE_RETAIL_CARRAY_DEBUG_MESSAGE_PASS29
#include "engine/CDebugManager.h"
#if defined(_MSC_VER)
extern "C" __declspec(dllimport) int __stdcall IsDebuggerPresent(void);
#define STYLE_CARD_BREAK() do { if (IsDebuggerPresent()) __debugbreak(); } while (false)
#else
#include <cassert>
#define STYLE_CARD_BREAK() assert(false)
#endif
extern CDebugManager* GPLibDebugManager;
CCharString FABLE_FASTCALL operator+(const CCharString&, const char*);
#define STYLE_CARD_SUCCESS(condition, line) do { \
    if (!(condition) && (!GPLibDebugManager || GPLibDebugManager->DoErrorMessage( \
            CCharString("Failed success assert on ") + "NOT db.IsNull() && db->GetSubDef(&pappearance_modifier_def)", \
            CCharString(""), CWideString(L"tc_inventory.cpp"), (line), NDebugManager::ERROR_TYPE_CRITICAL))) \
        STYLE_CARD_BREAK(); \
} while (false)
#else
#define STYLE_CARD_SUCCESS(condition, line) ((void)(condition))
#endif

void CTCInventory::GetStyleCardsListUIComponentPC(long tot_num_haircut_cards, long tot_num_facial_hair_cards, long tot_num_tattoo_cards, CComponent* pparent_list)
{
    CManager* pmanager = CManager::GetInstance();
    CComponent* pframe = pparent_list->FindChild("PC_UI_FRAME");
    std::vector<std::pair<long, long> > all_items;
    std::vector<std::pair<long, long> > haircut;
    std::vector<std::pair<long, long> > facial_hair;
    std::vector<std::pair<long, long> > tattoo;
    GetAllItems(all_items);
    for (std::vector<std::pair<long, long> >::iterator it = all_items.begin(); it != all_items.end(); ) {
        if (CTCInventoryItem::IsBook(it->first))
            it = all_items.erase(it);
        else
            ++it;
    }
    for (unsigned long count = 0; count < all_items.size(); ++count) {
        if (CTCInventoryItem::IsExpression(all_items[count].first))
            continue;
        switch (CTCInventoryItem::GetUIInventoryCategory(all_items[count].first)) {
        case UI_INVENTORY_CATEGORY_TROPHIES:
        case UI_INVENTORY_CATEGORY_POTIONS:
        case UI_INVENTORY_CATEGORY_GIFTS:
        case UI_INVENTORY_CATEGORY_PRODUCE:
            break;
        case UI_INVENTORY_CATEGORY_OTHER: {
            CDefPointer<const CHairCardDef> phair_card_def = CTCInventoryItem::GetHairCardDef(all_items[count].first);
            CDefPointer<const CTattooDef> ptattoo_def = CTCInventoryItem::GetTattooCardDef(all_items[count].first);
            if (!phair_card_def.IsNull() || !ptattoo_def.IsNull()) {
                if (!phair_card_def.IsNull()) {
                    CDefPointer<const CDefClassBase> db = GetDefinitionManager().GetPDefFromGlobalIndex(phair_card_def->HairObject);
                    CDefPointer<const CAppearanceModifierDef> pappearance_modifier_def;
                    STYLE_CARD_SUCCESS(!db.IsNull() && db->GetSubDef(&pappearance_modifier_def), 6459);
                    if (!pappearance_modifier_def.IsNull()) {
                        if ((pappearance_modifier_def->CoversBodyAreaFlags & COVERS_BODY_AREA_FACE) || (pappearance_modifier_def->CoversBodyAreaFlags & COVERS_BODY_AREA_MOUSTACHE))
                            facial_hair.push_back(all_items[count]);
                        else if (pappearance_modifier_def->CoversBodyAreaFlags & COVERS_BODY_AREA_HEAD)
                            haircut.push_back(all_items[count]);
                    }
                } else if (!ptattoo_def.IsNull() && !ptattoo_def->IsInvalidCustomTattoo()) {
                    tattoo.push_back(all_items[count]);
                }
            }
            break;
        }
        default: {
            CDefPointer<const CHairCardDef> phair_card_def = CTCInventoryItem::GetHairCardDef(all_items[count].first);
            CDefPointer<const CTattooDef> ptattoo_def = CTCInventoryItem::GetTattooCardDef(all_items[count].first);
            if (!phair_card_def.IsNull() || !ptattoo_def.IsNull()) {
                if (!phair_card_def.IsNull()) {
                    CDefPointer<const CDefClassBase> db = GetDefinitionManager().GetPDefFromGlobalIndex(phair_card_def->HairObject);
                    CDefPointer<const CAppearanceModifierDef> pappearance_modifier_def;
                    STYLE_CARD_SUCCESS(!db.IsNull() && db->GetSubDef(&pappearance_modifier_def), 6496);
                    if (!pappearance_modifier_def.IsNull()) {
                        if ((pappearance_modifier_def->CoversBodyAreaFlags & COVERS_BODY_AREA_FACE) || (pappearance_modifier_def->CoversBodyAreaFlags & COVERS_BODY_AREA_MOUSTACHE))
                            facial_hair.push_back(all_items[count]);
                        else if (pappearance_modifier_def->CoversBodyAreaFlags & COVERS_BODY_AREA_HEAD)
                            haircut.push_back(all_items[count]);
                    }
                } else if (!ptattoo_def.IsNull() && !ptattoo_def->IsInvalidCustomTattoo()) {
                    tattoo.push_back(all_items[count]);
                }
            }
            break;
        }
        }
    }
    CComponent* pmenu_entry = 0;
    CComponent* pmenu_entry_title = 0;
    NUISystem::CText* pmenu_entry_title_real = 0;
    CWideString title_value;
    CComponent* pmenu_entry_subtitle = 0;
    NUISystem::CText* pmenu_entry_subtitle_real = 0;
    pmenu_entry = pparent_list->FindChild("PC_MENU_ENTRY_HAIRCUTS");
    ConstructStyleEntryPC(pmenu_entry, haircut, pframe, "PC_HAIRCUTS_TITLE", pparent_list);
    pmenu_entry_title = pmenu_entry->FindChild("PC_HAIRCUTS_BUTTON");
    pmenu_entry_title = pmenu_entry_title->FindChild("PC_TEXT_HAIRCUTS");
    pmenu_entry_title_real = GFDebugPDynamicCast(pmenu_entry_title,(NUISystem::CText*)0);
    title_value = pmenu_entry_title_real->GetValue();
    title_value += CTCInventoryStats::GetXString();
    title_value += GFIntToWideString(tot_num_haircut_cards);
    pmenu_entry_title_real->SetValue(title_value, true, true);
    pmenu_entry_subtitle = pmenu_entry->FindChild("PC_HAIRCUTS_SUBTITLE");
    if (pmenu_entry_subtitle) {
        pmenu_entry_subtitle_real = GFDebugPDynamicCast(pmenu_entry_subtitle, (NUISystem::CText*)0);
        pmenu_entry_subtitle_real->SetValue(title_value, true, true);
    }

    pmenu_entry = pparent_list->FindChild("PC_MENU_ENTRY_FACIAL_HAIR");
    ConstructStyleEntryPC(pmenu_entry, facial_hair, pframe, "PC_FACIAL_HAIR_TITLE", pparent_list);
    pmenu_entry_title = pmenu_entry->FindChild("PC_FACIAL_HAIR_BUTTON");
    pmenu_entry_title = pmenu_entry_title->FindChild("PC_TEXT_FACIAL_HAIR");
    pmenu_entry_title_real = GFDebugPDynamicCast(pmenu_entry_title,(NUISystem::CText*)0);
    title_value = pmenu_entry_title_real->GetValue();
    title_value += CTCInventoryStats::GetXString();
    title_value += GFIntToWideString(tot_num_facial_hair_cards);
    pmenu_entry_title_real->SetValue(title_value, true, true);
    pmenu_entry_subtitle = pmenu_entry->FindChild("PC_FACIAL_HAIR_SUBTITLE");
    if (pmenu_entry_subtitle) {
        pmenu_entry_subtitle_real = GFDebugPDynamicCast(pmenu_entry_subtitle, (NUISystem::CText*)0);
        pmenu_entry_subtitle_real->SetValue(title_value, true, true);
    }

    pmenu_entry = pparent_list->FindChild("PC_MENU_ENTRY_TATTOOS");
    ConstructStyleEntryPC(pmenu_entry, tattoo, pframe, "PC_TATTOOS_TITLE", pparent_list);
    pmenu_entry_title = pmenu_entry->FindChild("PC_TATTOOS_BUTTON");
    pmenu_entry_title = pmenu_entry_title->FindChild("PC_TEXT_TATTOOS");
    pmenu_entry_title_real = GFDebugPDynamicCast(pmenu_entry_title,(NUISystem::CText*)0);
    title_value = pmenu_entry_title_real->GetValue();
    title_value += CTCInventoryStats::GetXString();
    title_value += GFIntToWideString(tot_num_tattoo_cards);
    pmenu_entry_title_real->SetValue(title_value, true, true);
    pmenu_entry_subtitle = pmenu_entry->FindChild("PC_TATTOOS_SUBTITLE");
    if (pmenu_entry_subtitle) {
        pmenu_entry_subtitle_real = GFDebugPDynamicCast(pmenu_entry_subtitle, (NUISystem::CText*)0);
        pmenu_entry_subtitle_real->SetValue(title_value, true, true);
    }

}



#undef STYLE_CARD_SUCCESS
#ifdef STYLE_CARD_BREAK
#undef STYLE_CARD_BREAK
#endif

// Retail 0058315B.
inline void CTCInventory::ConstructStyleEntryPC(CComponent* pcomponent, std::vector<std::pair<long, long> >& vectorofstuff, CComponent* pframe,
                                         const CCharString& titlename, CComponent* pparent_list)
{
    CManager* pmanager = CManager::GetInstance();
    CMenuEntry* preal = GFDebugPDynamicCast(pcomponent, (CMenuEntry*)0);
    if (vectorofstuff.empty()) {
        preal->MakeUnavailable();
        return;
    }
    CCountedPointer<CComponent> plist(pmanager->CreateComponent("PC_SUB_LIST", false));
    CList* plist_real = GFDebugPDynamicCast(plist.Get(), (CList*)0);
    CCountedPointer<CComponent> ptitle(pmanager->CreateComponent(titlename, false));
    plist_real->AddNonScrollingChild(ptitle);
    if (pframe)
        pframe->AddPositionChild(ptitle.Get());
    plist_real->InitialiseOffsets(vectorofstuff.size());
    for (std::vector<std::pair<long, long> >::iterator it = vectorofstuff.begin(), endit = vectorofstuff.end(); it != endit; ++it) {
        long def_index = it->first;
        long number_of_these = it->second;
        CCountedPointer<CComponent> pmenu_entry;
        pmenu_entry.Reset(pmanager->CreateMenuEntryComponent(CTCInventoryItem::GetDescription(def_index), 0.0f, 1.0f, "PC_MENU_ENTRY_TEMPLATE",
                                                 0.0f, "", 0.0f, "PC_BUTTON_BASTARD"));
        CMenuEntry* pmenu_entry_real = GFDebugPDynamicCast(pmenu_entry.Get(), (CMenuEntry*)0);
        CCountedPointer<CAction> paction_load_mesh(new CAction);
        paction_load_mesh->ActionType = UI_ACTION_ADD_MESH_CHILD;
        paction_load_mesh->UIActionParams.push_back(new CActionParamSLONG(def_index));
        paction_load_mesh->AddParam(pmenu_entry.Get(), paction_load_mesh);
        CWideString component_type(L"PC_MODEL");
        paction_load_mesh->UIActionParams.push_back(new CActionParamString(component_type));
        paction_load_mesh->AddParam(pframe, paction_load_mesh);
        pmenu_entry->AddActionOnSelected(paction_load_mesh);
        CCountedPointer<CAction> paction_unload_mesh(new CAction);
        paction_unload_mesh->ActionType = UI_ACTION_REMOVE_MESH_CHILD;
        paction_unload_mesh->AddParam(pmenu_entry.Get(), paction_unload_mesh);
        pmenu_entry_real->AddActionOnUnselected(paction_unload_mesh);
        CCountedPointer<CAction> paction_load_item_description(new CAction);
        paction_load_item_description->ActionType = UI_ACTION_LOAD_ITEM_DESC;
        paction_load_item_description->UIActionParams.push_back(new CActionParamSLONG(def_index));
        CComponent* pviewport = pparent_list->FindChild("PC_DESCRIPTION_VIEWPORT");
        paction_load_item_description->AddParam(pviewport, paction_load_item_description);
        paction_load_item_description->AddParam(pmenu_entry.Get(), paction_load_item_description);
        paction_load_item_description->UIActionParams.push_back(new CActionParamSLONG(number_of_these));
        paction_load_item_description->AddParam(pframe, paction_load_item_description);
        pmenu_entry->AddActionOnSelected(paction_load_item_description);
        CCountedPointer<CAction> paction_unload_item_description(new CAction);
        paction_unload_item_description->ActionType = UI_ACTION_UNLOAD_ITEM_DESC;
        paction_unload_item_description->AddParam(pmenu_entry.Get(), paction_unload_item_description);
        pmenu_entry_real->AddActionOnUnselected(paction_unload_item_description);
        CCountedPointer<CAction> paction_load_item_name(new CAction);
        paction_load_item_name->ActionType = UI_ACTION_LOAD_ITEM_MENU_ENTRY_NAME;
        paction_load_item_name->UIActionParams.push_back(new CActionParamSLONG(def_index));
        paction_load_item_name->AddParam(pmenu_entry.Get(), paction_load_item_name);
        paction_load_item_name->UIActionParams.push_back(new CActionParamSLONG(number_of_these));
        pmenu_entry_real->AddActionOnVisible(paction_load_item_name);
        plist_real->AddScrollingChildAndSetOffsets(pmenu_entry);
    }
    pcomponent->AddChildDynamically(plist);
    pcomponent->SetName("STYLE_CARDS_LIST");
    CCountedPointer<CAction> paction_delete(new CAction);
    paction_delete->ActionType = UI_ACTION_TYPE_DELETE;
    paction_delete->UIActionParams.push_back(pcomponent);
    pcomponent->AddActionOnInactive(paction_delete);
}


#ifdef _MSC_VER
#pragma optimize("s",on)
#pragma optimize("y",on)
#endif
