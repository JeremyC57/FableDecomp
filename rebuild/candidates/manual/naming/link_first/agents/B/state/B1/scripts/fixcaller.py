import sys,re
src,dst=sys.argv[1],sys.argv[2]; s=open(src).read()
DEC_OLD=re.compile(r'''(    (?:__declspec\(noinline\)|NOINLINE) _Self& operator--\(\)[^\n]*\n    \{\n)        if \(_M_node->_M_color == false && _M_node->_M_parent->_M_parent == _M_node\)\n            _M_node = _M_node->_M_right;\n        else if \(_M_node->_M_left != 0\) \{\n            _Base_ptr __y = _M_node->_M_left;\n            while \(__y->_M_right != 0\)\n                __y = __y->_M_right;\n            _M_node = __y;\n        \}\n        else \{\n            _Base_ptr __y = _M_node->_M_parent;\n            while \(_M_node == __y->_M_left\) \{\n                _M_node = __y;\n                __y = __y->_M_parent;\n            \}\n            _M_node = __y;\n        \}\n        return \*this;\n    \}\n''')
DEC_NEW=r'''\1        // B1 (kit B_TREEITER_1): retail's out-of-line step (the 0x0056CD10 / fable_map.h form, _Rb_global::_M_decrement inlined) works on
        //   a local copy of the node and stores it back once; this copy is now IDENTICAL to the iterator row's (gate 6b). The leaf only calls it.
        _Base_ptr __x = _M_node;
        if (__x->_M_color == false && __x->_M_parent->_M_parent == __x)
            __x = __x->_M_right;
        else if (__x->_M_left != 0) {
            _Base_ptr __y = __x->_M_left;
            while (__y->_M_right != 0)
                __y = __y->_M_right;
            __x = __y;
        }
        else {
            _Base_ptr __y = __x->_M_parent;
            while (__x == __y->_M_left) {
                __x = __y;
                __y = __y->_M_parent;
            }
            __x = __y;
        }
        _M_node = __x;
        return *this;
    }
'''
n=0
if "--dec" in sys.argv:
    s,k=DEC_OLD.subn(DEC_NEW,s); n+=k
INC_OLD=re.compile(r'''    ((?:__declspec\(noinline\)|NOINLINE) )_Self& operator\+\+\(\) \{ _M_increment\(\); return \*this; \}[^\n]*\n''')
INC_NEW=r'''    \1_Self& operator++()   // B1 (kit B_TREEITER_1): retail's out-of-line step, node in a local, stored back once (IDENTICAL to the iterator row's copy)
    {
        _Base_ptr __x = _M_node;
        if (__x->_M_right != 0) {
            __x = __x->_M_right;
            while (__x->_M_left != 0)
                __x = __x->_M_left;
        }
        else {
            _Base_ptr __y = __x->_M_parent;
            while (__x == __y->_M_right) {
                __x = __y;
                __y = __y->_M_parent;
            }
            if (__x->_M_right != __y)
                __x = __y;
        }
        _M_node = __x;
        return *this;
    }
'''
if '--inc' in sys.argv:
    s,k=INC_OLD.subn(INC_NEW,s); n+=k*10
open(dst,'w').write(s); print('subs',n)
