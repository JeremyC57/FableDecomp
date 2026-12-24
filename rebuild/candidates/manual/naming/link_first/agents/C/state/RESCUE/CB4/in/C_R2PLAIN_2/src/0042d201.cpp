// std::map<NUISystem::CManager::EUsedKeys, long>::operator[](const NUISystem::CManager::EUsedKeys& k) -- STLport subscript: lower_bound, insert (k, long()) when absent, return the value
// Leaf: ??A?$map@W4EUsedKeys@CManager@NUISystem@@JU?$less@W4EUsedKeys@CManager@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4EUsedKeys@CManager@NUISystem@@J@std@@@5@@std@@QAEAAJABW4EUsedKeys@CManager@NUISystem@@@Z
// Retail: Fable.exe @ 0x0042D201, 67 bytes, `ret 4`; callers 0x0041DF2E.. (NUISystem::CManager Keys map, retail +0x24); label matches.
// Body: i = lower_bound(k) (_M_lower_bound 0x0042AE0E, node pointer in eax); if (i == end() || k < (*i).first) (signed (`jge`) enum-key compare)
// i = insert(i, value_type(k, long())) (0x0042CE29; the value_type temporary in the frame, the iterator argument built in its
// slot by the STLport iterator copy constructor, the returned iterator in the dead parameter slot); return (*i).second
// (node +0x14).
// Opt: size TU with frame pointer (`push ebp / mov ebp,esp`, `leave`, unaligned entry).
#pragma optimize("s", on)
namespace NUISystem { class CManager { public: enum EUsedKeys { USED_KEY_NONE }; }; }
namespace std {
template <class T> struct less {
    bool operator()(const T& x, const T& y) const { return x < y; }
};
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
template <class V> struct _Rb_tree_iterator : _Rb_tree_base_iterator {
    _Rb_tree_iterator(_Rb_tree_node_base* x) { _M_node = x; }
    _Rb_tree_iterator(const _Rb_tree_iterator& it) { _M_node = it._M_node; }
    V& operator*() const { return static_cast<_Rb_tree_node<V>*>(_M_node)->_M_value_field; }
};
template <class T> class allocator;
template <class P> struct _Select1st;
template <class K, class V, class KV, class C, class A> class _Rb_tree {
protected:
    _Rb_tree_node<V>* _M_header;
    unsigned int      _M_node_count;
    C                 _M_key_compare;
private:
    _Rb_tree_node<V>* _M_lower_bound(const K& k) const;    // 0x0042AE0E
public:
    typedef _Rb_tree_iterator<V> iterator;
    iterator lower_bound(const K& k) { return iterator(_M_lower_bound(k)); }
    iterator end() { return iterator(_M_header); }
    C key_comp() const { return _M_key_compare; }
};
template <class K, class T, class C = less<K>, class A = allocator<pair<const K, T> > > class map : public _Rb_tree<K, pair<const K, T>, _Select1st<pair<const K, T> >, C, A> {
public:
    typedef pair<const K, T> value_type;
    typedef _Rb_tree_iterator<value_type> iterator;
    iterator insert(iterator position, const value_type& v);
    T& operator[](const K& k)
    {
        iterator i = lower_bound(k);
        if (i == end() || key_comp()(k, (*i).first))
            i = insert(i, value_type(k, T()));
        return (*i).second;
    }
};
template long& map<NUISystem::CManager::EUsedKeys, long>::operator[](const NUISystem::CManager::EUsedKeys&);
}
