"""foreignsel.py SRCDIR OBJDIR ADDR..: main's rule of 28 Dec: every definition of a foreign name in the rows' objects that is strong (COMDAT NODUPLICATES or no COMDAT) is a stop, also with
equal bytes (a strong copy clashes with a pick-any home as well). Foreign: a name that is not the row's own (its Leaf line). Names of the rows of one unit (a row's source includes the
other's) are listed apart as UNIT: the link takes one object of a unit. OBJDIR holds ADDR.obj or the tree aa/bb/ADDR/ADDR.obj. Data ($SG, class tables, statics) is not judged."""
import os,re,struct,sys
W=os.environ.get('HEADTREE',os.environ['S']+'/wt_coord')
D,O=sys.argv[1:3]; rows=sys.argv[3:]
def sel(o):
    b=open(o,'rb').read(); _,ns,_,ps,nsy,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*nsy; r={}; s={}; i=0
    nm=lambda x:x.rstrip(b'\0').decode('latin-1') if x[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0',1)[0].decode('latin-1')
    fl=[struct.unpack_from('<I',b,20+oh+40*k+36)[0] for k in range(ns)]
    while i<nsy:
        x=b[ps+18*i:ps+18*i+18]; v,sc,ty,cl,na=struct.unpack_from('<IhHBB',x,8)
        if cl==3 and na and v==0 and sc>0 and sc not in s: s[sc]=b[ps+18*(i+1)+14]
        if sc>0 and cl==2: r[nm(x[:8])]=(sc,ty)
        i+=1+na
    return {n:({1:'NODUP',2:'ANY'}.get(s.get(c,0),'OTHER%d'%s.get(c,0)) if fl[c-1]&0x1000 else 'NONE',bool(fl[c-1]&0x20)) for n,(c,ty) in r.items()}
src={a:open(D+'/%s.cpp'%a,encoding='latin-1').read() for a in rows}
leaf={a:(re.search(r'^// Leaf: *(\S+)',t,re.M) or [0,''])[1] for a,t in src.items()}
par={a:(re.search(r'^#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',t,re.M) or [0,a])[1] for a,t in src.items()}
def _root(a,seen=()):   # main, 2026-12-28 (0x00AA9600 includes 0x00AA8360, itself thin): follow every step, through rows outside the list too
    global _tree
    p=par.get(a)
    if p is None:
        if _tree is None:
            import subprocess
            _tree={}
            for l in subprocess.run(['git','-C',W,'grep','-E','^#include "../src/compiled/','HEAD','--','rebuild/src/compiled'],capture_output=True,text=True,errors='replace').stdout.split('\n'):
                m=re.match(r'HEAD:\S*_([0-9a-f]{8})\.cpp:#include "[^"]*_([0-9a-f]{8})\.cpp"',l)
                if m: _tree.setdefault(m[1],m[2])
        p=_tree.get(a,a)
    return a if p==a or p in seen else _root(p,seen+(a,))
_tree=None; par={a:_root(a) for a in rows}
home={}
for l in open(W+'/rebuild/oracles/self_symbols.tsv',encoding='latin-1'):
    q=l.split('\t')
    if len(q)>1: home.setdefault(q[1].strip(),[]).append(q[0])
import glob,json
c=sorted(glob.glob(os.environ['S']+'/cb1tmp/leafidx_head_*.json'),key=os.path.getmtime)   # homes.py's index: first Leaf line of every landed source, link_order_first
if c:
    for n,q in json.load(open(c[-1])).items(): home.setdefault(n,[]).extend(q)
for a in rows: 
    if leaf[a]: home.setdefault(leaf[a],[]).append(a)
bad=unit=n=0
for a in rows:
    p=O+'/%s.obj'%a
    if not os.path.exists(p): p=O+'/%s.new.obj'%a
    if not os.path.exists(p): p=O+'/%s/%s/%s/%s.obj'%(a[:2],a[2:4],a,a)
    for s,(k,code) in sorted(sel(p).items()):
        if not code or s==leaf[a] or s.startswith(leaf[a]) and leaf[a]: continue
        n+=1
        if k=='ANY': continue
        h=sorted(set(home.get(s,[])))
        if any(par.get(x,x)==par[a] for x in h): unit+=1; print('UNIT',a,s[:150],k,'home',*h); continue
        bad+=1; print('STRONG FOREIGN',a,s[:200],k,'home',*(h or ['-']))
print('foreignsel %d rows, %d foreign functions defined, %d strong in the unit of the row, %d strong: %s'%(len(rows),n,unit,bad,'STOP' if bad else 'OK')); sys.exit(bool(bad))
