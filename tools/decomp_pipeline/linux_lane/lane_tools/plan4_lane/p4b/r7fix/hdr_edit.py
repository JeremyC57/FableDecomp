# hdr_edit.py : P4B_R7FIX flat edit of rebuild/include/stlport/fable_map.h (run from the worktree root)
p='rebuild/include/stlport/fable_map.h'; t=open(p,encoding='utf-8',newline='').read()
def rep(old,new,n=1):
    global t
    assert t.count(old)==n,(old[:80],t.count(old)); t=t.replace(old,new)
rep("""    // Per-TU opt-in (wf4, row 0x004B3CE0 CQuestManager::ActivateQuests): STLport 4.6 _tree.h spelling -- lower_bound / upper_bound /
    // equal_range are inline wrappers over the out-of-line `_Base_ptr _M_lower_bound(const key_type&) const` / `_M_upper_bound`
""","""    // Per-TU opt-in (wf4, row 0x004B3CE0 CQuestManager::ActivateQuests): STLport 4.6.2 _tree.h spelling -- lower_bound / upper_bound /
    // equal_range are inline wrappers over the out-of-line private `_Link_type _M_lower_bound(const key_type&) const` / `_M_upper_bound`
    // (P4B_R7FIX, PLAN4 rulings R7d / R7e: STLport-4.6.2/stlport/stl/_tree.h lines 482 and 495 declare both `_Link_type`, the typed
    // node pointer, as do 4.5.1 / 4.5.3 / 4.6 / 4.6.1; only 5.0.x, whose header node is embedded rather than allocated, returns `_Base_ptr`)
""")
rep("""    _Rb_tree_node_base* _M_lower_bound(const K& key) const {
        _Link_type y=this->_M_header._M_data,x=_M_root();""","""    _Link_type _M_lower_bound(const K& key) const {
        _Link_type y=this->_M_header._M_data,x=_M_root();""")
rep("""    _Rb_tree_node_base* _M_upper_bound(const K& key) const {
        _Link_type y=this->_M_header._M_data,x=_M_root();""","""    _Link_type _M_upper_bound(const K& key) const {
        _Link_type y=this->_M_header._M_data,x=_M_root();""")
rep("""#ifdef FABLE_RETAIL_INVENTORY_TYPED_LOWER_BOUND_PASS29
    // STLport 4.6.2 _tree.h returns the typed node. The inventory map consumes its pair at the native lower bound.
    _Link_type _M_lower_bound(const K& key) const;
#else
    _Rb_tree_node_base* _M_lower_bound(const K& key) const;
#endif
""","""    _Link_type _M_lower_bound(const K& key) const;   // STLport-4.6.2/stlport/stl/_tree.h:482 (P4B_R7FIX: the PASS29 typed opt-in is now the only spelling)
""")
rep("""    // wfm4 TFM opt-in: the private `_Base_ptr _M_upper_bound(const key_type&) const` spelling of this map's out-of-line upper
    // bound (owner 0x0098FCA0, binder 0x00990CD0; every _M_upper_bound table line binds it). Declaration only.
    _Rb_tree_node_base* _M_upper_bound(const K& key) const;""","""    // wfm4 TFM opt-in: the private `_Link_type _M_upper_bound(const key_type&) const` of this map's out-of-line upper bound
    // (owner 0x0098FCA0, binder 0x00990CD0; STLport-4.6.2/stlport/stl/_tree.h:495, P4B_R7FIX). Declaration only.
    _Link_type _M_upper_bound(const K& key) const;""")
rep("""#else
    _Rb_tree_node_base* _M_upper_bound(const K& key) const;
#endif
#endif
public:""","""#else
    _Link_type _M_upper_bound(const K& key) const;   // STLport-4.6.2/stlport/stl/_tree.h:495 (P4B_R7FIX)
#endif
#endif
public:""")
rep("""template<> __declspec(noinline) inline
_Rb_tree_node_base* CUIStateTree::_M_lower_bound(const unsigned long& __k) const""","""template<> __declspec(noinline) inline
CUIStateTree::_Link_type CUIStateTree::_M_lower_bound(const unsigned long& __k) const   // STLport-4.6.2 _tree.h:482 return (P4B_R7FIX)""")
open(p,'w',encoding='utf-8',newline='').write(t); print('ok')
