#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27
#define FABLE_RETAIL_CACTIONPARAMULONG_INLINE_DTOR
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_CTCINVENTORY_ITEMCATEGORYLIST
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE   // map<long,long>::find is the member template here: 0x005937E1 calls _M_find 0x00592F92
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CTCINVENTORY_ITEMENTRY
#define FABLE_RETAIL_CCLICKABLE_SHARED_ACTION
// Build the five PC inventory lists and their quick-access slot actions.
// Leaf: ?GetItemsListUIComponentPC@CTCInventory@@QAEPAVCComponent@NUISystem@@PAV23@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CABILITYDEF_SUBDEF
#define FABLE_RETAIL_CABILITYDEF_STATGETTYPENAME
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CTCINVENTORY_PCMENUS
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY
#define FABLE_RETAIL_CTCINVENTORYITEM_CARDDEFS
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CACTIONPARAMULONG
#define FABLE_RETAIL_INVENTORY_EXPRESSIONS_PASS26
#ifdef _MSC_VER
#pragma optimize("t",on)
#pragma optimize("y",on)
#endif
#include "stlport/fable_containers.h"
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
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamULONG.h"
#ifdef _MSC_VER
#pragma optimize("t",on)
#pragma optimize("y",on)
#endif
#include "engine/GFDebugPDynamicCast.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventory.h"
#include "engine/CThingObjectDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CSprite.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/NUISystem_CActionParamULONG.h"
#include "engine/fable_script_text.h"
#include "engine/CCountedPointer.h"
#include "engine/_quarantine/CAbilityDef.h"

using NUISystem::CComponent;
using NUISystem::CList;
using NUISystem::CSprite;
using NUISystem::CAction;
using NUISystem::CActionParamSLONG;
using NUISystem::CActionParamULONG;

namespace { CCharString TITLE_NAME("ITEMS TITLE"); }

