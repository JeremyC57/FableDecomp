"""cph.py KIT ROW...: compiles in/KIT/src/ROW.cpp; own function v HEAD; every copy in the object whose name a kit home has, v the home's object of the build b/KIT; and copies gained / lost v HEAD"""
import sys,os
src=open(os.environ['L']+'/tools/q.py').read(); K=sys.argv[1]; rows=sys.argv[2:]
exec(src[:src.index('for r in rows:')])
nm={}
for l in open(f'{L}/b/{K}/OWNERS.tsv').read().splitlines()[1:]:
    f=l.split('\t'); nm[f[1]]=f[0]
HO={}
def home(s):
    a=nm[s]
    if a not in HO:
        v=[v for k,v in secs(f'{L}/b/{K}/_work/obj/{a}.new.obj').items() if k[1]==s]; HO[a]=v[0] if v else None
    return HO[a]
for r in rows:
    h=glob.glob(f'rebuild/src/compiled/*/*/*_{r}.cpp')[0]; ho=f'{T}/{r}.h.obj'
    if not os.path.exists(ho): cc(h,ho)
    n=f'{L}/in/{K}/src/{r}.cpp'
    if not os.path.exists(n): n=h
    q=f'{T}/{r}.cpp'; open(q,'w').write(open(n).read()); no=f'{T}/{r}.n.obj'; out=cc(q,no)
    if not os.path.exists(no): print(r,'COMPILE FAIL',[l for l in out.split('\n') if 'error' in l][:4]); continue
    A,B=secs(ho),secs(no); old=P[r+'#self'] if r+'#self' in P else None
    m=[(k,v) for k,v in A.items() if k[0].startswith('.text') and old and (N(k[1])==N(old) or k[1]==old)]
    own='?'
    if m:
        k,v=m[0]; c=[1 for k2,v2 in B.items() if v2[0]==v[0] and [x[:2] for x in v2[1]]==[x[:2] for x in v[1]] and [N(x[2]) for x in v2[1]]==[N(x[2]) for x in v[1]]]; own='SAME' if c else 'DIFF %d v %s'%(len(v[0]),[len(v2[0]) for k2,v2 in B.items() if k2[1]==k[1]])
    print(r,own)
    ta={k[1] for k in A if k[0].startswith('.text')}; tb={k[1] for k in B if k[0].startswith('.text')}
    for k,v in B.items():
        if k[0].startswith('.text') and k[1] in nm:
            H0=home(k[1]); e=H0 and v[0]==H0[0] and [(x[0],x[1],N(x[2])) for x in v[1]]==[(x[0],x[1],N(x[2])) for x in H0[1]]
            u=sum(1 for k2,v2 in B.items() if k2!=k for x in v2[1] if x[2]==k[1])
            print('   ',nm[k[1]],'EQ' if e else 'NEQ',len(v[0]),'home',len(H0[0]) if H0 else None,'refs',u,k[1][:50])
    for s in sorted(ta-tb): print('    lost  ',s[:120])
    for s in sorted(tb-ta): print('    gained',s[:120])
    O=[(k,v) for k,v in A.items() if k[0].startswith('.text') and k in B and (v[0]!=B[k][0] or [x[2] for x in v[1]]!=[x[2] for x in B[k][1]])]
    for k,v in O: print('    changed',k[1][:110],len(v[0]),'->',len(B[k][0]))
