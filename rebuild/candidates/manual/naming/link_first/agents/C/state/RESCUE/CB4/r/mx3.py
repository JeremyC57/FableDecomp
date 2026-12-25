exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/mx2.py').read().split("a='class CWorldMap")[0])
t=src('009f9160')
t=rep(t,'template <class _Key, class _Value, class _Compare, class _Alloc>\nclass _Rb_tree :','template <class _Pair> struct _Select1st {};\n\ntemplate <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>\nclass _Rb_tree :')
t=rep(t,'_Rb_tree<_Key, value_type, _Compare, _Alloc> _M_t;','_Rb_tree<_Key, value_type, _Select1st<value_type>, _Compare, _Alloc> _M_t;')
def blk(k,v,val,tree,h):
    return f'''typedef pair<const {k}, {v}> {val};
typedef _Rb_tree<{k}, {val}, _Select1st<{val}>, less<{k}>, allocator<{val}> > {tree};
template<> inline _Rb_tree_base<{val}, allocator<{val}> >::_Rb_tree_base(const allocator<{val}>&)   // {h[0]}
    : _M_header(allocator<_Node>(), (_Node*)0) {{ _M_header._M_data = _M_header.allocate(1); }}
template<> inline {tree}::_Rb_tree(const less<{k}>& __comp, const allocator<{val}>& __a)   // {h[1]}
    : _Rb_tree_base<{val}, allocator<{val}> >(__a), _M_node_count(0), _M_key_compare(__comp) {{ _M_empty_initialize(); }}
template<> inline map<{k}, {v}>::map() : _M_t(less<{k}>(), allocator<{val}>()) {{}}   // {h[2]}
'''
B='''// Fidelity: scaffolding, not retail. STLport's bodies of the constructors of the two maps below, compiled for size as their homes are; the
//   CProfileManager constructor still expands them.
#pragma optimize("s", on)
namespace std {
'''+blk('long','CCharString','SNameValue','SNameTree',('0x00450E6E','0x0045170F','0x00454AD1'))+blk('CCharString','long','SIDValue','SIDTree',('0x00430022','0x0043019F','0x00430345'))+'''}
#pragma optimize("", on)

'''
a='class CWideStringData;'; open(X+'009f9160.cpp','w').write(rep(t,a,B+a))
