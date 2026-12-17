import sys
p='rebuild/src/compiled/00/a6/STLRbtree_Mlowerbound_00a609c0.cpp'; s=open(p).read()
a='template <class _T1, class _T2> class pair {\npublic:\n'
b='template <class _T1, class _T2> struct pair {               // STLport 4.6.2 _pair.h: a struct (P4B_R13A)\n'
assert s.count(a)==1; s=s.replace(a,b)
a='    _Link_type _M_lower_bound(const _Key& __k) const;\n};'
b='private:                                                    // STLport 4.6.2 _tree.h: _M_lower_bound is private (P4B_R13A)\n    _Link_type _M_lower_bound(const _Key& __k) const;\n};'
assert s.count(a)==1; s=s.replace(a,b); open(p,'w').write(s); print('ok')
