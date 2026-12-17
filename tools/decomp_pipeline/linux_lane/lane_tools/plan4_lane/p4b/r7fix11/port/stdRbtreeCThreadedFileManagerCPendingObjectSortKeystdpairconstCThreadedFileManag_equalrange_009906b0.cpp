// std::_Rb_tree<CThreadedFileManager::CPendingObjectSortKey, std::pair<const CThreadedFileManager::CPendingObjectSortKey, CThreadedFileManager::CFileObject*>, ...>::equal_range(const key_type& k) -- STLport: the [lower_bound(k), upper_bound(k)) iterator pair
// Leaf: ?equal_range@?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Select1st@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@U?$less@VCPendingObjectSortKey@CThreadedFileManager@@@4@V?$allocator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@4@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@@2@@std@@U12@@2@ABVCPendingObjectSortKey@CThreadedFileManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009906b0, 42 bytes, thiscall, pair result through the hidden pointer, `ret 8`.
// Identity (proven): its callees are bound ?_M_upper_bound@?$_Rb_tree@VCPendingObjectSortKey@CThreadedFileManager@@U?$pair@$$CBVCPendingObjectSortKey@CThreadedFileManager@@PAVCFileObject@2@@std@@... 0x0098FCA0 and the matching _M_lower_bound 0x009901D0 (the CThreadedFileManager::DeviceQueue pending-object maps); no caller (unreferenced).
// Callees: _M_upper_bound(const key_type&) const 0x0098FCA0 and _M_lower_bound(const key_type&) const 0x009901D0 (thiscall).
// Shape (family L057): `return pair<iterator, iterator>(lower_bound(k), upper_bound(k));` -- the upper bound is computed
//   first (right-to-left arguments) and kept in ebx.
// wfm4 TFM (rename only): the out-of-line bounds this file binds are declared private, as STLport declares them and as their owners
//   0x009901D0 / 0x0098FCA0 (respelled in the same unit) and binder 0x00990CD0 spell them (`ABE`); the object differs from HEAD only
//   in those undefined symbols.
class CThreadedFileManager {
public:
    class CFileObject;
    class CPendingObjectSortKey {                          // Ego_r.pdb, 4 bytes
    public:
        CFileObject* Object;                              // +0x00
    };
};
namespace std {
template <class _Tp> class allocator { };
template <class _Tp> struct less { };
template <class _T1, class _T2> struct pair {
    typedef _T1 first_type;
    _T1 first;
    _T2 second;
    pair(const _T1& __a, const _T2& __b) : first(__a), second(__b) { }
};
template <class _Pair> struct _Select1st { };
struct _Rb_tree_node_base {
    bool _M_color;                                        // +0x00
    _Rb_tree_node_base* _M_parent;                        // +0x04
    _Rb_tree_node_base* _M_left;                          // +0x08
    _Rb_tree_node_base* _M_right;                         // +0x0C
};
template <class _Value> struct _Rb_tree_node : public _Rb_tree_node_base {   // STLport-4.6.2 _tree.h (P4B_R7FIX: the bounds return it)
    _Value _M_value_field;                                // +0x10
};
template <class _Tp> struct _Nonconst_traits { };
template <class _Value, class _Traits> struct _Rb_tree_iterator {
    _Rb_tree_node_base* _M_node;
    _Rb_tree_iterator(_Rb_tree_node_base* __x) : _M_node(__x) { }
    _Rb_tree_iterator(const _Rb_tree_iterator& __it) : _M_node(__it._M_node) { }
};
template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>
class _Rb_tree {
public:
    typedef _Key key_type;
    typedef _Rb_tree_iterator<_Value, _Nonconst_traits<_Value> > iterator;
    _Rb_tree_node_base* _M_header;                        // +0x00
    unsigned int _M_node_count;                           // +0x04
    _Compare _M_key_compare;                              // +0x08
    private:
    typedef _Rb_tree_node<_Value>* _Link_type;   // STLport-4.6.2 _tree.h (P4B_R7FIX)
    _Link_type _M_lower_bound(const key_type& __k) const;   // 0x009901D0
    _Link_type _M_upper_bound(const key_type& __k) const;   // 0x0098FCA0
    public:
    iterator lower_bound(const key_type& __x) { return iterator(_M_lower_bound(__x)); }
    iterator upper_bound(const key_type& __x) { return iterator(_M_upper_bound(__x)); }
    pair<iterator, iterator> equal_range(const key_type& __x)
    {
        return pair<iterator, iterator>(lower_bound(__x), upper_bound(__x));
    }
};
}
typedef std::pair<const CThreadedFileManager::CPendingObjectSortKey, CThreadedFileManager::CFileObject* > TValue;
typedef std::_Rb_tree<CThreadedFileManager::CPendingObjectSortKey, TValue, std::_Select1st<TValue>, std::less<CThreadedFileManager::CPendingObjectSortKey >, std::allocator<TValue> > TTree;
template std::pair<TTree::iterator, TTree::iterator> TTree::equal_range(const CThreadedFileManager::CPendingObjectSortKey&);