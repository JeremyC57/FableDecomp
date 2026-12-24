import re
I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_ALLOC_2/src/'
E=dict(encoding='utf-8',errors='surrogateescape',newline=''); T={}
def g(r): 
    if r not in T: T[r]=open(I+r+'.cpp',**E).read()
    return T[r]
def rep(r,*ab):
    t=g(r)
    for a,b in ab:
        assert a in t,(r,a[:70]); t=t.replace(a,b)
    T[r]=t
def wrap(r,a,b,after=True):
    # namespace std from line starting a to the end of text b
    t=g(r); i=t.index(a); j=t.index(b,i)+len(b); T[r]=t[:i]+'namespace std {\n'+t[i:j]+'\n}'+t[j:]
# 799cd0
wrap('00799cd0','template <class T> inline T* uninitialized_fill_n','template class vector<CCreaturePointer>;')
# 70b240: everything from the first template on
t=g('0070b240'); t=t.replace('struct __false_type { __false_type() {} };\n','',1)
t=t.replace('#pragma auto_inline(off)\nnamespace std {\n','#pragma auto_inline(off)\n').replace('    return __cur;\n}\n}\n#pragma auto_inline(on)','    return __cur;\n}\n#pragma auto_inline(on)')
t=t.replace('template <class _Tp>\ninline const _Tp& (max)','namespace std {\nstruct __false_type { __false_type() {} };\n\ntemplate <class _Tp>\ninline const _Tp& (max)',1).rstrip('\n')+'\n}\n'; T['0070b240']=t
for r,a in (('007119c0','struct __true_type {};'),('00711e30','struct __true_type { __true_type() {} };')):
    t=g(r); i=t.index('class CAnimSet {'); j=t.index('};\n',i)+3; cls=t[i:j]; t=t[:i]+t[j:].lstrip('\n')
    t=t.replace(a,cls+'\nnamespace std {\n'+a,1)
    if r=='00711e30':
        i=t.index('class CAnimateThing {'); j=t.index('\n};\n',i)+4; c=t[i:j].replace('list<CAnimSet>','std::list<CAnimSet>'); t=t[:i]+'}\n\n'+c+'\nnamespace std {'+t[j:]
    T[r]=t.rstrip('\n')+'\n}\n'
for r in ('00814d90','00815770','00a11610'):
    t=g(r); i=t.index('template <class _Tp> class allocator;'); j=t.index('\n};\n',i)+4
    h=t[:i]+'namespace std {\n'+t[i:j]+'}\n'; b=re.sub(r'(?<![:\w])vector<C3DVector>','std::vector<C3DVector>',t[j:]); T[r]=h+b
rep('00815770',('GetFirstIntersectionWithLine(CThing* thing','GetFirstIntersectionWithLine(const CThing& thing'),('GetFirstIntersectionWithTriangle(CThing* thing','GetFirstIntersectionWithTriangle(const CThing& thing'))
rep('007b5030',('template <class T> struct _Deque_iterator {','template <class T> struct _Nonconst_traits;\ntemplate <class T, class _Traits> struct _Deque_iterator {'),('typedef _Deque_iterator<T> _Self;','typedef _Deque_iterator<T, _Traits> _Self;'),('_Deque_iterator<CCrimeWaitingForBribe>','_Deque_iterator<CCrimeWaitingForBribe, _Nonconst_traits<CCrimeWaitingForBribe> >'))
rep('0058123a',('template <class _Tp> struct _List_iterator {','template <class _Tp> struct _Nonconst_traits;\ntemplate <class _Tp, class _Traits> struct _List_iterator {'),('typedef _List_iterator<CHeroMarriageInfo>  ','typedef _List_iterator<CHeroMarriageInfo, _Nonconst_traits<CHeroMarriageInfo> >  '))
rep('00655a52',('template <class _Tp> struct _List_iterator {','template <class _Tp> struct _Nonconst_traits;\ntemplate <class _Tp, class _Traits> struct _List_iterator {'),('typedef _List_iterator<_Tp> iterator;','typedef _List_iterator<_Tp, _Nonconst_traits<_Tp> > iterator;'))
for r in ('004eacbb','004eafe8','007092b0'):
    t=g(r); m=re.search(r'(?m)^    [\w:]+\*? ?_M_allocate_and_copy\(',t); j=t.index('\n    }\n',m.start())+7
    T[r]=t[:m.start()]+'protected:\n'+t[m.start():j]+'public:\n'+t[j:]
for r,t in T.items(): open(I+r+'.cpp','w',**E).write(t)
open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/a2e.rows','a').write('\n'.join(T)+'\n'); print(len(T))
