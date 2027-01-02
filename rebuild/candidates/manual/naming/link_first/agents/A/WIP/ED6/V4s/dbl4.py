# strong functions that stand in more than one unit, library rows 0x00C89B00..0x00CA5000, before and after the kit
import sys,os,re; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
ST=set(re.sub(r'@\d+$','',l.split('\t')[1].lstrip('_@')) for l in open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv') if '00c89b00'<=l[:8]<'00ca5000')
P={x[-12:-4]:x for x in open('w/J/cpps.txt').read().split()}; A=sorted(a for a in P if '00c89b00'<=a<'00ca5000')
def syms(p):
    b=open(p,'rb').read(); ps,n=struct.unpack_from('<II',b,8); st=ps+18*n; R={}; i=0; sel={}
    while i<n:
        q=b[ps+18*i:ps+18*i+18]; v,sec,ty,sc,aux=struct.unpack('<IhHBB',q[8:]); nm=q[:8]
        nm=nm.rstrip(b'\0').decode('latin1') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0].decode('latin1')
        if sc==3 and aux and v==0 and sec>0: sel[sec]=b[ps+18*(i+1)+14]
        R[nm]=(sec,sc,ty); i+=1+aux
    return {n for n,(s,c,t) in R.items() if s>0 and c==2 and t==0x20 and sel.get(s,1) in(0,1)},{n for n,(s,c,t) in R.items() if s==0 and c==2}
K=S
def unit(a,new):
    f='w/V4/all/%s.cpp'%a; t=open(f if new and os.path.exists(f) else W+P[a],encoding='latin1').read(); m=re.search(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',t); return m[1] if m else a
def obj(u,new):
    for p in [K+'/codex_review/kits/C_VORBIS_2/_work/obj/%s.%s.obj'%(u,'new' if new else 'head'),K+'/lanes/ED2/work_C_VORBIS_2/obj/%s.%s.obj'%(u,'new' if new else 'head'),'w/V4/lib/%s.obj'%u]:
        if os.path.exists(p): return p
for new in (False,True):
    U={}; no=[]
    for a in A: U.setdefault(unit(a,new),[]).append(a)
    D=collections.defaultdict(list); Un=collections.defaultdict(list)
    for u in U:
        p=obj(u,new)
        if not p: no.append(u); continue
        d,x=syms(p)
        for n in d: D[n].append(u)
        for n in x: Un[n].append(u)
    dd={n:v for n,v in D.items() if len(v)>1}; print('after' if new else 'before',len(A),'rows',len(U),'units; double',len(dd),'functions in',len({u for v in dd.values() for u in v}),'units; units without an object',len(no),no[:20]); 
    print("  ",dd)
    miss=[n for n in Un if n not in D and re.sub(r'@\d+$','',n).lstrip('_@') in ST]; print('   needed, nobody offers:',{n:Un[n] for n in miss})
