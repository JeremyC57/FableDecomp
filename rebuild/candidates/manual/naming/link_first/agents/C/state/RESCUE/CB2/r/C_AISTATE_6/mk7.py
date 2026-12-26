import os,re,shutil,glob
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; R=L+'r/C_AISTATE_6/'
rd=lambda f:[l.rstrip('\n').split() for l in open(R+f)]
A={q[0]:q[1] for q in rd('alloc.tsv')}; C={q[0]:q[1] for q in rd('ctor.tsv')}
T={}
for l in open(L+'r/AIS/tree.txt'):
    m=re.match(r'\s*(\S+) \| ctor (\S+) (\S+)/(\S+) alloc (\S+) slot0 (\w+):(\w+)',l)
    if m: T[m[1]]=m.groups()
os.makedirs(L+'r/C_AISTATE_7/e',exist_ok=True); os.makedirs(L+'r/C_AISTATE_7/inc/engine',exist_ok=True)
for k in ('6','7'):
    rows=[l.rstrip('\n').split('\t') for l in open(R+'rows_%s.tsv'%k)]; D=L+'r/C_AISTATE_%s/'%k
    old={q[0]:q[2] for q in rows}; cl=sorted({q[1] for q in rows},key=lambda c:C.get(c,'z'))
    out=[]
    for c in cl:
        if c not in C: print(k,'no ctor',c); continue
        t=T[c]; s0=t[6]; print(k,c,C[c],t[1],A[c],t[4],t[2],t[3],s0,s0 in old)
        out.append('\t'.join((C[c],A[c],s0,t[5],old.get(s0,'NOT IN KIT'),c))+'\n')
    open(D+'classes.tsv','w').write(''.join(out))
    a=sorted(q[0] for q in rows)
    if k=='7':
        for x in a:
            for e in ('cpp','obj'):
                if os.path.exists(R+'e/%s.%s'%(x,e)): shutil.copy2(R+'e/%s.%s'%(x,e),D+'e/')
    for f in ('in.txt','all.txt'): open(D+f,'w').write('\n'.join(a)+'\n')
    print(k,len(a),len(cl))
# headers needed per kit
def inc(k):
    n=set()
    st=[]
    for x in open(L+'r/C_AISTATE_%s/in.txt'%k).read().split(): st+=re.findall(r'#include "(engine/[^"]+)"',open(R+'e/%s.cpp'%x).read())
    while st:
        h=st.pop()
        if h in n: continue
        n.add(h)
        for q in (R+'inc/'+h,S+'wt_coord/rebuild/include/'+h):
            if os.path.exists(q): st+=re.findall(r'#include "(engine/[^"]+)"',open(q,errors='replace').read()); break
    return n
own={'engine/'+os.path.basename(p) for p in glob.glob(R+'inc/engine/*.h')}
for k in '67': print(k,sorted(x[7:] for x in inc(k)&own))
