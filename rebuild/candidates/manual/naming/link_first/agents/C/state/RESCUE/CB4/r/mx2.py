exec(open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/mx1.py').read().split('t=src(')[0])
def rep(t,a,b):
    assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
a='class CWorldMap : public CBaseClassNonCopyable'
for r in ('005066e0','0051cdf0'):
    b=B1 if r=='005066e0' else B1.replace('the constructor below still expands them','the CWorldMap constructor below still expands them')
    open(X+r+'.cpp','w').write(rep(src(r),a,b+a))
H='''// Fidelity: scaffolding, not retail. STLport's bodies of the two tree constructors of map<CCharString, long>, compiled for size as their
//   homes 0x00430022 and 0x0043019F are; the function below still expands them.
#pragma optimize("s", on)
namespace std {
typedef pair<const CCharString, long> SStringLongValue;
typedef _Rb_tree<CCharString, SStringLongValue, _Select1st<SStringLongValue>, less<CCharString>, allocator<SStringLongValue> > SStringLongTree;
template<> inline _Rb_tree_base<SStringLongValue, allocator<SStringLongValue> >::_Rb_tree_base(const allocator<SStringLongValue>& a)
    : _M_header(allocator<_Rb_tree_node<SStringLongValue> >(), (_Rb_tree_node<SStringLongValue>*)0)
{ _M_header._M_data = _M_header.allocate(1); }
template<> inline SStringLongTree::_Rb_tree(const less<CCharString>& c, const allocator<SStringLongValue>& a)
    : _Rb_tree_base<SStringLongValue, allocator<SStringLongValue> >(a), _M_node_count(0), _M_key_compare(c) { _M_empty_initialize(); }
}
#pragma optimize("", on)
'''
t=src('004304e0'); open(X+'004304e0.cpp','w').write(rep(t,'// The original factory (PDB',H+'// The original factory (PDB'))
t=src('004317d0'); open(X+'004317d0.cpp','w').write(rep(t,'// The original factory makes',H+'// The original factory makes'))
t=src('00b420f0'); a='void CEngineWorldMap::OpenStaticMapsUsing'; open(X+'00b420f0.cpp','w').write(rep(t,a,H+a))
# 007808b0: a specialization block with the tree typedef exists already
t=src('007808b0'); a='template<> inline void EffectStringMapTree::clear() {'
ins='''// The two constructors of the tree, homes 0x00430022 and 0x0043019F (scaffolding like the bodies below).
template<> inline _Rb_tree_base<EffectStringMapValue,allocator<EffectStringMapValue> >::_Rb_tree_base(const allocator<EffectStringMapValue>& a)
    : _M_header(allocator<_Rb_tree_node<EffectStringMapValue> >(),(_Rb_tree_node<EffectStringMapValue>*)0) { _M_header._M_data=_M_header.allocate(1); }
template<> inline EffectStringMapTree::_Rb_tree(const less<CCharString>& c,const allocator<EffectStringMapValue>& a)
    : _Rb_tree_base<EffectStringMapValue,allocator<EffectStringMapValue> >(a),_M_node_count(0),_M_key_compare(c) { _M_empty_initialize(); }
'''
open(X+'007808b0.cpp','w').write(rep(t,a,ins+a))
# 0062ee80 00738dc0: local model
for r,v,ty in (('0062ee80','pair<const long, CCharString>','0x00450E6E'),('00738dc0','EWeaponClass','0x00451303')):
    t=src(r); a='template <class _Key, class _Compare = less<_Key>, class _Alloc = allocator<_Key> >\nclass set {'
    ins=f'''// Fidelity: scaffolding, not retail. STLport's body of the tree base constructor, compiled for size as its home {ty} is; the copy constructor
//   below still expands it.
#pragma optimize("s", on)
template<> inline _Rb_tree_base<{v}, allocator<{v} > >::_Rb_tree_base(const allocator<{v} >& __a)
    : _M_header(_M_node_allocator_type(__a), (_Node*)0) {{ _M_header._M_data = _M_header.allocate(1); }}
#pragma optimize("", on)
'''
    open(X+r+'.cpp','w').write(rep(t,a,ins+a))
