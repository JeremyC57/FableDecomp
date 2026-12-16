// std::_Rb_tree::_M_copy(_Link_type x, _Link_type p) -- structural copy of a screen-filter bypass map subtree: clone the root, recurse into right children, walk the left spine iteratively
// Leaf: ?_M_copy@?$_Rb_tree@PAVCThing@@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@U?$_Select1st@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@3@U?$less@PAVCThing@@@3@V?$allocator@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@3@@std@@AAEPAU?$_Rb_tree_node@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@2@PAU32@0@Z
// Widened in place (P4B_STL4, PLAN4 ruling C5-R1, the STL3 follow-on): the port onto the shared stlport/fable_map.h is not usable here
//   (its tree is the 0x008843F0 instance, whose header port is NEQ at 0x008840D0; this TU's _M_clone_node / _M_create_node copies must carry the widened spelling), so the row-local model keeps its body and takes STLport 4.6.2's spelling: _Rb_tree_iterator<V, _Nonconst_traits<V> >
//   and the fifth parameter class _Alloc = allocator<V>. LEAFEQ PASS against HEAD.
//   Was ?_M_copy@?$_Rb_tree@PAVCThing@@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@U?$_Select1st@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@3@U?$less@PAVCThing@@@3@@std@@AAEPAU?$_Rb_tree_node@U?$pair@QAVCThing@@VCThingGraphicByPassFlagState@CScreenFilterEntry@CScreenEffectPriorityStack@NScreenEffect@@@std@@@2@PAU32@0@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00884490, length 198 bytes (`ret 8`).
// Identity: `map<CThing*, CThingGraphicByPassFlagState>` = NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry
//   ::reset (Ego_r.pdb); callers: itself (twice), the landed tree operator= 0x00884770 and 0x00884A9B. The catalog
//   label "TreeNode_DeepCopy" is descriptive.
// Callees: _M_clone_node @ 0x00884120 (this chunk; the first clone), itself, and inlined in the loop: malloc @
//   0x00BFEA0E, CBaseIntelligentPointer ctor @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90 (vtable
//   0x01238C6C).
// Shape: STLport 4.x `_M_copy` without exceptions (no _STLP_TRY frame). VC7.1 calls the inline _M_clone_node out of
//   line for the top node and expands it inside the left-spine loop; `this` and `top` live in frame words.
extern "C" void* __cdecl malloc(unsigned int size);     // 0x00BFEA0E (the STLport malloc allocator)
inline void* operator new(unsigned int, void* where) { return where; }

class CBaseObject;
class CThing;

#pragma pack(push, 1)                                   // retail packs CIntelligentPointer (CThingGraphicArgPasser is 9 bytes)
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer();                          // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                 // 0x00A01C10
    CBaseObject* GetPItem() const;                      // 0x00A01B50
    void SetPItem(CBaseObject* item);                   // 0x00A01B90
private:
    void* PData;                                        // +4
};

template <class T>
class CIntelligentPointer : public CBaseIntelligentPointer {   // CIntelligentPointer<CThing>: vtable 0x01238C6C
public:
    CIntelligentPointer() { SetPItem(0); }
    CIntelligentPointer(const CIntelligentPointer& other) { SetPItem(other.GetPItem()); }
};

namespace NScreenEffect {
class CScreenEffectPriorityStack {
public:
    struct CScreenFilterEntry {
        class CThingGraphicByPassFlagState {            // Ego_r.pdb, 9 bytes
        public:
            CIntelligentPointer<CThing> thing;          // +0
            bool bypassReset;                           // +8
            CThingGraphicByPassFlagState() : bypassReset(false) { }
        };
    };
};
}
#pragma pack(pop)

typedef NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::CThingGraphicByPassFlagState CByPassState;

