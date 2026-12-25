"""hand.py: HAND.tsv, VT_GONE.tsv from HEAD's and the new objects (own names, call and data targets at the same retail address), DESCRIPTIVE deletes"""
import sys; sys.argv=['x']
exec(open('SDIR/lanes/CB3/d1/leaf.py').read().split("V=S+'/lanes")[0])
P=S+'/lanes/CB3/script1/'; I=S+'/lanes/CB3/in/C_SCRIPTSLOTS_1/'; own=dict(l.rstrip('\n').split('\t') for l in open(P+'own.tsv'))
for a,n in own.items(): homes[n].add(int(a,16))
def rel(f,r,lf):
    sy,SC=load(f); y=[z for z in filter(None,sy) if z[2]>0 and z[3]==2 and (z[0]==lf if lf else int(r,16) in homes.get(z[0],()))]
    if not y: return None,{}
    c=SC[y[0][2]]; A=int(r,16); o={}
    for a,m,t in c[1]:
        va=struct.unpack('<i',b_(A+a,4))[0]; ad=struct.unpack_from('<i',c[0],a)[0]; o[(A+a+4+va)&0xffffffff if t==0x14 else (va-ad)&0xffffffff]=m
    return y[0][0],o
H_=[]; gone=[]
for r in open(I+'rows.txt').read().split():
    lf=re.search(r'^// Leaf: *(\S+)',open(I+f'src/{r}.cpp').read(),re.M)[1]; a,A=rel(P+f'head/{r}.obj',r,None); b,B=rel(P+f'try/z/n/{r}.obj',r,lf)
    if a is None or b is None: print('no function',r,a,b); continue
    if a!=b: H_.append((r,a,b,r))
    for t in sorted(set(A)&set(B)):
        if A[t]!=B[t] and not A[t].startswith(('??_C@','.','$')) and not B[t].startswith(('??_C@','.','$')): H_.append((r,A[t],B[t],'%08x'%t))
    tb=lambda f:set(re.findall(r'(\?\?_7\S+) retail (\w{8})',open(f).read())); h,n=tb(P+f'head/{r}.vt'),tb(P+f'try/z/n/{r}.vt')
    for s,t in sorted(h-n): gone.append((r,s,t,sorted(x for x,y in n if y==t)))
open(I+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(x)+'\n' for x in H_)); print(open(I+'HAND.tsv').read()); print(gone)
