#ifndef FABLE_STLPORT_ACTION_PARAMS_LIST_H
#define FABLE_STLPORT_ACTION_PARAMS_LIST_H
#include "stlport/fable_containers.h"


#ifdef FABLE_RETAIL_STLP_ACTION_LIST_OWNERS_PASS33
// Size-mode STLport 4.6 action parameter and long lists. Both lists own a self-linked sentinel.
// Inline-budget: 00429FBE / 00429FE3 and 0042AB01 / 0042AB58 expand both allocator layers.
// Specialize the allocator and proxy before either list can instantiate them.
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif
namespace NUISystem { class CActionParam; }
namespace std {
typedef _List_node<NUISystem::CActionParam*> CActionParamListNode;
template<>
FABLE_FORCEINLINE CActionParamListNode* allocator<CActionParamListNode>::allocate(size_t n, const void*)
{
    return n ? static_cast<CActionParamListNode*>(malloc(n * sizeof(CActionParamListNode))) : 0;
}

template<>
FABLE_FORCEINLINE CActionParamListNode* _STLP_alloc_proxy<CActionParamListNode*, CActionParamListNode, allocator<CActionParamListNode> >::allocate(size_t n)
{
    return __stl_alloc_rebind(static_cast<allocator<CActionParamListNode>&>(*this), static_cast<CActionParamListNode*>(0)).allocate(n, 0);
}
typedef _List_node<long> ActionLongListNode;
template<>
FABLE_FORCEINLINE ActionLongListNode* allocator<ActionLongListNode>::allocate(size_t n, const void*)
{
    return n ? static_cast<ActionLongListNode*>(malloc(n * sizeof(ActionLongListNode))) : 0;
}

template<>
FABLE_FORCEINLINE ActionLongListNode* _STLP_alloc_proxy<ActionLongListNode*, ActionLongListNode, allocator<ActionLongListNode> >::allocate(size_t n)
{
    return __stl_alloc_rebind(static_cast<allocator<ActionLongListNode>&>(*this), static_cast<ActionLongListNode*>(0)).allocate(n, 0);
}
template<> inline _List_base<long,allocator<long> >::_List_base(const allocator<long>&)
    : _M_node(allocator<_List_node<long> >(), 0)
{
    _List_node<long>* n = _M_node.allocate(1);
    n->_M_next = n;
    n->_M_prev = n;
    _M_node._M_data = n;
}
template<> inline void _List_base<long,allocator<long> >::clear()
{
    _List_node<long>* cur=static_cast<_List_node<long>*>(_M_node._M_data->_M_next);
    while (cur!=_M_node._M_data) {
        _List_node<long>* tmp=cur;
        cur=static_cast<_List_node<long>*>(cur->_M_next);
        _Destroy(&tmp->_M_data);
        _M_node.deallocate(tmp,1);
    }
    _M_node._M_data->_M_next = _M_node._M_data;
    _M_node._M_data->_M_prev = _M_node._M_data;
}
template<> inline _List_base<long,allocator<long> >::~_List_base()
{
    clear();
    _M_node.deallocate(_M_node._M_data,1);
}
template<> inline _List_node<long>* list<long>::_M_create_node(long const& x)
{
    _List_node<long>* p = this->_M_node.allocate(1);
    _Construct(&p->_M_data, x);
    return p;
}
template<> inline list<long>::iterator list<long>::insert(iterator position, long const& x)
{
    _List_node<long>* tmp = _M_create_node(x);
    _List_node_base* n = position._M_node;
    _List_node_base* p = n->_M_prev;
    tmp->_M_next = n;
    tmp->_M_prev = p;
    p->_M_next = tmp;
    n->_M_prev = tmp;
    return iterator(tmp);
}
template<> inline void list<long>::push_back(long const& x)
{
    insert(end(), x);
}
template<> inline _List_base<NUISystem::CActionParam*,allocator<NUISystem::CActionParam*> >::_List_base(const allocator<NUISystem::CActionParam*>&)
    : _M_node(allocator<_List_node<NUISystem::CActionParam*> >(), 0)
{
    _List_node<NUISystem::CActionParam*>* n = _M_node.allocate(1);
    n->_M_next = n;
    n->_M_prev = n;
    _M_node._M_data = n;
}
template<> inline void _List_base<NUISystem::CActionParam*,allocator<NUISystem::CActionParam*> >::clear()
{
    _List_node<NUISystem::CActionParam*>* cur=static_cast<_List_node<NUISystem::CActionParam*>*>(_M_node._M_data->_M_next);
    while (cur!=_M_node._M_data) {
        _List_node<NUISystem::CActionParam*>* tmp=cur;
        cur=static_cast<_List_node<NUISystem::CActionParam*>*>(cur->_M_next);
        _Destroy(&tmp->_M_data);
        _M_node.deallocate(tmp,1);
    }
    _M_node._M_data->_M_next = _M_node._M_data;
    _M_node._M_data->_M_prev = _M_node._M_data;
}
template<> inline _List_base<NUISystem::CActionParam*,allocator<NUISystem::CActionParam*> >::~_List_base()
{
    clear();
    _M_node.deallocate(_M_node._M_data,1);
}
template<> inline _List_node<NUISystem::CActionParam*>* list<NUISystem::CActionParam*>::_M_create_node(NUISystem::CActionParam* const& x)
{
    _List_node<NUISystem::CActionParam*>* p = this->_M_node.allocate(1);
    _Construct(&p->_M_data, x);
    return p;
}
template<> inline list<NUISystem::CActionParam*>::iterator list<NUISystem::CActionParam*>::insert(iterator position, NUISystem::CActionParam* const& x)
{
    _List_node<NUISystem::CActionParam*>* tmp = _M_create_node(x);
    _List_node_base* n = position._M_node;
    _List_node_base* p = n->_M_prev;
    tmp->_M_next = n;
    tmp->_M_prev = p;
    p->_M_next = tmp;
    n->_M_prev = tmp;
    return iterator(tmp);
}
template<> inline void list<NUISystem::CActionParam*>::push_back(NUISystem::CActionParam* const& x)
{
    insert(end(), x);
}
template<> inline list<long>::list(const allocator<long>& a) : _List_base<long,allocator<long> >(a) {}
template<> inline list<NUISystem::CActionParam*>::list(const allocator<NUISystem::CActionParam*>& a) : _List_base<NUISystem::CActionParam*,allocator<NUISystem::CActionParam*> >(a) {}

}
#ifdef _MSC_VER
#pragma optimize("",on)
#endif
#endif // FABLE_RETAIL_STLP_ACTION_LIST_OWNERS_PASS33

