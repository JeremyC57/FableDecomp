import sys
# addr heap(0/1) includes(;) fwd(;) K V CMP
rows=[l.rstrip('\n').split('|') for l in open(sys.argv[1]) if l.strip() and not l.startswith('#')]
for a,heap,inc,fwd,K,V,C in rows:
    s=[]
    s.append('#define FABLE_RETAIL_STLP_HEAP' if heap=='1' else None)
    s.append('#define FABLE_RETAIL_STLP_SORT_HEAP_BODY')
    for i in inc.split(';'):
        if i.startswith('D:'): s.append('#define '+i[2:])
    s.append('#include "stlport/fable_containers.h"')
    for i in inc.split(';'):
        if i and not i.startswith('D:'): s.append('#include "%s"'%i)
    for f in fwd.split('&'):
        if f: s.append(f)
    T='std::pair<%s,%s >'%(K,V); c='%s<%s,%s >'%(C,K,V)
    s.append('template void __fastcall std::sort_heap(%s*,%s*,%s);'%(T,T,c))
    open(sys.argv[2]+'/'+a+'.body','w').write('\n'.join(x for x in s if x)+'\n')
