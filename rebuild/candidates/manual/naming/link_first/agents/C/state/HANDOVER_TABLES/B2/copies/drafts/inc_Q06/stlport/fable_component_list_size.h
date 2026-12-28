#ifndef FABLE_STLPORT_COMPONENT_LIST_SIZE_H
#define FABLE_STLPORT_COMPONENT_LIST_SIZE_H
// std::list<NUISystem::CComponent*> (CDeletion::AssociatedParents) with the size code of its homes, for a file that is built for speed and expands these functions:
//   _List_base(alloc) 0x0042ABAF, ~_List_base 0x0042ABCA, clear 0x0042A18F, _M_create_node 0x0042A008, insert 0x0042AB8A, _M_insert_dispatch 0x0042B4C3,
//   insert(range) 0x0042B945, list(const list&) 0x0042BF06. The texts are those of stlport/fable_nuisystem_list_owners.h, which forbids the expansion of clear and
//   ~_List_base; here both stay plain inline functions (0x0061DB42..0x0061DBBC expands constructor, copy and destructor of a CDeletion). VC7.1 gives a template member
//   the mode at the end of the file, an explicit specialization the mode at its own place. Not together with fable_nuisystem_list_owners.h.
// Include it before the first use of the list and before any optimize pragma of the row (it ends with optimize("", on)).
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#if defined(FABLE_RETAIL_STLP_NUISYSTEM_LIST_SIZE_OWNERS_PASS27)
#error stlport/fable_component_list_size.h and FABLE_RETAIL_STLP_NUISYSTEM_LIST_SIZE_OWNERS_PASS27 define the same specializations: use one
#endif
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace NUISystem { class CComponent; }
namespace std {
typedef _List_node<NUISystem::CComponent*> UIComponentListNode;
typedef _List_base<NUISystem::CComponent*, allocator<NUISystem::CComponent*> > UIComponentListBase;
typedef list<NUISystem::CComponent*> UIComponentList;
// Inline-budget: FABLE_FORCEINLINE -- 0x0042A008 and 0x0042ABAF expand both allocator layers; without it the copies call the proxy, and the unit keeps an
// out-of-line allocate that Fable.exe does not have.
template<> FABLE_FORCEINLINE UIComponentListNode* allocator<UIComponentListNode>::allocate(size_t n, const void*)
{
    return n ? static_cast<UIComponentListNode*>(malloc(n * sizeof(UIComponentListNode))) : 0;
}
template<> FABLE_FORCEINLINE UIComponentListNode* _STLP_alloc_proxy<UIComponentListNode*, UIComponentListNode, allocator<UIComponentListNode> >::allocate(size_t n)
{
    return __stl_alloc_rebind(static_cast<allocator<UIComponentListNode>&>(*this), static_cast<UIComponentListNode*>(0)).allocate(n, 0);
}
template<> inline UIComponentListBase::_List_base(const allocator<NUISystem::CComponent*>&)
    : _M_node(allocator<UIComponentListNode>(), 0)
{
    UIComponentListNode* node = _M_node.allocate(1);
    node->_M_next = node;
    node->_M_prev = node;
    _M_node._M_data = node;
}
template<> inline void UIComponentListBase::clear()
{
    UIComponentListNode* cur = static_cast<UIComponentListNode*>(_M_node._M_data->_M_next);
    while (cur != _M_node._M_data) {
        UIComponentListNode* tmp = cur;
        cur = static_cast<UIComponentListNode*>(cur->_M_next);
        _Destroy(&tmp->_M_data);
        _M_node.deallocate(tmp, 1);
    }
    _M_node._M_data->_M_next = _M_node._M_data;
    _M_node._M_data->_M_prev = _M_node._M_data;
}
template<> inline UIComponentListBase::~_List_base()
{
    clear();
    _M_node.deallocate(_M_node._M_data, 1);
}
template<> inline UIComponentListNode* UIComponentList::_M_create_node(NUISystem::CComponent* const& x)
{
    UIComponentListNode* p = this->_M_node.allocate(1);
    _Construct(&p->_M_data, x);
    return p;
}
template<> inline UIComponentList::iterator UIComponentList::insert(iterator position, NUISystem::CComponent* const& x)
{
    UIComponentListNode* tmp = _M_create_node(x);
    _List_node_base* n = position._M_node;
    _List_node_base* p = n->_M_prev;
    tmp->_M_next = n;
    tmp->_M_prev = p;
    p->_M_next = tmp;
    n->_M_prev = tmp;
    return iterator(tmp);
}
template<> inline UIComponentList::list(const allocator<NUISystem::CComponent*>& a) : UIComponentListBase(a) { }
template<> inline UIComponentList::~list() { }
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif
// Inline-budget: noinline -- Fable.exe calls 0x0042B4C3 where it expands the copy of a CDeletion (0x0061DB85); without it the size body is expanded there.
template<> template<>
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline void UIComponentList::_M_insert_dispatch<UIComponentList::const_iterator>(
    iterator position, const_iterator first, const_iterator last, const __false_type&)
{
    for (; first != last; ++first)
        insert(position, *first);
}
template<> template<> inline void UIComponentList::insert<UIComponentList::const_iterator>(
    iterator position, const_iterator first, const_iterator last)
{
    _M_insert_dispatch(position, first, last, __false_type());
}
template<> inline UIComponentList::list(const UIComponentList& x) : UIComponentListBase(x.get_allocator())
{
    insert(begin(), x.begin(), x.end());
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif // FABLE_STLPORT_COMPONENT_LIST_SIZE_H
