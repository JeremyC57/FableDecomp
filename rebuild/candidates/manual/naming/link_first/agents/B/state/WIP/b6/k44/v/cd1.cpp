// Leaf: ??A?$map@VCCharString@@W4EScriptActiveStatus@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@W4EScriptActiveStatus@@@std@@@4@@std@@QAEAAW4EScriptActiveStatus@@ABVCCharString@@@Z
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

template <class C> class CBasicString {
public:
    bool operator<(const CBasicString& other) const;     // 0x00429950
};

class CCharString
{
public:
    CBasicString<char>* PData;                           // +0x00
    CCharString(const CCharString& other);               // 0x0099EC30
    ~CCharString();                                      // 0x0099EAE0
    FABLE_FORCEINLINE bool operator<(const CCharString& other) const
    {
        if (other.PData == PData)
            return false;
        if (PData == 0)
            return true;
        if (other.PData == 0)
            return false;
        return *PData < *other.PData;
    }
};

#include "engine/EScriptActiveStatus.h"

namespace std {
template <class _Tp> inline _Tp __default_constructed(_Tp*) { return _Tp(); }   // _STLP_DEFAULT_CONSTRUCTED

template <class T> struct less {
    __declspec(noinline) bool operator()(const T& x, const T& y) const { return x < y; }   // 0x0042AAB3 for CCharString
};
template <class T> class allocator { };
template <class P> struct _Select1st { };
template <class V> struct _Nonconst_traits { };
template <class T1, class T2> struct pair {
    T1 first;
    T2 second;
    pair(const T1& a, const T2& b) : first(a), second(b) {}
};
struct _Rb_tree_node_base {
    bool                _M_color;
    _Rb_tree_node_base* _M_parent;
    _Rb_tree_node_base* _M_left;
    _Rb_tree_node_base* _M_right;
};
template <class V> struct _Rb_tree_node : _Rb_tree_node_base {
    V _M_value_field;                                    // +0x10
};
struct _Rb_tree_base_iterator {
    _Rb_tree_node_base* _M_node;
    bool operator==(const _Rb_tree_base_iterator& y) const { return _M_node == y._M_node; }
};
template <class V, class Traits> struct _Rb_tree_iterator : _Rb_tree_base_iterator {
    _Rb_tree_iterator(_Rb_tree_node<V>* x) { _M_node = x; }
    _Rb_tree_iterator(const _Rb_tree_iterator& it) { _M_node = it._M_node; }
    V& operator*() const { return static_cast<_Rb_tree_node<V>*>(_M_node)->_M_value_field; }
};
template <class K, class T, class C, class A> class map;
template <class K, class V, class KoV, class C, class A> class _Rb_tree {
public:
    _Rb_tree_node_base* _M_header;                       // +0x00
    unsigned int        _M_node_count;                   // +0x04
    C                   _M_key_compare;                  // +0x08
private:
    typedef _Rb_tree_node<V>* _Link_type;   // STLport-4.6.2 _tree.h (P4B_R7FIX2)
    _Link_type _M_lower_bound(const K& k) const;              // 0x00CD2884 (STLport 4.6 _tree.h: private)
    template <class K2, class T2, class C2, class A2> friend class map;
};
template <class K, class T, class C = less<K>, class A = allocator<pair<const K, T> > > class map {
public:
    typedef pair<const K, T> value_type;
    typedef _Rb_tree<K, value_type, _Select1st<value_type>, C, A> _Rep_type;
    typedef _Rb_tree_iterator<value_type, _Nonconst_traits<value_type> > iterator;
    _Rep_type           _M_t;                            // +0x00
    iterator insert(iterator position, const value_type& v);          // 0x00CD367C
    iterator lower_bound(const K& k) { return iterator(static_cast<_Rb_tree_node<value_type>*>(_M_t._M_lower_bound(k))); }
    iterator end() { return iterator(static_cast<_Rb_tree_node<value_type>*>(_M_t._M_header)); }
    C key_comp() const { return _M_t._M_key_compare; }
    T& operator[](const K& k)
    {
        iterator i = lower_bound(k);
        if (i == end() || key_comp()(k, (*i).first))
            i = insert(i, value_type(k, __default_constructed((T*)0)));
        return (*i).second;
    }
};
template EScriptActiveStatus& map<CCharString, EScriptActiveStatus>::operator[](const CCharString&);
}