#include "engine/CThing.h"
#include "engine/CTCTargetingBase.h"
#include "engine/ThingAlive.h"
#include "engine/NUISystem_CText.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/CTCInventoryStats.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
CComponent* CTCInventory::GetItemsListUIComponentPC(CComponent* pparent_list)
{
    NUISystem::CManager* pmanager = NUISystem::CManager::GetInstance();
    CComponent* pframe = pparent_list->FindChild("PC_UI_FRAME");
    ItemsMenuEntries.clear();
    AssignedIcons.clear();

    std::vector<std::pair<long, long> > all_items;
    std::vector<std::pair<long, long> > trophies;
    std::vector<std::pair<long, long> > potions;
    std::vector<std::pair<long, long> > gifts;
    std::vector<std::pair<long, long> > produce;
    std::vector<std::pair<long, long> > other;
    GetAllItems(all_items);
    for (std::vector<std::pair<long, long> >::iterator it = all_items.begin(); it != all_items.end();) {
        if (CTCInventoryItem::IsBook(it->first))
            it = all_items.erase(it);
        else
            ++it;
    }
    for (unsigned long count = 0; count < all_items.size(); ++count) {
        bool is_a_spell = false;
        CDefPointer<const CThingObjectDef> pobject_def;
        CMainGameComponent::Get()->PeekDefinitionManager().GetDef(all_items[count].first, &pobject_def);
        CDefPointer<const CAbilityDef> pability_def;
        if (!pobject_def.IsNull() && pobject_def->GetSubDef(&pability_def))
            is_a_spell = true;
        if (!is_a_spell && !CTCInventoryItem::IsExpression(all_items[count].first)) {
            CDefPointer<const CHairCardDef> phair_card_def = CTCInventoryItem::GetHairCardDef(all_items[count].first);
            CDefPointer<const CTattooDef> ptattoo_def = CTCInventoryItem::GetTattooCardDef(all_items[count].first);
            if (!phair_card_def.IsNull() || !ptattoo_def.IsNull())
                continue;
            switch (CTCInventoryItem::GetUIInventoryCategory(all_items[count].first)) {
            case 0:  trophies.push_back(all_items[count]); break;
            case 1:  potions.push_back(all_items[count]);  break;
            case 2:  gifts.push_back(all_items[count]);    break;
            case 3:  produce.push_back(all_items[count]);  break;
            case 4:  other.push_back(all_items[count]);   break;
            default: other.push_back(all_items[count]);   break;
            }
        }
    }

    CComponent* pcomponent = pmanager->CreateComponent("PC_SUB_LIST", false);
    CList* plist = static_cast<CList*>(pcomponent);
    CCountedPointer<CComponent> pexpressions_container(pmanager->CreateComponent("PC_EXPRESSIONS_ITEMS_CONTAINMENT_CONTAINER", false));
    plist->AddNonScrollingChild(pexpressions_container);
    CCountedPointer<CComponent> pdummy_bottom_left(pmanager->CreateComponent("PC_POSITION_DUMMY_BOTTOM_LEFT", false));
    plist->AddNonScrollingChild(pdummy_bottom_left);
    pdummy_bottom_left->AddPositionChild(pexpressions_container.Get());

    std::vector<long>& assigned_things = GetQuickAccessItems();
    for (unsigned long count = 0; count < assigned_things.size(); ++count) {
        CCharString name = "PC_EXPRESSION_ITEM_CONTAINMENT_" + GFIntToCharString(count + 1);
        CComponent* pexpression_containment = plist->FindChild(name);
        if (pexpression_containment) {
            CCountedPointer<CAction> paction_observe(new CAction);
            paction_observe->ActionType = NUISystem::UI_ACTION_TYPE_OBSERVE_EVENT;
            paction_observe->AddParam(pexpression_containment, paction_observe);
            paction_observe->UIActionParams.push_back(new CActionParamULONG(NUISystem::UI_EVENT_MOUSE_MOVEMENT));
            plist->AddActionOnSelected(paction_observe);
            CCountedPointer<CAction> paction_observe_dropped_event(new CAction);
            paction_observe_dropped_event->ActionType = NUISystem::UI_ACTION_TYPE_OBSERVE_EVENT;
            paction_observe_dropped_event->AddParam(pexpression_containment, paction_observe_dropped_event);
            paction_observe_dropped_event->UIActionParams.push_back(new CActionParamULONG(NUISystem::UI_EVENT_COMPONENT_DROPPED));
            plist->AddActionOnSelected(paction_observe_dropped_event);
            CCountedPointer<CAction> paction_assign_expression(new CAction);
            paction_assign_expression->ActionType = NUISystem::UI_ACTION_TYPE_ASSIGN_SPELL_TO_ITEM_SLOT_PC;
            paction_assign_expression->AddParam(pexpression_containment, paction_assign_expression);
            paction_assign_expression->UIActionParams.push_back(new CActionParamULONG(count));
            pexpression_containment->AddAction(paction_assign_expression);
            if (assigned_things[count] == 0) {
                CCountedPointer<CComponent> pchild(pmanager->CreateComponent("PC_EXPRESSION_ITEM_INSIDE_CONTAINER", false));
                pexpression_containment->AddChild(pchild);
            } else {
                CCountedPointer<CComponent> pchild(pmanager->CreateComponent("PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_INSIDE_CONTAINER", false));
                CComponent* psprite_in_child = pchild->FindChild("PC_EXPRESSION_ITEM_ASSIGNMENT_ICON_SPRITE");
                if (psprite_in_child) {
                    CSprite* psprite_in_child_real = GFDebugPDynamicCast(psprite_in_child, (CSprite*)0);
                    if (psprite_in_child_real && assigned_things[count] != 0)
                        psprite_in_child_real->SetGraphicIndex(GetQuickAccessItemGraphicIndex(count));
                }
                CCountedPointer<CAction> paction_on_nowhere(new CAction);
                paction_on_nowhere->ActionType = NUISystem::UI_ACTION_TYPE_UNASSIGN_EXPRESSION_ITEM_PC;
                paction_on_nowhere->AddParam(pexpression_containment, paction_on_nowhere);
                paction_on_nowhere->UIActionParams.push_back(new CActionParamULONG(count));
                pchild->AddActionOnDroppedNowhere(paction_on_nowhere);
                CCountedPointer<CAction> paction_draggable_observe(new CAction);
                paction_draggable_observe->ActionType = NUISystem::UI_ACTION_TYPE_OBSERVE_EVENT;
                paction_draggable_observe->AddParam(pchild.Get(), paction_draggable_observe);
                paction_draggable_observe->UIActionParams.push_back(new CActionParamULONG(NUISystem::UI_EVENT_MOUSE_MOVEMENT));
                plist->AddActionOnSelected(paction_draggable_observe);
                CCountedPointer<CAction> paction_set_expression_to_assign(new CAction);
                paction_set_expression_to_assign->ActionType = NUISystem::UI_ACTION_TYPE_SET_EXPRESSION_ITEM_TO_ASSIGN_SWAPPING_PC;
                paction_set_expression_to_assign->UIActionParams.push_back(new CActionParamSLONG(assigned_things[count]));
                paction_set_expression_to_assign->UIActionParams.push_back(new CActionParamSLONG(count));
                paction_set_expression_to_assign->AddParam(pexpression_containment);
                pchild->AddActionOnDropped(paction_set_expression_to_assign);
                pexpression_containment->AddChild(pchild);
            }
        }
    }

    CCountedPointer<CComponent> ptitle2(pmanager->CreateComponent("PC_ITEM_TITLE", false));
    ptitle2->SetName(TITLE_NAME);
    plist->AddNonScrollingChild(ptitle2);
    if (pframe)
        pframe->AddPositionChild(ptitle2.Get());
    plist->InitialiseOffsets(5);

    const NGameText::CDataBank& rTextBank = CMainGameComponent::Get()->GetTextBank();
    CWideString menuparam;
    menuparam = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_TROPHIES");
    ConstructItemCategoryListPC(menuparam, plist, trophies, pparent_list, "PC_RING_PIC_TROPHIES", "TEXT_GUI_MENUGUIDE_ITEMS_TROPHIES", false);
    menuparam = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_POTIONS");
    ConstructItemCategoryListPC(menuparam, plist, potions, pparent_list, "PC_RING_PIC_POTIONS", "TEXT_GUI_MENUGUIDE_ITEMS_MAGICPOTIONS", false);
    menuparam = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_GIFTS");
    ConstructItemCategoryListPC(menuparam, plist, gifts, pparent_list, "PC_RING_PIC_GIFTS", "TEXT_GUI_MENUGUIDE_ITEMS_GIFTS", true);
    menuparam = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_PRODUCE");
    ConstructItemCategoryListPC(menuparam, plist, produce, pparent_list, "PC_RING_PIC_PRODUCE", "TEXT_GUI_MENUGUIDE_ITEMS_PRODUCE", false);
    menuparam = rTextBank.GetTextBySymbol("TEXT_GUI_MENU_OTHER");
    ConstructItemCategoryListPC(menuparam, plist, other, pparent_list, "PC_RING_PIC_OTHERS", "TEXT_GUI_MENUGUIDE_ITEMS_OTHERS", false);
    return plist;
}

