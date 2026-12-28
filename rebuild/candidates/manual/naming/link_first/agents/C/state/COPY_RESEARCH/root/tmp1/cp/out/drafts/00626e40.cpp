// CTCQuickAccessMenu::ConstructItemCategoryList(CWideString&, CList*, vector<pair<long,long> >&, CComponent*, bool) -- build a category and its item actions
// Leaf: ?ConstructItemCategoryList@CTCQuickAccessMenu@@AAEXAAVCWideString@@PAVCList@NUISystem@@AAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAVCComponent@4@_N@Z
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
template<> void _List_base<NUISystem::CComponent*,allocator<NUISystem::CComponent*> >::clear() {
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
template<> _List_base<NUISystem::CComponent*,allocator<NUISystem::CComponent*> >::~_List_base() { clear();_M_node.deallocate(_M_node._M_data,1); }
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
