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
// Shape: authored in one file with ConstructItemCategoryList 0x00626E40 (neighbours in one unit in Fable.exe; its body is that of its own row and must be in sight, only
//   declared this row differs) on the shared headers; was row-local models of std, NUISystem, CThing and the inventory.
// Inline-budget: inline_depth(0) -- push_back at the five case sites, called at 0x00627837 / 0x0062784D / 0x00627860 / 0x00627873 / 0x00627886 (0x005947B6); the sixth, in the
//   default case, is expanded in Fable.exe and calls _M_insert_overflow 0x0059400C at 0x006278C0. The element is bound first, because operator[] is expanded at all six.
// Inline-budget: __declspec(noinline) -- __uninitialized_copy 0x00592D43 and _M_insert_overflow 0x0059400C, both called in Fable.exe (0x00594052, 0x006278C0).
#define FABLE_RETAIL_QUICKACCESSMENU_ACTIVATE_PASS27
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCINVENTORY
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_CATEGORY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_CTCINVENTORY_QUICKACCESS
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CTCINVENTORYITEM_KINDS
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CTCTargetingBase.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/CTCInventoryStats.h"
#include "engine/CTCQuickAccessMenu.h"
#include "engine/CTCInventory.h"
#include "engine/CTCInventoryItem.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"
// Members of vector<pair<long, long> > and map<long, long> this unit calls or writes out, with the text of the STLport headers in size mode, as their homes in Fable.exe.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
typedef _Rb_tree<long, pair<const long, long>, _Select1st<pair<const long, long> >, less<long>, allocator<pair<const long, long> > > QuickMenuItemTree;
template<> template<> inline _Rb_tree_node<pair<const long, long> >* QuickMenuItemTree::_M_find<long>(const long& key) const   // 0x00592F92
{
    _Link_type y = this->_M_header._M_data;
    _Link_type x = _M_root();
    while (x != 0) {
        if (!_M_key_compare(_S_key(x), key)) { y = x; x = _S_left(x); }
        else x = _S_right(x);
    }
    if (y == this->_M_header._M_data || _M_key_compare(key, _S_key(y)))
        y = this->_M_header._M_data;
    return y;
}
template<> __declspec(noinline) inline pair<long, long>* FABLE_FASTCALL __uninitialized_copy(pair<long, long>* first, pair<long, long>* last, pair<long, long>* result, const __false_type&)   // 0x00592D43
{
    pair<long, long>* cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif
template<> __declspec(noinline) inline void vector<pair<long, long> >::_M_insert_overflow(iterator position, const pair<long, long>& x, const __false_type&, size_type fill_len, bool atend)   // 0x0059400C
{
    const size_type old_size = size();
    const size_type len = old_size + (max)(old_size, fill_len);
    iterator new_start = this->_M_end_of_storage.allocate(len);
    iterator new_finish = __uninitialized_copy(this->_M_start, position, new_start, __false_type());
    if (fill_len == 1) {
        _Construct(new_finish, x);
        ++new_finish;
    } else
        new_finish = __uninitialized_fill_n(new_finish, fill_len, x, __false_type());
    if (!atend)
        new_finish = __uninitialized_copy(position, this->_M_finish, new_finish, __false_type());
    this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
    this->_M_start = new_start;
    this->_M_finish = new_finish;
    this->_M_end_of_storage._M_data = new_start + len;
}
template<> inline void vector<pair<long, long> >::push_back(const pair<long, long>& x)   // 0x005947B6
{
    if (this->_M_finish != this->_M_end_of_storage._M_data) {
        _Construct(this->_M_finish, x);
        ++this->_M_finish;
    } else
        _M_insert_overflow(this->_M_finish, x, __false_type(), 1UL, true);
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
// The list<CComponent*> and map<long,long> members of this unit are size bodies in Fable.exe, this function is a speed body.
// Inline-budget: auto_inline(off) -- the list members, called out of line at 0x0042A18F, 0x0042AB8A, 0x0042ABCA and 0x0042B4C3;
//   auto_inline(on) -- the tree's _M_erase 0x004DA2AC, of which Fable.exe expands one level of the recursion here.
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template<> inline void _List_base<NUISystem::CComponent*,allocator<NUISystem::CComponent*> >::clear() {
    _List_node<NUISystem::CComponent*>* cur=(_List_node<NUISystem::CComponent*>*)_M_node._M_data->_M_next;
    while(cur!=_M_node._M_data) {
        _List_node<NUISystem::CComponent*>* old=cur;
        cur=(_List_node<NUISystem::CComponent*>*)cur->_M_next;
        _M_node.deallocate(old,1);
    }
    _M_node._M_data->_M_next=_M_node._M_data;
    _M_node._M_data->_M_prev=_M_node._M_data;
}
// NF241 (2026-11-22): the out-of-line list destructor this TU calls is _List_base<CComponent*>::~_List_base 0x0042ABCA (STLport 4.6:
// `~list() {}`, the clear + free in the base; retail 0x0042B6D2 is list's own ~list, a 5-byte `jmp 0x0042ABCA`); was an explicit
// `list<CComponent*>::~list() {}` specialisation binding ??1?$list there. Same bytes.
template<> inline _List_base<NUISystem::CComponent*,allocator<NUISystem::CComponent*> >::~_List_base() { clear();_M_node.deallocate(_M_node._M_data,1); }
typedef list<NUISystem::CComponent*> ComponentList;
template<> inline _List_node<NUISystem::CComponent*>* ComponentList::_M_create_node(NUISystem::CComponent* const& x) {   // 0x0042A008
    _List_node<NUISystem::CComponent*>* p=this->_M_node.allocate(1);
    new(static_cast<void*>(&p->_M_data)) NUISystem::CComponent*(x);
    return p;
}
template<> inline ComponentList::iterator ComponentList::insert(iterator position,NUISystem::CComponent* const& x) {   // 0x0042AB8A
    _List_node<NUISystem::CComponent*>* tmp=_M_create_node(x);
    _List_node_base* n=position._M_node;
    _List_node_base* p=n->_M_prev;
    tmp->_M_next=n;
    tmp->_M_prev=p;
    p->_M_next=tmp;
    n->_M_prev=tmp;
    return iterator(tmp);
}
typedef _Rb_tree<long,pair<const long,long>,_Select1st<pair<const long,long> >,less<long>,allocator<pair<const long,long> > > LongLongTree;
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
template<> inline void LongLongTree::_M_erase(_Link_type x) {   // 0x004DA2AC
    while(x!=0) {
        _M_erase(_S_right(x));
        _Link_type y=_S_left(x);
        _Destroy(&x->_M_value_field);
        this->_M_header.deallocate(x,1);
        x=y;
    }
}
template<> inline void LongLongTree::clear() {   // 0x004DB91F
    if(_M_node_count!=0) {
        _M_erase(_M_root());
        this->_M_header._M_data->_M_left=this->_M_header._M_data;
        this->_M_header._M_data->_M_parent=0;
        this->_M_header._M_data->_M_right=this->_M_header._M_data;
        _M_node_count=0;
    }
}
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif
template<> template<> inline void ComponentList::_M_insert_dispatch<ComponentList::const_iterator>(   // 0x0042B4C3
    iterator position,const_iterator first,const_iterator last,const __false_type&) {
    for(;first!=last;++first) insert(position,*first);
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
inline CWideString __fastcall GFIntToWideString(long value)
{
    CWideString text;
    text.Sprintf(L"%d",value);
    return text;
}
template<class T> inline bool __fastcall IS_THING_ALIVE(const T& thing) { return thing && !thing->IsDead(); }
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
CComponent* CTCQuickAccessMenu::GetItemsListUI(long& numItems, CComponent* parent)
{
    CCountedPointer<CComponent> actions(CManager::GetInstance()->CreateComponent("UI_QUICK_ACCESS_LIST_ITEMS_ACTIONS", false));
    CTCInventory* inventory;
    GetParentThing().GetTC(&inventory);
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
        case 0: { const std::pair<long, long>& item = items[i];
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            trophies.push_back(item); }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            break;
        case 1: { const std::pair<long, long>& item = items[i];
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            potions.push_back(item); }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            break;
        case 2: { const std::pair<long, long>& item = items[i];
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            gifts.push_back(item); }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            break;
        case 3: { const std::pair<long, long>& item = items[i];
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            produce.push_back(item); }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            break;
        case 4: { const std::pair<long, long>& item = items[i];
#ifdef _MSC_VER
#pragma inline_depth(0)
#endif
            others.push_back(item); }
#ifdef _MSC_VER
#pragma inline_depth()
#endif
            break;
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