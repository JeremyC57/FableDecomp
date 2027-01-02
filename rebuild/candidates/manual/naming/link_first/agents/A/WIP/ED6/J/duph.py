# the differing strong doubles again, from objects of the head: still there, strong, used in the own object, verdict of the emulator
import sys,os,glob,re; sys.argv=['x']; sys.path.insert(0,'w/J')
import importlib.util
s=importlib.util.spec_from_file_location('q','w/J/thinq.py'); m=importlib.util.module_from_spec(s); s.loader.exec_module(m)
from scan import *
V={}
for p in ('w/J/PLACE.tsv',):
    for l in open(p,encoding='latin1'): q=l.rstrip('\n').split('\t'); V[q[0],q[1],ah(q[7])]=q[6]
ld=m.load; S_=m.S
def load(a):
    p='w/J/duph/%s.obj'%a
    if not os.path.exists(p): return None
    o=Ob(p); b=open(p,'rb').read(); ps,nn=struct.unpack_from('<II',b,8); o.sel={}; i=0
    while i<nn:
        q=ps+18*i; v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,q+8)
        if c==3 and ax and v==0 and sc>0 and sc not in o.sel: o.sel[sc]=b[q+32]
        i+=1+ax
    return o
n=collections.Counter(); out=[]; cache={}
for l in open('w/J/DUPJ.tsv',encoding='latin1'):
    g,H,k,k2,A=l.rstrip('\n').split('\t')
    if k=='all equal': continue
    f=ah(g); H=H.split()
    for a,st in re.findall(r'(\w{8})=(home|no home|equal|differs|unknown|\?)',A):
        if st not in('differs','unknown'): continue
        if a not in cache: cache[a]=load(a)
        o=cache[a]
        if o is None: n['no object']+=1; out.append((g,H[0],a,'NO OBJECT','','','')); continue
        if f not in o.fn or o.fn[f][2]!=2: n['gone at the head']+=1; continue
        se=o.sel.get(o.fn[f][0],0); R=[(compare(o,f,h),h) for h in H]
        if any(r[0][0]=='equal' for r in R): n['equal now']+=1; continue
        if se not in(0,1): n['pick-any now']+=1; continue
        own=LEAF.get(a); own=own if own in o.fn else next((y for y in o.fn if own and y.startswith(own+'@')),None); r=o.reach(own) if own else {}
        us='used' if o.fn[f][0] in r else 'unused'; n['still strong and differs, '+us]+=1
        h=R[0][1]; out.append((g,h,a,us,R[0][0][0]+' '+R[0][0][1][:60],V.get((h,a,f),'-'),'%d/%d'%(len(o.code(f)[0]),len(rd(int(h,16),8)))))
for k,v in n.most_common(): print(v,k)
out.sort(key=lambda t:(t[3]!='used',t[1],t[2]))
open('w/J/DUPH.tsv','w').write(''.join('\t'.join(t)+'\n' for t in out))
for t in out: print(t[1],t[2],t[3],t[5],t[0][:80],t[4],sep='\t')
