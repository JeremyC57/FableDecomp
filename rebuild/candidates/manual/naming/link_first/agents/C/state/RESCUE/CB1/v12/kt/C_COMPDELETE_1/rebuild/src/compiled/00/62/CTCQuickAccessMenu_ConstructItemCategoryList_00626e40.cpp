// CTCQuickAccessMenu::ConstructItemCategoryList(CWideString&, CList*, vector<pair<long,long> >&, CComponent*, bool) -- build a category and its item actions
// Leaf: ?ConstructItemCategoryList@CTCQuickAccessMenu@@AAEXAAVCWideString@@PAVCList@NUISystem@@AAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCComponent@4@_N@Z
// Unit: the file also defines GetItemsListUI 0x006276F0, whose row includes it. GetItemsListUI needs this function's body: VC7.1 then knows that the vectors it hands over do not escape.
// Inline-budget: /d2inlT59 -- 0x00626E40 calls the list's _M_insert_dispatch 0x0042B4C3 (from T62 on it expands it, 1,497 bytes for 1,471); 0x006276F0 expands its last push_back and the
// component pointer's constructor (at T58 and below 1,252 bytes for 1,260). T59, T60 and T61 give both functions their bytes; with the plain default the first one is wrong.
// _M_insert_dispatch only declared, in place of the flag, cannot be tried: the compiler stops with C1001.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_QUICKACCESSMENU_ACTIVATE_PASS27
#define FABLE_RETAIL_PASS22_INVENTORY_ITEMS_ORIGINAL_ENUM
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY
#define FABLE_RETAIL_STLP_NUISYSTEM_LIST_SIZE_OWNERS_PASS27
#define FABLE_RETAIL_STLP_LONG_LONG_STOCK_MAP_PASS33
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CDELETION_SIZE_BODIES
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_nuisystem_list_owners.h"
// Fidelity: scaffolding, not retail. Fable.exe kept the copies of units built for size of these three members of the component pointer and of the vector's three members;
// VC7.1 gives an explicit specialisation the optimize state at its place, so each stands here with the text of the shared header. The includes above set the state back.
#pragma optimize("s", on)
template<> inline void CCountedPointer<NUISystem::CComponent>::ReleaseData() // 0x004291DE
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
template<> inline CCountedPointer<NUISystem::CComponent>::~CCountedPointer() { ReleaseData(); } // 0x00429C53
template<> inline CCountedPointer<NUISystem::CComponent>::CCountedPointer(NUISystem::CComponent* data) : Data(data) { if (Data) Info = new CCPPointerInfo(1, DeleteData, (void*)Data); else Info = 0; } // 0x00429C15
namespace std {
template<> inline pair<long, long>* __fastcall __uninitialized_copy(pair<long, long>* first, pair<long, long>* last, pair<long, long>* result, const __false_type&) // 0x00592D43
{
    pair<long, long>* cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
}
#pragma optimize("", on)
#pragma optimize("y", off)
#pragma optimize("s", on)
namespace std {
typedef pair<long, long> QuickAccessInventoryPair;
// Inline-budget: __declspec(noinline) on _M_insert_overflow -- GetItemsListUI 0x006276F0 calls 0x0059400C from the push_back that it expands (0x006278C0); without the mark it
// expands this body as well and has 1,412 bytes for 1,260. The body has to be visible: with it only declared the vectors escape and the function has 1,244 bytes.
template<> __declspec(noinline) inline void vector<QuickAccessInventoryPair, allocator<QuickAccessInventoryPair> >::_M_insert_overflow(
    iterator position, const QuickAccessInventoryPair& item, const __false_type&, size_type fillLength, bool atEnd)
{
    const size_type oldSize = size();
    const size_type length = oldSize + (max)(oldSize, fillLength);
    QuickAccessInventoryPair* newStart = this->_M_end_of_storage.allocate(length);
    QuickAccessInventoryPair* newFinish = __uninitialized_copy(this->_M_start, position, newStart, __false_type());
    if (fillLength == 1) {
        _Construct(newFinish, item);
        ++newFinish;
    } else {
        newFinish = __uninitialized_fill_n(newFinish, fillLength, item, __false_type());
    }
    if (!atEnd)
        newFinish = __uninitialized_copy(position, this->_M_finish, newFinish, __false_type());
    _M_clear();
    _M_set(newStart, newFinish, newStart + length);
}

template<> inline void vector<QuickAccessInventoryPair, allocator<QuickAccessInventoryPair> >::push_back(const QuickAccessInventoryPair& pair)
{
    if (this->_M_finish != this->_M_end_of_storage._M_data) {
        _Construct(this->_M_finish, pair);
        ++this->_M_finish;
    } else {
        _M_insert_overflow(this->_M_finish, pair, _IsPODType(), 1, true);
    }
}
}
#pragma optimize("", on)
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/CTCInventoryStats.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCQuickAccessMenu.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"

inline CWideString __fastcall GFIntToWideString(long value)
{
    CWideString text;
    text.Sprintf(L"%d",value);
    return text;
}
void CTCQuickAccessMenu::ConstructItemCategoryList(CWideString& menuparam,NUISystem::CList* plist,std::vector<std::pair<long,long> >& items,NUISystem::CComponent* ptop_list,bool is_gifts)
{
    using namespace NUISystem;
    CManager* pmanager=CManager::GetInstance();
    CWideString menu_title(menuparam);
    unsigned long total_amount=0;
    for(unsigned long count=0;count<items.size();++count) total_amount+=items[count].second;
    if(!items.empty()) {
        menu_title+=CTCInventoryStats::GetXString();
        menu_title+=GFIntToWideString(total_amount);
    }
    CCountedPointer<CComponent> pmenu_entry_cat(pmanager->CreateMenuEntryComponent(menu_title,0.0f,1.0f,"UI_WEAPON_MENU_ENTRY_BRANCH_TEMPLATE_NEW_FOR_QUICK_ACCESS",0.0f,"",0.0f,"PC_BUTTON_BASTARD"));
    plist->AddScrollingChildAndSetOffsets(pmenu_entry_cat);
    if(items.empty()) {
        CComponent* arrow=pmenu_entry_cat->FindChild("UI_SELECTION_ARROW_RIGHT");
        if(arrow) {
            CDeletion delete_arrow;
            delete_arrow.Method=CDeletion::UI_DELETE_THIS_INSTANCE;
            arrow->SetDeletion(delete_arrow);
        }
        pmenu_entry_cat->MakeUnavailable();
    } else {
        std::map<long,long> thingmap;
        for(long count=0;count<(long)items.size();++count) {
            long key=items[count].first;
            std::map<long,long>::iterator found=thingmap.find(key);
            if(found==thingmap.end()) thingmap.insert(std::pair<long,long>(key,items[count].second));
            else found->second+=items[count].second;
        }
        CCountedPointer<CComponent> plist_cat_component(pmanager->CreateComponent("UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS",false));
        CList* plist_cat=static_cast<CList*>(plist_cat_component.Get());
        pmenu_entry_cat->AddChild(plist_cat_component);
        plist_cat->InitialiseOffsets(thingmap.size());
        bool usable=true;
        const CTCTargetingBase* targeting;
        if(is_gifts && ParentThing->PeekTC(&targeting) && !IS_THING_ALIVE(targeting->GetPTargetedThing())) usable=false;
        CCharString action_list_component_name(usable?"UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS":"UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS_CANT_USE");
        CCountedPointer<CComponent> pactions_list(CManager::GetInstance()->CreateComponent(action_list_component_name,false));
        CList* pactions_list_ptr=static_cast<CList*>(pactions_list.Get());
        pactions_list_ptr->SetDefaultChild(0L);
        if(!usable) {
            CComponent* unavailable=pactions_list_ptr->FindChild("UI_MENU_ENTRY_QUICK_ACCESS_ITEM_ACTION_NOT_USE");
            CComponent* arrow=unavailable->FindChild("UI_SELECTION_ARROW_RIGHT_FOR_QUICK_ACCESS");
            if(arrow) {
                CDeletion delete_arrow;
                delete_arrow.Method=CDeletion::UI_DELETE_THIS_INSTANCE;
                arrow->SetDeletion(delete_arrow);
            }
            unavailable->MakeUnavailable();
        }
        ContructItemLists(thingmap,plist_cat,ptop_list,pactions_list);
    }
}

using namespace NUISystem;
// 0x006276F0
CComponent* CTCQuickAccessMenu::GetItemsListUI(long& numItems, CComponent* parent)
{
    CCountedPointer<CComponent> actions(CManager::GetInstance()->CreateComponent("UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS", false));
    CTCInventory* inventory;
    ParentThing->GetTC(&inventory);
    std::vector<std::pair<long, long> > items;
    std::vector<std::pair<long, long> > trophies;
    std::vector<std::pair<long, long> > potions;
    std::vector<std::pair<long, long> > gifts;
    std::vector<std::pair<long, long> > produce;
    std::vector<std::pair<long, long> > others;
    inventory->GetAllItems(items);
    numItems = 0;
    for (unsigned long i = 0; i < items.size(); ++i) {
        if (CTCInventoryItem::IsExpression(items[i].first))
            continue;
        switch (CTCInventoryItem::GetUIInventoryCategory(items[i].first)) {
        case UI_INVENTORY_CATEGORY_TROPHIES: trophies.push_back(items[i]); break;
        case UI_INVENTORY_CATEGORY_POTIONS: potions.push_back(items[i]); break;
        case UI_INVENTORY_CATEGORY_GIFTS: gifts.push_back(items[i]); break;
        case UI_INVENTORY_CATEGORY_PRODUCE: produce.push_back(items[i]); break;
        case UI_INVENTORY_CATEGORY_OTHER: others.push_back(items[i]); break;
        default: others.push_back(items[i]); break;
        }
        numItems += items[i].second;
    }
    CManager* manager = CManager::GetInstance();
    CList* list = 0;
    if (!trophies.empty() || !potions.empty() || !gifts.empty() || !produce.empty() || !others.empty()) {
        list = static_cast<CList*>(manager->CreateComponent("UI_LIST_WIELD_AUGMENT_TEMPLATE_QUICK_ACCESS", false));
        list->InitialiseOffsets(5);
        CWideString name;
        name = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_TROPHIES");
        ConstructItemCategoryList(name, list, trophies, parent, false);
        name = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_POTIONS");
        ConstructItemCategoryList(name, list, potions, parent, false);
        name = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_GIFTS");
        ConstructItemCategoryList(name, list, gifts, parent, true);
        name = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_PRODUCE");
        ConstructItemCategoryList(name, list, produce, parent, false);
        name = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_OTHERS");
        ConstructItemCategoryList(name, list, others, parent, false);
    }
    return list;
}
// VC7.1 gives template members the state at the end of the file: the pointer's members are size-shaped in Fable.exe.
