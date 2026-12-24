"""00ac96e0: UpdateCost's copy with retail's bytes, pick-any (B's note of 2026-12-23)"""
def fix(b):
    G=[b]
    def rep(o,n):
        assert G[0].count(o)==1,(G[0].count(o),o); G[0]=G[0].replace(o,n)
    for o,n in R: rep(o,n)
    t=G[0]; i=t.index('    void erase(iterator __position)\n    {'); j=t.index('\n    }\n',i)+7
    return t[:i]+'    void erase(iterator __position);\n'+t[j:]
R=[]
def rep(o,n): R.append((o,n))
rep('''    iterator insert_equal(const value_type& __x);       // 0x00AD54B0 for the cost multimap
''','''    // Bodies visible as in the TU of 0x00AC8A60 (both stay out of line): UpdateCost's copy then gets retail's bytes.
    __declspec(noinline) iterator insert_equal(const value_type& __v)       // 0x00AD54B0 for the cost multimap
    {
        _Link_type __y = _M_header._M_data;
        _Link_type __x = (_Link_type)__y->_M_parent;
        while (__x) {
            __y = __x;
            __x = (_Link_type)(_M_key_compare(_KeyOfValue()(__v), _KeyOfValue()(__x->_M_value_field)) ? __x->_M_left : __x->_M_right);
        }
        return _M_insert(__x, __y, __v, 0);
    }
''')
rep('''    iterator _M_insert(_Base_ptr __x, _Base_ptr __y, const value_type& __v, _Base_ptr __w = 0);
''','''private:
    __declspec(noinline) iterator _M_insert(_Base_ptr __x, _Base_ptr __y, const value_type& __v, _Base_ptr __w = 0)
    {
        _Link_type __z;
        if (__y == _M_header._M_data || (__w == 0 && (__x != 0 || _M_key_compare(_KeyOfValue()(__v), _KeyOfValue()(((_Link_type)__y)->_M_value_field))))) {
            __z = _M_create_node(__v);
            __y->_M_left = __z;
            if (__y == _M_header._M_data) {
                _M_header._M_data->_M_parent = __z;
                _M_header._M_data->_M_right = __z;
            }
            else if (__y == _M_header._M_data->_M_left)
                _M_header._M_data->_M_left = __z;
        }
        else {
            __z = _M_create_node(__v);
            __y->_M_right = __z;
            if (__y == _M_header._M_data->_M_right)
                _M_header._M_data->_M_right = __z;
        }
        __z->_M_parent = __y;
        __z->_M_left = 0;       // this order: 0x00AD45EF stores +8, then +0xC
        __z->_M_right = 0;
        _Rb_global_inst::_Rebalance(__z, _M_header._M_data->_M_parent);
        ++_M_node_count;
        return iterator(__z);
    }
public:
''')

rep('__declspec(noinline) void COptimisedPrimitive::UpdateCost(','__declspec(noinline) inline void COptimisedPrimitive::UpdateCost(')
rep('It stays out of line as in retail.\n','It stays out of line as in retail;\n// inline makes it a pick-any copy, equal to the landed row 0x00AC8A60 (with the bodies of insert_equal and _M_insert visible above).\n')
