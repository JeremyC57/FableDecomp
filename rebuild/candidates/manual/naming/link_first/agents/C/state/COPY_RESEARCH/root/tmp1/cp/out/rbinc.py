import sys,re
D='/tmp/claude-0/s/912842151751/scratchpad/tmp1/cp/out/drafts/'
m=open(D+'00777b30.cpp').read()
a=m.index('template<class Dummy>class _Rb_global {'); b=m.index('typedef _Rb_global<bool>_Rb_global_inst;\n')
blk=m[a:b]
for r,h in (l.split(':') for l in sys.argv[1:]):
    p=D+r+'.cpp'; t=open(p).read()
    old='template<class Dummy>class _Rb_global {public:typedef _Rb_tree_node_base*_Base_ptr;static _Base_ptr __cdecl _M_increment(_Base_ptr);};typedef _Rb_global<bool>_Rb_global_inst;'
    assert t.count(old)==1,r
    t=t.replace(old,blk.replace('0x00776CF0','0x'+h.upper())+'typedef _Rb_global<bool>_Rb_global_inst;')
    if not t.endswith('\n'): t+='\n'
    open(p,'w').write(t)
