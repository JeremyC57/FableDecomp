import glob,os
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; X=L+'in/C_MAPX/src/'
def src(r): return open(glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]).read()
B1='''// Fidelity: scaffolding, not retail. STLport's bodies of the three map<CCharString, long> constructors, compiled for size as their homes
//   0x00430022, 0x0043019F and 0x00430345 are; the constructor below still expands them.
#pragma optimize("s", on)
namespace std {
typedef pair<const CCharString, long> SBrushValue;
typedef _Rb_tree<CCharString, SBrushValue, _Select1st<SBrushValue>, less<CCharString>, allocator<SBrushValue> > SBrushTree;
template<> inline _Rb_tree_base<SBrushValue, allocator<SBrushValue> >::_Rb_tree_base(const allocator<SBrushValue>& a) : _M_header(a, 0)
{ _M_header._M_data = _M_header.allocate(1); }
template<> inline SBrushTree::_Rb_tree(const less<CCharString>& comp, const allocator<SBrushValue>& a)
    : _Rb_tree_base<SBrushValue, allocator<SBrushValue> >(a), _M_node_count(0), _M_key_compare(comp) { _M_empty_initialize(); }
template<> inline map<CCharString, long>::map() : _M_t(less<CCharString>(), allocator<SBrushValue>()) { }
}
#pragma optimize("", on)

'''
t=src('005066e0'); a='class CWorldMap : public CBaseClassNonCopyable'; assert t.count(a)==1
open(X+'005066e0.cpp','w').write(t.replace(a,B1+a))
