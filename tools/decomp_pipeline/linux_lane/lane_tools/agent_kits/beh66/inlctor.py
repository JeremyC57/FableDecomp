# inlctor.py <header> <Class> <MACRO> <ctor-line> <comment...>: add an add-only inline-ctor opt-in at the end of the class's VIRTUAL_MODEL
# body (before `public:\n};\n#pragma pack(pop)`) and pin every following unpinned FABLE_STATIC_ASSERT up to the #else at its old line.
import sys,re
p,cls,mac,ctor=sys.argv[1:5]; com=sys.argv[5:]
L=open(p).read().split('\n')
v=next(k for k in range(len(L)) if L[k].startswith('#ifdef FABLE_RETAIL_') and L[k].endswith('_VIRTUAL_MODEL'))
c=next(k for k in range(v,len(L)) if L[k].startswith('class %s : '%cls) and L[k].endswith('{'))
i=next(k for k in range(c+2,len(L)) if L[k]=='public:')   # the second public: (the generator's closing one)
blk=['#ifdef %s'%mac]+['    // %s'%c for c in com]+['    %s'%ctor,'#endif']
n=len(blk); L=L[:i]+blk+L[i:]
j=i+n
while not L[j].startswith('#else'):
    if L[j].startswith('FABLE_STATIC_ASSERT('):
        old=j-n+1
        L[j]=L[j].replace('FABLE_STATIC_ASSERT(','FABLE_STATIC_ASSERT_AT(%d, '%old,1)+'   // pinned at its old line (BEH55)'
        print('pinned',old)
    j+=1
open(p,'w').write('\n'.join(L))
