// CTCQuickAccessMenu::GetItemsListUI(long& numItems, NUISystem::CComponent* parent) -- build the quick-access items list: sort the hero's inventory (expressions skipped) into trophies / potions / gifts / produce / others by UI category, count the items, and when any category is non-empty create the list component and add one category entry per tab (gifts checked for a usable target)
// Leaf: ?GetItemsListUI@CTCQuickAccessMenu@@AAEPAVCComponent@NUISystem@@AAJPAV23@@Z
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006276F0, length 1260 bytes, `ret 8`.
// Callees: CManager::GetInstance @ 0x0041E5F2, CManager::CreateComponent @ 0x0041DB1D, CThing::GetTC<CTCInventory>
//   (inline, interface 0x11, CVectorMap::LowerBound @ 0x0040F020 inlined), NInventory::CTCInventoryBase::GetAllItems @ 0x005BF482,
//   CTCInventoryItem::IsExpression @ 0x005D9830, CTCInventoryItem::GetUIInventoryCategory @ 0x005D96F0, std::vector::push_back
//   (STLport 4.6, _M_insert_overflow out of class), NUISystem::CList::InitialiseOffsets (vtable +0x270),
//   NGameText::CDataBank::GetTextBySymbol @ 0x009C95E0 via CMainGameComponent::Get() @ 0x013B86A0 (PTextBank +0x14),
//   CWideString ctor/dtor/operator= @ 0x0099AED0 / 0x0099B510 / 0x0099B7D0, ConstructItemCategoryList @ 0x00626E40 (same TU).
// Names (PDB): every function, member and class here is spelled from FableWin.pdb / Ego_r.pdb; mangled leaf identical to FableWin.
// Layout: Ego_r.pdb CTCQuickAccessMenu : CTCBase (ParentThing via engine/CTCBase.h); retail CThing interface bitset +0x20 / map +0x44.
// Shape: authored in one file with ConstructItemCategoryList (retail neighbours in one TU); the STLport list / _Rb_tree / vector
//   bodies are the real 4.6 text so the out-of-line COMDATs (insert_unique @ 0x004E539F, _M_erase, ~list @ 0x0042ABCA) bind as retail.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_QUICKACCESSMENU_ACTIVATE_PASS27
#define FABLE_RETAIL_PASS22_INVENTORY_ITEMS_ORIGINAL_ENUM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_BITSET_TEST_SPEED_BODY
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_INVENTORY_EXPRESSIONS_PASS26
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY
#define FABLE_RETAIL_CMANAGER
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInventoryItem.h"
#include "engine/CTCQuickAccessMenu.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"

using namespace NUISystem;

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
        case UI_INVENTORY_CATEGORY_TROPHIES: {
            const std::pair<long, long>& item = items[i];
#pragma inline_depth(0)
            trophies.push_back(item);
#pragma inline_depth()
            break;
        }
        case UI_INVENTORY_CATEGORY_POTIONS: {
            const std::pair<long, long>& item = items[i];
#pragma inline_depth(0)
            potions.push_back(item);
#pragma inline_depth()
            break;
        }
        case UI_INVENTORY_CATEGORY_GIFTS: {
            const std::pair<long, long>& item = items[i];
#pragma inline_depth(0)
            gifts.push_back(item);
#pragma inline_depth()
            break;
        }
        case UI_INVENTORY_CATEGORY_PRODUCE: {
            const std::pair<long, long>& item = items[i];
#pragma inline_depth(0)
            produce.push_back(item);
#pragma inline_depth()
            break;
        }
        case UI_INVENTORY_CATEGORY_OTHER: {
            const std::pair<long, long>& item = items[i];
#pragma inline_depth(0)
            others.push_back(item);
#pragma inline_depth()
            break;
        }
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
#pragma optimize("y", off)
#pragma optimize("s", on)
