import sys; sys.path[:0]=['.','pylib']
from famgen import *; import objcmp
O=['STLP_FINAL_INSERTION_SORT_BODY','STLP_SORT_FASTCALL','STLP_SORT_FASTCALL_BODY','STLP_SORT_FINAL_INSERTION_OUTOFLINE']
for f in sys.argv[1:]:
    N=['__final_insertion_sort','sort']; s=ME+'/tmp/s_%s.cpp'%f; open(s,'w').write(multi(f,O,N)); o=s[:-4]+'.obj'
    print(f,'rc',subprocess.run(['bash',ME+'/tools/trial2.sh',s,o]).returncode)
    for a,(g,n,P) in fam.F.items():
        if g==f and n in N:
            r,T=objcmp.cmp(o,P,int(a,16)); print(a,n,r,' '.join('%08x=%s'%(t,'OK' if '%08x'%t in fam.F and fam.F['%08x'%t][2]==q else q[:60]) for q,t in T))