#if defined(FABLE_RETAIL_STLP_ACTION_LIST_BASE_CTOR_SIZE_BODIES) && !defined(FABLE_RETAIL_STLP_ACTION_LIST_OWNERS_PASS33)
// Scaffolding, not retail: only the two list base constructors of NUISystem::CAction's lists in size mode, 0x0042AB01 (CActionParam*) and 0x0042AB58 (long) in Fable.exe.
// For a speed-built row that the allocators of the block above change: 0x006096E0. The text is that of FABLE_RETAIL_STLP_LIST_BASE_CONVERT_ALLOCATOR in stlport/fable_containers.h.
// Off by default. Include it before engine/NUISystem_CAction.h; the block ends with optimize("", on).
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace NUISystem { class CActionParam; }
namespace std {
template<> inline _List_base<NUISystem::CActionParam*, allocator<NUISystem::CActionParam*> >::_List_base(const allocator<NUISystem::CActionParam*>& a)
    : _M_node(a, (_List_node<NUISystem::CActionParam*>*)0)
{
    _List_node<NUISystem::CActionParam*>* n = _M_node.allocate(1);
    n->_M_next = n;
    n->_M_prev = n;
    _M_node._M_data = n;
}
template<> inline _List_base<long, allocator<long> >::_List_base(const allocator<long>& a)
    : _M_node(a, (_List_node<long>*)0)
{
    _List_node<long>* n = _M_node.allocate(1);
    n->_M_next = n;
    n->_M_prev = n;
    _M_node._M_data = n;
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif // FABLE_RETAIL_STLP_ACTION_LIST_BASE_CTOR_SIZE_BODIES

#if defined(FABLE_RETAIL_STLP_ACTION_PARAM_LIST_SIZE_OWNERS_PASS26) && defined(_MSC_VER)
namespace NUISystem { class CActionParam; }
namespace std {
// Fidelity: scaffolding, not retail. 00429FBE and 0042AADC use the size-mode STLport list implementation.
// 0042B646 sets size mode and retains a frame pointer. A row-head setting follows this include.
#pragma optimize("s", on)
typedef list<NUISystem::CActionParam*> CActionParamPointerList;
#if defined(FABLE_RETAIL_STLP_ACTION_PARAM_LIST_ALLOCATE_INLINE_PASS26) && defined(FABLE_RETAIL_STLP_ALLOC_PROXY_REBIND)
// Inline-budget: the native 00429FBE node creator expands both allocator layers.
typedef _List_node<NUISystem::CActionParam*> CActionParamListNode;
template<>
FABLE_FORCEINLINE CActionParamListNode* allocator<CActionParamListNode>::allocate(size_t n, const void*)
{
    return n ? static_cast<CActionParamListNode*>(malloc(n * sizeof(CActionParamListNode))) : 0;
}

template<>
FABLE_FORCEINLINE CActionParamListNode* _STLP_alloc_proxy<CActionParamListNode*, CActionParamListNode, allocator<CActionParamListNode> >::allocate(size_t n)
{
    return __stl_alloc_rebind(static_cast<allocator<CActionParamListNode>&>(*this), static_cast<CActionParamListNode*>(0)).allocate(n, 0);
}
#endif // FABLE_RETAIL_STLP_ACTION_PARAM_LIST_ALLOCATE_INLINE_PASS26

template<>
inline _List_node<NUISystem::CActionParam*>* CActionParamPointerList::_M_create_node(NUISystem::CActionParam* const& x)
{
    _List_node<NUISystem::CActionParam*>* p = this->_M_node.allocate(1);
    new(static_cast<void*>(&p->_M_data)) NUISystem::CActionParam*(x);
    return p;
}

template<>
inline CActionParamPointerList::iterator CActionParamPointerList::insert(iterator position, NUISystem::CActionParam* const& x)
{
    _List_node<NUISystem::CActionParam*>* tmp = _M_create_node(x);
    _List_node_base* n = position._M_node;
    _List_node_base* p = n->_M_prev;
    tmp->_M_next = n;
    tmp->_M_prev = p;
    p->_M_next = tmp;
    n->_M_prev = tmp;
    return iterator(tmp);
}

#pragma optimize("y", off)
template<>
inline void CActionParamPointerList::push_back(NUISystem::CActionParam* const& x)
{
    insert(end(), x);
}
#pragma optimize("", on)
}
#endif // FABLE_RETAIL_STLP_ACTION_PARAM_LIST_SIZE_OWNERS_PASS26
#endif
