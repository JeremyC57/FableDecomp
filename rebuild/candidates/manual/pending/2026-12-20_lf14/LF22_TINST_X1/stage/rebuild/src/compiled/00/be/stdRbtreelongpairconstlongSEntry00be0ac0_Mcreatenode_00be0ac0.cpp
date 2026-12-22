// protected: struct std::_Rb_tree_node<struct std::pair<long const, struct CEngineStaticMapFileBlockManager::CFileBlock>> * __thiscall std::_Rb_tree<long, struct std::pair<long const, struct CEngineStat
// Leaf: ?_M_create_node@?$_Rb_tree@JU?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@U?$_Select1st@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@ABU?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE0AC0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_X1; best evidence, one source): the retail caller 0x00BE0B20 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?_M_create_node@?$_Rb_tree@JU?$pair@$$CBJUSEntry_00be0ac0@@@std@@U?$_Select1st@U?$pair@$$CBJUSEntry_00be0ac0@@....
// Model: the caller 0x00BE0B20's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at c905c9bc81).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
extern "C" void* __cdecl malloc(unsigned int size);
extern "C" void __cdecl free(void* p);
void __cdecl operator delete(void* p);
inline void* operator new(unsigned int, void* p) { return p; }
#include "engine/CCountedPointer.h"
class CBankFileAsyncEntry;
class CBankFileAsyncData;
namespace std {
template <class T> struct less { bool operator()(const T& a, const T& b) const { return a < b; } };
template <class T> class allocator { };
template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
};
template <class P> struct _Select1st { };
struct _Rb_tree_node_base {
    bool                _M_color;                           
    _Rb_tree_node_base* _M_parent;                          
    _Rb_tree_node_base* _M_left;                            
    _Rb_tree_node_base* _M_right;                           
};
template <class V> struct _Rb_tree_node : _Rb_tree_node_base {
    V _M_value_field;                                       
};
template <class Dummy> class _Rb_global {
public:
    static void __cdecl _Rebalance(_Rb_tree_node_base* x, _Rb_tree_node_base*& root);    
    static _Rb_tree_node_base* __cdecl _Rebalance_for_erase(_Rb_tree_node_base* z, _Rb_tree_node_base*& root,
                                                            _Rb_tree_node_base*& leftmost, _Rb_tree_node_base*& rightmost);    
};
typedef _Rb_global<bool> _Rb_global_inst;
struct _Rb_tree_base_iterator {
    _Rb_tree_node_base* _M_node;
    void _M_increment()
    {
        if (_M_node->_M_right != 0) {
            _M_node = _M_node->_M_right;
            while (_M_node->_M_left != 0)
                _M_node = _M_node->_M_left;
        }
        else {
            _Rb_tree_node_base* y = _M_node->_M_parent;
            while (_M_node == y->_M_right) {
                _M_node = y;
                y = y->_M_parent;
            }
            if (_M_node->_M_right != y)
                _M_node = y;
        }
    }
};
template <class V> struct _Rb_tree_iterator : _Rb_tree_base_iterator {
    _Rb_tree_iterator(_Rb_tree_node_base* x) { _M_node = x; }
    _Rb_tree_iterator(const _Rb_tree_iterator& it) { _M_node = it._M_node; }
    _Rb_tree_iterator& operator++() { _M_increment(); return *this; }
    _Rb_tree_iterator operator++(int) { _Rb_tree_iterator tmp = *this; _M_increment(); return tmp; }
    bool operator!=(const _Rb_tree_iterator& y) const { return _M_node != y._M_node; }
};
template <class T> inline void _Destroy(T* p) { p->~T(); }
template <class T1, class T2> inline void _Copy_Construct(T1* p, const T2& value) { new (p) T1(value); }
template <class K, class V, class KoV, class C, class A> class _Rb_tree {
public:
    typedef _Rb_tree_node<V>*     _Link_type;
    typedef _Rb_tree_iterator<V>  iterator;
    _Rb_tree_node_base* _M_header;                          
    unsigned int        _M_node_count;                      
    C                   _M_key_compare;                     
    static _Rb_tree_node_base*& _S_left(_Rb_tree_node_base* x) { return x->_M_left; }
    static _Rb_tree_node_base*& _S_right(_Rb_tree_node_base* x) { return x->_M_right; }
    static _Rb_tree_node_base*& _S_parent(_Rb_tree_node_base* x) { return x->_M_parent; }
    static const K& _S_key(_Rb_tree_node_base* x) { return ((_Link_type)x)->_M_value_field.first; }
    _Rb_tree_node_base*& _M_root() const { return _M_header->_M_parent; }
    _Rb_tree_node_base*& _M_leftmost() const { return _M_header->_M_left; }
    _Rb_tree_node_base*& _M_rightmost() const { return _M_header->_M_right; }
protected:
    _Link_type _M_create_node(const V& x)
    {
        _Link_type tmp = (_Link_type)malloc(sizeof(_Rb_tree_node<V>));
        _Copy_Construct(&tmp->_M_value_field, x);
        return tmp;
    }
private:
    iterator _M_insert(_Rb_tree_node_base* x_, _Rb_tree_node_base* y_, const V& v, _Rb_tree_node_base* w_ = 0);
public:
    iterator begin() { return iterator(_M_header->_M_left); }
    iterator end() { return iterator(_M_header); }
    void erase(iterator position)
    {
        _Link_type y = (_Link_type)_Rb_global_inst::_Rebalance_for_erase(position._M_node, _M_header->_M_parent,
                                                                         _M_header->_M_left, _M_header->_M_right);
        _Destroy(&y->_M_value_field);
        if (y != 0)
            free(y);
        --_M_node_count;
    }
};
template <class K, class T, class C, class A> class map {
public:
    typedef pair<const K, T> value_type;
    typedef _Rb_tree<K, value_type, _Select1st<value_type>, C, A> _Rep_type;
    typedef typename _Rep_type::iterator iterator;
    _Rep_type _M_t;
    iterator begin() { return _M_t.begin(); }
    iterator end() { return _M_t.end(); }
    void erase(iterator position) { _M_t.erase(position); }
};
}
class CEngineStaticMapFileBlockManager {
public:
    struct CFileBlock {
        long                                RefCount;       
        bool                                LowPriority;    
        CCountedPointer<CBankFileAsyncData> LoadingData;    
    };
};
template <class K, class V, class KoV, class C, class A>
typename std::_Rb_tree<K, V, KoV, C, A>::iterator
std::_Rb_tree<K, V, KoV, C, A>::_M_insert(_Rb_tree_node_base* x_, _Rb_tree_node_base* y_, const V& v, _Rb_tree_node_base* w_)
{
    _Link_type w = (_Link_type)w_;
    _Link_type x = (_Link_type)x_;
    _Link_type y = (_Link_type)y_;
    _Link_type z;
    if (y == _M_header || (w == 0 && (x != 0 || _M_key_compare(v.first, _S_key(y))))) {
        z = _M_create_node(v);
        _S_left(y) = z;
        if (y == _M_header) {
            _M_root() = z;
            _M_rightmost() = z;
        }
        else if (y == _M_leftmost())
            _M_leftmost() = z;
    }
    else {
        z = _M_create_node(v);
        _S_right(y) = z;
        if (y == _M_rightmost())
            _M_rightmost() = z;
    }
    _S_parent(z) = y;
    _S_left(z) = 0;
    _S_right(z) = 0;
    _Rb_global_inst::_Rebalance(z, _M_header->_M_parent);
    ++_M_node_count;
    return iterator(z);
}
typedef std::pair<const long, CEngineStaticMapFileBlockManager::CFileBlock> TBlockValue;

template std::_Rb_tree_node<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock> > * std::_Rb_tree<long, std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock>, std::_Select1st<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock> >, std::less<long>, std::allocator<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock> > >::_M_create_node(std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock> const &);
