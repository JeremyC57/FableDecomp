// public: __thiscall std::_List_base<class CNavWayPoint, class std::allocator<class CNavWayPoint>>::~_List_base<class CNavWayPoint, class std::allocator<class CNavWayPoint>>(void)
// Leaf: ??1?$_List_base@VCNavWayPoint@@V?$allocator@VCNavWayPoint@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A214C0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_4; best evidence, one source): the retail caller 0x00A1CB40 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z.
// Model: the caller 0x00A1CB40's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 90f6d1f654).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void __cdecl free(void* block);
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"
#include "engine/CBaseClassNonCopyable.h"
namespace std {
template <class _Tp> class allocator {
public:
    void deallocate(_Tp* __p, unsigned int) { if (__p != 0) free(__p); }
};
template <class _Value, class _Tp, class _MaybeReboundAlloc>
class _STLP_alloc_proxy : public _MaybeReboundAlloc {
public:
    _Value _M_data;
};
template <class _T1, class _T2> struct pair {
    _T1 first;
    _T2 second;
};
template <class _Tp> struct less { bool operator()(const _Tp& __x, const _Tp& __y) const { return __x < __y; } };
template <class _Pair> struct _Select1st { const typename _Pair::first_type& operator()(const _Pair& __x) const { return __x.first; } };
template <class _Tp> inline void _Destroy(_Tp* __pointer) { __pointer->~_Tp(); }
template <class _ForwardIterator> inline void _Destroy(_ForwardIterator __first, _ForwardIterator __last)
{
    for (; __first != __last; ++__first) _Destroy(&*__first);
}
template <class _Tp, class _Alloc> class _Vector_base {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _STLP_alloc_proxy<_Tp*, _Tp, _Alloc> _M_end_of_storage;
    ~_Vector_base()
    {
        if (_M_start != 0) _M_end_of_storage.deallocate(_M_start, _M_end_of_storage._M_data - _M_start);
    }
};
template <class _Tp, class _Alloc = allocator<_Tp> > class vector : public _Vector_base<_Tp, _Alloc> {
public:
    ~vector() { _Destroy(this->_M_start, this->_M_finish); }
};
struct _List_node_base {
    _List_node_base* _M_next;
    _List_node_base* _M_prev;
};
template <class _Tp> struct _List_node : public _List_node_base {
    _Tp _M_data;
};
template <class _Tp, class _Alloc> class _List_base {
public:
    typedef _List_node<_Tp> _Node;
    _STLP_alloc_proxy<_List_node_base*, _Node, allocator<_Node> > _M_node;
    ~_List_base()
    {
        clear();
        _M_node.deallocate((_Node*)_M_node._M_data, 1);
    }
    void clear();
};
template <class _Tp, class _Alloc>
void _List_base<_Tp, _Alloc>::clear()
{
    _List_node<_Tp>* __cur = (_List_node<_Tp>*)this->_M_node._M_data->_M_next;
    while (__cur != this->_M_node._M_data) {
        _List_node<_Tp>* __tmp = __cur;
        __cur = (_List_node<_Tp>*)__cur->_M_next;
        _Destroy(&__tmp->_M_data);
        this->_M_node.deallocate(__tmp, 1);
    }
    this->_M_node._M_data->_M_next = this->_M_node._M_data;
    this->_M_node._M_data->_M_prev = this->_M_node._M_data;
}
template <class _Tp, class _Alloc = allocator<_Tp> > class list : public _List_base<_Tp, _Alloc> {
public:
    template <class _Predicate> void remove_if(_Predicate __pred);
};
struct _Rb_tree_node_base {
    typedef _Rb_tree_node_base* _Base_ptr;
    bool      _M_color;
    _Base_ptr _M_parent;
    _Base_ptr _M_left;
    _Base_ptr _M_right;
};
template <class _Value> struct _Rb_tree_node : public _Rb_tree_node_base {
    _Value _M_value_field;
};
template <class _Tp, class _Alloc> struct _Rb_tree_base {
    typedef _Rb_tree_node<_Tp> _Node;
    _STLP_alloc_proxy<_Rb_tree_node_base*, _Node, allocator<_Node> > _M_header;
    ~_Rb_tree_base() { _M_header.deallocate((_Node*)_M_header._M_data, 1); }
};
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc = allocator<_Value> >
class _Rb_tree : public _Rb_tree_base<_Value, _Alloc> {
public:
    typedef _Rb_tree_node_base* _Base_ptr;
    typedef _Rb_tree_node<_Value>* _Link_type;
    unsigned int _M_node_count;
    _Compare _M_key_compare;
    _Base_ptr& _M_root() const { return (_Base_ptr&)this->_M_header._M_data->_M_parent; }
    _Base_ptr& _M_leftmost() const { return (_Base_ptr&)this->_M_header._M_data->_M_left; }
    _Base_ptr& _M_rightmost() const { return (_Base_ptr&)this->_M_header._M_data->_M_right; }
private:
    void _M_erase(_Link_type __x);                                        
public:
    ~_Rb_tree() { clear(); }
    void clear()
    {
        if (_M_node_count != 0) {
            _M_erase((_Link_type)_M_root());
            _M_leftmost() = this->_M_header._M_data;
            _M_root() = 0;
            _M_rightmost() = this->_M_header._M_data;
            _M_node_count = 0;
        }
    }
};
template <class _Key, class _Tp, class _Compare = less<_Key>, class _Alloc = allocator<pair<const _Key, _Tp> > >
class map {
public:
    typedef pair<const _Key, _Tp> value_type;
    _Rb_tree<_Key, value_type, _Select1st<value_type>, _Compare, _Alloc> _M_t;
};
}
class CClass : public CBaseObject {
public:
    virtual ~CClass();
    std::_List_node_base* ClassListPos;                                   
    std::_List_node_base* TypeListPos;                                    
    unsigned char Type;                                                   
};
class CNavigatorExternalInterface;
class CNavigatorManager;
class CSteeringAgent;
class CNavigatorBase : public CClass {
public:
    virtual ~CNavigatorBase();                                            
    CNavigatorExternalInterface* PInterface;                              
    bool OnRoute;                                                         
    bool Interrupted;                                                     
    CNavigatorManager* NavigationManager;                                 
    CSteeringAgent* SteeringAgent;                                        
};
class CIsNavigator {
public:
    CIsNavigator(const CNavigatorBase& navigator) : Navigator(const_cast<CNavigatorBase*>(&navigator)) { }
    bool operator()(const std::pair<long, const CNavigatorBase*>& entry) const { return entry.second == Navigator; }
    CNavigatorBase* Navigator;
};
class CNavigatorQueueManager {
public:
    std::list<std::pair<long, const CNavigatorBase*> > Navigators;        
    void RemoveNavigatorFromQueue(const CNavigatorBase& navigator) { Navigators.remove_if(CIsNavigator(navigator)); }
};
class CNavigatorManager {
public:
    unsigned char _pad_0x00[0x2c];
    CNavigatorQueueManager QueueManager;                                  
    CNavigatorQueueManager& GetNavigatorQueueManager() { return QueueManager; }
};
class C2DVector { public: float X, Y; };
#include "engine/C3DVector.h"
class CANavQuadTreeNode : public CBaseClassNonCopyable {
public:
    virtual ~CANavQuadTreeNode() { }
    C2DVector Position;                                                   
    unsigned char QuadTreeLevel;                                          
    unsigned char NavLayer;                                               
    bool LeafNode;                                                        
    bool Blocked;                                                         
};
class CNavBlockedQuadTreeNode : public CANavQuadTreeNode {
};
template <class T> class CPriorityQueue {
public:
    std::vector<T> Heap;                                                  
};
#pragma pack(push, 1)
class CNavWayPoint {
public:
    C2DVector Position;
    unsigned char NavLayer;
    bool Removable;
};
#pragma pack(pop)
class CNavigatorAStar : public CNavigatorBase {
public:
    class CAStarState {
    public:
        CAStarState* ParentState;
        CANavQuadTreeNode* Node;
        float CostToThisState;
        float TotalCost;
        bool OnOpenList;
        bool OnClosedList;
    };
    virtual ~CNavigatorAStar();
    std::map<long, CAStarState> States;                                   
    CNavBlockedQuadTreeNode BlockedStartNode;                             
    CNavBlockedQuadTreeNode BlockedEndNode;                               
    CNavBlockedQuadTreeNode BlockedNodeAskedToGetTo;                      
    CPriorityQueue<CAStarState*> OpenList;                                
    CANavQuadTreeNode* GoalNode;                                          
    C2DVector GoalPosition;                                               
    CANavQuadTreeNode* NodeAskedToGetTo;                                  
    C3DVector PosAskedToGetTo;                                            
    CANavQuadTreeNode* LastNavigableNodeVisited;                          
    std::list<CNavWayPoint> Route;                                        
    std::_List_node_base* CullFront;                                      
    std::_List_node_base* CullBack;                                       
};

template  std::_List_base<CNavWayPoint, std::allocator<CNavWayPoint> >::~_List_base<CNavWayPoint, std::allocator<CNavWayPoint> >();
