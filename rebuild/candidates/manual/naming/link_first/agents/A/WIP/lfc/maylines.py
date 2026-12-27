"""every MAY address and the stay-strong ones against the source lines of both debug PDBs"""
import sys,re,os,pickle
S=sys.argv[1]; sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator')
import srclines as L
def table(n,pdb,exe,tsv):
    c=S+'/oc/srcl_%s.pkl'%n
    if os.path.exists(c): return pickle.load(open(c,'rb'))
    P=L.Pdb(pdb); seg=L.segments(exe); mods=P.modules(); by={}; out={}
    for l in open(tsv,encoding='latin1'):
        q=l.rstrip('\r\n').split('\t')
        if len(q)>6 and q[1].isdigit(): by.setdefault(q[0].lower(),[]).append(q)
    for m,F in by.items():
        if m not in mods: continue
        H={}
        for s,off,cb,fn,ln in P.lines(mods[m]): H.setdefault(seg[s-1]+off,[]).append((fn,[x for _,x in ln if x<0xf00000]))
        for q in F:
            for fn,ln in H.get(int(q[2],16),[]):
                if ln: out.setdefault((q[5],q[6]),set()).add((q[0].split('\\')[-1],int(q[1]),fn.replace('/','\\').split('\\')[-1].lower(),min(ln),max(ln)))
            out.setdefault((q[5],q[6]),set())
    pickle.dump(out,open(c,'wb')); return out
D=S+'/pdb/debug tlc/'
F=table('f',D+'FableWin.pdb',D+'FableWin.exe','ghidra_out/fablewin_obj_functions.tsv'); R=table('r',D+'Ego_r.pdb',D+'ego_r.exe','ghidra_out/egor_obj_functions.tsv')
fd={k[1]:v for k,v in F.items()}; fp={}; rp={}
for k,v in F.items(): fp.setdefault(k[0],set()).update(v)
for k,v in R.items(): rp.setdefault(k[0],set()).update(v)
self_={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\r\n').split('\t')
    if len(q)>1 and q[1].startswith('?'): self_[q[0].lower()]=q[1]
import glob
for g in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    a=g[-12:-4]
    if a in self_ or not re.fullmatch('[0-9a-f]{8}',a): continue
    m=re.search(r'^// Leaf: (\?\S+)',open(g,errors='replace').read(6000),re.M)
    if m: self_[a]=m[1]
src=open('tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py').read(); i=src.index('MAY = ('); may=[]
for l in src[i:src.index('\ndef ',i)].splitlines(): may+=re.findall(r"'([0-9a-f]{8})'",l.split('#')[0])
def plain(s):
    m=re.match(r'\?\?([01])(.+?)@@',s)
    if m and '?$' not in s: p=m[2].split('@'); return '::'.join(reversed(p))+'::'+('~' if m[1]=='1' else '')+p[0]
    m=re.match(r'\?(\w+)@([\w@]+?)@@',s)
    return '::'.join(reversed(m[2].split('@')))+'::'+m[1] if m else None
from collections import Counter
C=Counter(); ALL=[]
for a in (sys.argv[2:] or may):
    s=self_.get(a,''); v=fd.get(s); w='F'
    if not v: v=fp.get(plain(s) or '-'); w='Fplain'
    if not v: v=rp.get(plain(s) or '-'); w='Rplain'
    if v is None: k='not in the lists'
    elif not v: k='no lines'
    else:
        ext={x[2].rsplit('.',1)[-1] for x in v}; k='header' if not ext&{'cpp','c'} else 'CPP' if ext<={'cpp','c'} else 'both'
    C[k]+=1; ALL.append((a,k,w,s,sorted(v or [])))
    if k in('CPP','both') or len(sys.argv)>2: print(a,k,w,s[:90],sorted(v or [])[:3])
print(C)

pickle.dump(ALL,open(S+'/oc/may_all.pkl','wb'))