CWideString FABLE_FASTCALL GFIntToWideString(long);
inline void CTCInventory::ConstructItemCategoryListPC(CWideString& title, NUISystem::CList* list, std::vector<std::pair<long, long> >& items,
                                               NUISystem::CComponent* owner, const CCharString& templateName,
                                               const CCharString& descriptionSymbol, bool checkUsable)
{
    NUISystem::CManager* fe = NUISystem::CManager::GetInstance();
    NUISystem::CViewport* viewport = static_cast<NUISystem::CViewport*>(owner->FindChild("PC_DESCRIPTION_VIEWPORT"));
    NUISystem::CComponent* frame = owner->FindChild("PC_UI_FRAME");
    CCountedPointer<NUISystem::CComponent> subtitle;
    CWideString caption(title);
    if (!items.empty()) {
        caption += CTCInventoryStats::GetXString();
        long total = 0;
        for (unsigned long i = 0; i < items.size(); ++i)
            total += items[i].second;
        caption += GFIntToWideString(total);
    }
    subtitle.Reset(fe->CreateComponent("PC_SUBTITLE", false));
    static_cast<NUISystem::CText*>(subtitle.Get())->SetValue(caption, true, true);
    CCountedPointer<NUISystem::CComponent> entry(fe->CreateMenuEntryComponent(caption, 0.0f, 1.0f, "PC_MENU_ENTRY_BRANCH_TEMPLATE",
                                                                              0.0f, "", 0.0f, "PC_BUTTON_BASTARD"));
    entry->AddChild(subtitle);
    if (frame)
        frame->AddPositionChild(subtitle.Get());
    list->AddScrollingChildAndSetOffsets(entry);
    CCountedPointer<NUISystem::CComponent> description = CreateMenuDescPC(descriptionSymbol);
    entry->AddChild(description);
    if (frame)
        frame->AddPositionChild(description.Get());
    viewport->AddFakeChild(description.Get());
    if (templateName != "") {
        CCountedPointer<NUISystem::CComponent> extra(fe->CreateComponent(templateName, false));
        entry->AddChild(extra);
        if (frame)
            frame->AddPositionChild(extra.Get());
    }
    if (items.empty()) {
        entry->MakeUnavailable();
    } else {
        std::map<long, long> merged;
        for (long i = 0; i < items.end() - items.begin(); ++i) {
            std::pair<long, long>* item = &items[i];
            long key = item->first;
            std::map<long, long>::iterator found = merged.find(key);
            if (found == merged.end())
                merged.insert(std::make_pair(key, item->second));
            else
                (*found).second += item->second;
        }
        CCountedPointer<NUISystem::CComponent> subList(fe->CreateComponent("PC_SUB_LIST", false));
        NUISystem::CList* sub = static_cast<NUISystem::CList*>(subList.Get());
        entry->AddChild(subList);
        sub->InitialiseOffsets(merged.size());
        CCountedPointer<NUISystem::CComponent> titleComp(fe->CreateComponent("PC_ITEM_TITLE", false));
        NUISystem::CText* titleObject = static_cast<NUISystem::CText*>(titleComp.Get());
        CWideString titleText(titleObject->GetValue());
        titleText += L": ";
        titleText += title;
        titleObject->SetValue(titleText, true, true);
        titleComp->SetName(TITLE_NAME);
        sub->AddNonScrollingChild(titleComp);
        if (frame)
            frame->AddPositionChild(titleComp.Get());
        bool usable = true;
        const CTCTargetingBase* targeting;
        if (checkUsable && ParentThing->PeekTC(TCI_TARGETING, &targeting) && !IS_THING_ALIVE(targeting->GetPTargetedThing()))
            usable = false;
        CCharString actionsListName(usable ? "PC_UI_LIST_ITEMS_ACTIONS" : "PC_UI_LIST_ITEMS_ACTIONS_CANT_USE");
        CCountedPointer<NUISystem::CComponent> actions(NUISystem::CManager::GetInstance()->CreateComponent(actionsListName, false));
        NUISystem::CList* actionsList = static_cast<NUISystem::CList*>(actions.Get());
        actionsList->SetDefaultChild((long)0);
        if (!usable) {
            NUISystem::CComponent* notUsable = actionsList->FindChild("PC_UI_MENU_ENTRY_ITEM_ACTION_NOT_USE");
            notUsable->MakeUnavailable();
            NUISystem::CComponent* icon = notUsable->FindChild("UI_ACTION_ICON");
            if (icon) {
                NUISystem::CDeletion deletion;
                deletion.Method = NUISystem::CDeletion::UI_DELETE_THIS_INSTANCE;
                icon->SetDeletion(deletion);
            }
        }
        CCountedPointer<NUISystem::CComponent> actionsTitle(fe->CreateComponent("PC_ITEM_TITLE", false));
        static_cast<NUISystem::CText*>(actionsTitle.Get())->SetValue(titleText, true, true);
        actionsTitle->SetName(TITLE_NAME);
        actionsList->AddNonScrollingChild(actionsTitle);
        if (frame)
            frame->AddPositionChild(actionsTitle.Get());
        ContructItemListsPC(merged, sub, owner, actions);
    }
}

#ifdef _MSC_VER
#pragma optimize("s",on)
#pragma optimize("y",on)
#endif