namespace std {
template <class _Tp> class allocator;
template <class _T1, class _T2>
struct pair {
    typedef _T1 first_type;
    typedef _T2 second_type;
    _T1 first;
    _T2 second;
    pair(const _T1& __a, const _T2& __b) : first(__a), second(__b) { }
    pair(const pair<_T1, _T2>& __o) : first(__o.first), second(__o.second) { }
};

template <class _Tp>
inline void _Construct(_Tp* __p, const _Tp& __val) { new (__p) _Tp(__val); }

struct _Rb_tree_node_base {
    typedef bool _Color_type;
    _Color_type _M_color;                               // +0
    _Rb_tree_node_base* _M_parent;                      // +4
    _Rb_tree_node_base* _M_left;                        // +8
    _Rb_tree_node_base* _M_right;                       // +0xC
};

template <class _Value>
struct _Rb_tree_node : public _Rb_tree_node_base {
    _Value _M_value_field;                              // +0x10
};

template <class _Dummy>
class _Rb_global {
public:
    static void __cdecl _Rebalance(_Rb_tree_node_base* __x, _Rb_tree_node_base*& __root);   // 0x0042971D
};
typedef _Rb_global<bool> _Rb_global_inst;

template <class _Value> struct _Nonconst_traits { };
template <class _Value, class _Traits> struct _Rb_tree_iterator {
    _Rb_tree_node_base* _M_node;
    _Rb_tree_iterator() { }
    _Rb_tree_iterator(_Rb_tree_node_base* __x) { _M_node = __x; }
    _Rb_tree_iterator(const _Rb_tree_iterator& __it) { _M_node = __it._M_node; }
    _Value& operator*() const { return ((_Rb_tree_node<_Value>*)_M_node)->_M_value_field; }
};

template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc = allocator<_Value> >
class _Rb_tree {
public:
    typedef _Rb_tree_node<_Value> _Node;
    typedef _Rb_tree_node<_Value>* _Link_type;
    typedef _Rb_tree_node_base* _Base_ptr;
    typedef _Value value_type;
    typedef _Key key_type;
    typedef _Rb_tree_iterator<_Value, _Nonconst_traits<_Value> > iterator;

    _Node* _M_header;                                   // +0 (the alloc proxy's data: the header node)
    unsigned int _M_node_count;                         // +4
    _Compare _M_key_compare;                            // +8

    _Node* _M_allocate() { return (_Node*)malloc(sizeof(_Node)); }
protected:
    _Link_type _M_create_node(const value_type& __x);
protected:
    _Link_type _M_clone_node(_Link_type __x);
private:
    iterator _M_insert(_Base_ptr __x, _Base_ptr __y, const value_type& __v, _Base_ptr __w);
private:
    _Link_type _M_copy(_Link_type __x, _Link_type __p);
public:

    _Base_ptr& _M_root() const { return _M_header->_M_parent; }
    _Base_ptr& _M_leftmost() const { return _M_header->_M_left; }
    _Base_ptr& _M_rightmost() const { return _M_header->_M_right; }
    static _Base_ptr& _S_left(_Base_ptr __x) { return __x->_M_left; }
    static _Base_ptr& _S_right(_Base_ptr __x) { return __x->_M_right; }
    static _Base_ptr& _S_parent(_Base_ptr __x) { return __x->_M_parent; }
    static const _Key& _S_key(_Base_ptr __x) { return _KeyOfValue()(((_Link_type)__x)->_M_value_field); }
};

template <class _Pair>
struct _Select1st {
    const typename _Pair::first_type& operator()(const _Pair& __x) const { return __x.first; }
};
template <class _Tp>
struct less {
    bool operator()(const _Tp& __x, const _Tp& __y) const { return __x < __y; }
};
}


namespace std {
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
inline typename _Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_Link_type
_Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_M_create_node(const value_type& __x)
{
    _Link_type __tmp = _M_allocate();
    _Construct(&__tmp->_M_value_field, __x);
    return __tmp;
}
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
inline typename _Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_Link_type
_Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_M_clone_node(_Link_type __x)
{
    _Link_type __tmp = _M_create_node(__x->_M_value_field);
    __tmp->_M_color = __x->_M_color;
    __tmp->_M_left = 0;
    __tmp->_M_right = 0;
    return __tmp;
}
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
typename _Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_Link_type
_Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>::_M_copy(_Link_type __x, _Link_type __p)
{
    // structural copy.  __x and __p must be non-null.
    _Link_type __top = _M_clone_node(__x);
    __top->_M_parent = __p;

    if (__x->_M_right)
        __top->_M_right = _M_copy((_Link_type)_S_right(__x), __top);
    __p = __top;
    __x = (_Link_type)_S_left(__x);

    while (__x != 0) {
        _Link_type __y = _M_clone_node(__x);
        __p->_M_left = __y;
        __y->_M_parent = __p;
        if (__x->_M_right)
            __y->_M_right = _M_copy((_Link_type)_S_right(__x), __y);
        __p = __y;
        __x = (_Link_type)_S_left(__x);
    }
    return __top;
}
template class _Rb_tree<CThing*, pair<CThing* const, CByPassState>, _Select1st<pair<CThing* const, CByPassState> >, less<CThing*> >;
}