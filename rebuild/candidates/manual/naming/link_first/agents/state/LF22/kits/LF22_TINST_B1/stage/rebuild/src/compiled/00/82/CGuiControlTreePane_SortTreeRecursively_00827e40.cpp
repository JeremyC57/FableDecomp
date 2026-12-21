// public: __thiscall std::_List_base<class CRegionConnectionNode const *, class std::allocator<class CRegionConnectionNode const *>>::~_List_base<class CRegionConnectionNode const *, class std::allocato
// Leaf: ??1?$_List_base@PBVCRegionConnectionNode@@V?$allocator@PBVCRegionConnectionNode@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00827E40; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_B1; best evidence, one source): the retail caller 0x00828360 (CRegionConnectionNode::GetNextNodeOnWayToRegion) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z.
// Model: the caller 0x00828360's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* p);
inline void* operator new(unsigned int, void* where) { return where; }
namespace std {
template <class _Tp> class allocator {
public:
    allocator() { }
    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
    _STLP_alloc_proxy(const _MaybeReboundAlloc& __a, _Value __p) : _MaybeReboundAlloc(__a), _M_data(__p) { }
};
template <class _Tp> class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    unsigned int size() const { return (unsigned int)(_M_finish - _M_start); }
    const _Tp& operator[](unsigned int __n) const { return *(_M_start + __n); }
};
struct _List_node_base {
    _List_node_base* _M_next;
    _List_node_base* _M_prev;
};
template <class _Tp> struct _List_node : public _List_node_base {
    _Tp _M_data;
};
struct _List_iterator_base {
    _List_node_base* _M_node;
    _List_iterator_base(_List_node_base* __x) : _M_node(__x) { }
    _List_iterator_base(const _List_iterator_base& __x) : _M_node(__x._M_node) { }
};
template <class _Tp> struct _List_iterator : public _List_iterator_base {
    typedef _List_node<_Tp> _Node;
    _List_iterator(_Node* __x) : _List_iterator_base(__x) { }
    _List_iterator(const _List_iterator<_Tp>& __x) : _List_iterator_base(__x) { }
    _Tp& operator*() const { return ((_Node*)_M_node)->_M_data; }
};
template <class _Tp, class _Alloc> class _List_base {
public:
    typedef _List_node<_Tp> _Node;
    _STLP_alloc_proxy<_List_node_base*, _Node, allocator<_Node> > _M_node;
    _List_base(const allocator<_Node>& __a) : _M_node(__a, (_List_node_base*)0)
    {
        _Node* __n = _M_node.allocate(1);
        __n->_M_next = __n;
        __n->_M_prev = __n;
        _M_node._M_data = __n;
    }
    ~_List_base()
    {
        clear();
        _M_node.deallocate((_Node*)_M_node._M_data, 1);
    }
    void clear()
    {
        _Node* __cur = (_Node*)_M_node._M_data->_M_next;
        while (__cur != _M_node._M_data) {
            _Node* __tmp = __cur;
            __cur = (_Node*)__cur->_M_next;
            _M_node.deallocate(__tmp, 1);
        }
        _M_node._M_data->_M_next = _M_node._M_data;
        _M_node._M_data->_M_prev = _M_node._M_data;
    }
};
template <class _Tp, class _Alloc = allocator<_Tp> > class list : public _List_base<_Tp, _Alloc> {
public:
    typedef _List_node<_Tp> _Node;
    typedef _List_iterator<_Tp> iterator;
    list() : _List_base<_Tp, _Alloc>(allocator<_Node>()) { }
    iterator begin() { return iterator((_Node*)this->_M_node._M_data->_M_next); }
    iterator end() { return iterator((_Node*)this->_M_node._M_data); }
    bool empty() const { return this->_M_node._M_data->_M_next == this->_M_node._M_data; }
    _Tp& front() { return *begin(); }
    protected:
    _Node* _M_create_node(const _Tp& __x)
    {
        _Node* __p = this->_M_node.allocate(1);
        new (&__p->_M_data) _Tp(__x);
        return __p;
    }
    public:
    iterator insert(iterator __position, const _Tp& __x)
    {
        _Node* __tmp = _M_create_node(__x);
        _List_node_base* __n = __position._M_node;
        _List_node_base* __p = __n->_M_prev;
        __tmp->_M_next = __n;
        __tmp->_M_prev = __p;
        __p->_M_next = __tmp;
        __n->_M_prev = __tmp;
        return iterator(__tmp);
    }
    void push_back(const _Tp& __x) { insert(end(), __x); }
    iterator erase(iterator __position)
    {
        _List_node_base* __next_node = __position._M_node->_M_next;
        _List_node_base* __prev_node = __position._M_node->_M_prev;
        _Node* __n = (_Node*)__position._M_node;
        __prev_node->_M_next = __next_node;
        __next_node->_M_prev = __prev_node;
        this->_M_node.deallocate(__n, 1);
        return iterator((_Node*)__next_node);
    }
    void pop_front() { erase(begin()); }
};
}
class CRegionConnectionNode;
#include "engine/CCountedPointer.h"
struct SRegionNodeEntry {                                
    long                                    first;       
    CCountedPointer<CRegionConnectionNode>  second;      
};
struct CRegionNodeMap {                                  
    SRegionNodeEntry* m_first;                           
    SRegionNodeEntry* m_last;                            
    SRegionNodeEntry* m_end;                             
    SRegionNodeEntry* LowerBound(const long& key) const;    
    SRegionNodeEntry* Find(const long& key) const
    {
        SRegionNodeEntry* it = LowerBound(key);
        return (it == m_last || key < it->first) ? m_last : it;
    }
};
#pragma auto_inline(off)
#pragma auto_inline(on)
class CRegionConnectionGraph {
public:
    CRegionNodeMap GraphNodes;                           
    const CRegionConnectionNode* GetRegionNode(long region) const
    {
        SRegionNodeEntry* it = GraphNodes.Find(region);
        if (it == GraphNodes.m_last)
            return 0;
        return it->second.Data;
    }
};
class CRegionConnectionNode {
public:
    long              RegionID;                          
    std::vector<long> Connections;                       
    mutable long      MostRecentSearchID;                
    mutable long      FirstNodeInSearch;                 
    long GetNextNodeOnWayToRegion(long toRegion, const CRegionConnectionGraph& graph) const;
};
long g_RegionSearchID;
template  std::_List_base<CRegionConnectionNode const *, std::allocator<CRegionConnectionNode const *> >::~_List_base<CRegionConnectionNode const *, std::allocator<CRegionConnectionNode const *> >();
