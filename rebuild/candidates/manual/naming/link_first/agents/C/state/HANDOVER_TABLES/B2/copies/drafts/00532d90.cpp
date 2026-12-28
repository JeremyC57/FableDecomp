// NUISystem::CComponent::~CComponent() -- detach the component: drop it from every action that holds it as a parameter, unregister the observer, leave the parent viewport and position parent, orphan the position children, hand the destruction actions to the front-end manager and delete them, orphan the children, then destroy the members and the CActionParam / CObserver / CUIInterface bases
// Leaf: ??1CComponent@NUISystem@@UAE@XZ
// Retail 0x00532D90, 1040 bytes, plain `ret`, one dword of frame (the destroy-range tag).
// Callees: CManager::GetInstance 0x0041E5F2 (`__fastcall`) slots 5 (+0x14, RemoveObserver) and 14 (+0x38,
//   Action); free 0x00BFEA14, operator delete 0x00BFE9BC; list<CCountedPointer<CAction> >::clear 0x005356A0;
//   _Destroy_range<CCountedPointer> 0x00535420 (`__fastcall`); the tree erasers 0x00534C60 (set<CComponent*>),
//   0x0042A1B6 (map<unsigned long, CUIState>), 0x0052DCA0 (set<EEvent>); ~CCharString 0x0099EAE0.
// Slots (engine/NUISystem_CComponent.h, the CComponent vftable 0x0124608C): ChangeState(unsigned long) 48 (+0xc0), SetParent 51 (+0xcc),
//   GetParent 52 (+0xd0), FakeChildDying 89 (+0x164), PositionChildDying 127 (+0x1fc), PositionParentDying 128 (+0x200); CManager
//   (CObservable) RemoveObserver 5 (+0x14), Action 14 (+0x38; CManager vftable 0x01230134 slot 14 = 0x0041E6D3 CManager::Action).
// Shape: the destruction-action list is read once into a local (retail keeps it in ebp, 0x00532E8C); the remove of `this` from each
//   action's UIActionParams is the STLport 4.6 _list.c remove(), expanded (0x00532DB7..0x00532DE8); the member destructors are the
//   shared STLport ones in reverse declaration order (PositionChildren, ShapeChildren, ActionsIAmParamOf, Deletion, ChildrenToDelete,
//   Children, States, Name), then the inline CActionParam / CObserver (its EventsToObserve set) / CUIInterface base destructors.
// PRIORITY def21 (DEF20): was a row-local model (VPAD placeholder virtuals ?p000110.. / ?p201 / ?p4 / ?p50 / ?p600001 / ?p701 / ?p710 /
//   ?p211@CComponent, local CRetailTree / CRetailList / CCountedVector STLport stand-ins, made-up SetDeleted / RemoveViewportChild /
//   RemovePositionChild / RemovePositionParent / AddDestructionAction slot names); now the shared engine/NUISystem_CComponent.h with the
//   add-only opt-ins FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES (States typed) and FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR, so the
//   three emitted ??_7CComponent vftables name every slot by its PDB spelling.
#define FABLE_RETAIL_COBSERVER_DESTRUCTOR
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_MEMBERS
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_ACTIONSIAMPARAMOF
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_STATES
#define FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST_REMOVE_DECL
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER   // CActionParam's deleting destructor as its home 0x0041C88F (size code)
#include "engine/NUISystem_CComponent.h"
// The size forms of four members whose homes are size code (this unit is speed code). They stay visible: the row expands them.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
typedef pair<unsigned long const, NUISystem::CUIState> CUIStateEntry;
typedef _Rb_tree<unsigned long, CUIStateEntry, _Select1st<CUIStateEntry>, less<unsigned long>, allocator<CUIStateEntry> > CUIStateTree;
template<> inline void CUIStateTree::_M_erase(_Rb_tree_node<CUIStateEntry>* x)   // 0x0042A1B6
{
    while (x != 0) {
        _M_erase(_S_right(x));
        _Rb_tree_node<CUIStateEntry>* y = _S_left(x);
        _Destroy(&x->_M_value_field);
        this->_M_header.deallocate(x, 1);
        x = y;
    }
}
template<> inline void _List_base<NUISystem::CComponent*, allocator<NUISystem::CComponent*> >::clear()   // 0x0042A18F
{
    _List_node<NUISystem::CComponent*>* cur = (_List_node<NUISystem::CComponent*>*)_M_node._M_data->_M_next;
    while (cur != _M_node._M_data) {
        _List_node<NUISystem::CComponent*>* old = cur;
        cur = (_List_node<NUISystem::CComponent*>*)cur->_M_next;
        _M_node.deallocate(old, 1);
    }
    _M_node._M_data->_M_next = _M_node._M_data;
    _M_node._M_data->_M_prev = _M_node._M_data;
}
template<> inline _List_base<NUISystem::CComponent*, allocator<NUISystem::CComponent*> >::~_List_base()   // 0x0042ABCA
{
    clear();
    _M_node.deallocate(_M_node._M_data, 1);
}
template<> inline list<NUISystem::CComponent*, allocator<NUISystem::CComponent*> >::~list() { }   // 0x0042B6D2 (`jmp 0x0042ABCA`)
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CManager.h"
using namespace NUISystem;
// STLport 4.6 _list.c list<_Tp>::remove, the explicit specialisation for list<CActionParam*> with the _list.c body (inline: retail expands
// it in ~CComponent, 0x00532DB7..0x00532DE8).
template <> inline void std::list<CActionParam*>::remove(CActionParam* const& __val)
{
    iterator __first = begin();
    iterator __last = end();
    while (__first != __last) {
        iterator __next = __first;
        ++__next;
        if (__val == *__first) erase(__first);
        __first = __next;
    }
}

CComponent::~CComponent()
{
    for (std::list<CCountedPointer<CAction> >::iterator it = ActionsIAmParamOf.begin(); it != ActionsIAmParamOf.end(); ++it) {
        (*it)->UIActionParams.remove(this);
        (*it)->Valid = false;
    }
    CManager::GetInstance()->RemoveObserver(this);
    if (PParentViewport)
        PParentViewport->FakeChildDying(this);
    if (PPositionParent)
        PPositionParent->PositionChildDying(this);
    for (std::set<CComponent*>::iterator pc = PositionChildren.begin(); pc != PositionChildren.end(); ++pc)
        (*pc)->PositionParentDying(this);
    std::list<CCountedPointer<CAction> >* actions = PActionsOnDestruction;
    if (actions) {
        for (std::list<CCountedPointer<CAction> >::iterator it = actions->begin(); it != actions->end(); ++it)
            CManager::GetInstance()->Action(*it);
    }
    delete PActionsOnDestruction;
    for (unsigned long i = 0; i < Children.size(); ++i) {
        if (this == Children[i]->GetParent())
            Children[i]->SetParent(0);
    }
    for (unsigned long i = 0; i < ChildrenToDelete.size(); ++i) {
        if (this == ChildrenToDelete[i]->GetParent()) {
            ChildrenToDelete[i]->SetParent(0);
            if (ChildrenToDelete[i]->Deletion.Method == CDeletion::UI_DO_NOT_DELETE)
                ChildrenToDelete[i]->ChangeState(0);
        }
    }
}
