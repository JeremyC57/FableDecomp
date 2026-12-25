"""thin.py ROW... : third step, only for a deleting destructor whose class does not come out with its table in its own file: if the file of a constructor of the
class (same run) holds it with the bytes and calls of Fable.exe, the row becomes a thin row of that file (Option S). work/fix4/<row>.pkl"""
import os,re,sys,pickle,glob
import ct,clp,rowfix2 as F
R=F.R; W=F.W; os.makedirs(R+'fix4',exist_ok=True)
def res(a):
    for d in ('fix3','fix2'):
        p=R+f'{d}/{a}.pkl'
        if os.path.exists(p):
            z=pickle.load(open(p,'rb'))
            if z['ok']: return z['text']
rows=sys.argv[1:] or sorted(f[:8] for f in os.listdir(R+'fix2')); ctor={}
for a in rows:
    m=re.match(r'\?\?0(.*?@@)',F.DB['self'].get(a,''))
    if m: ctor.setdefault(m[1],[]).append(a)
for a in rows:
    q=R+f'fix3/{a}.pkl'
    if os.path.exists(q) and pickle.load(open(q,'rb'))['ok']: continue
    lf=F.DB['self'].get(a,''); m=re.match(r'\?\?_G(.*?@@)',lf)
    if not m: continue
    why='no constructor of the class in this run'
    for k in ctor.get(m[1],[]):
        t=res(k)
        if not t: why='constructor %s does not come out'%k; continue
        z=clp.judge(a,t,'thin')
        if z['rc']==0 and z['own'].startswith('same') and all(v.startswith('right') or v=='not emitted' for v in z['tabs'].values()):
            src=ct.path(k).split('rebuild/src/')[1]; c=lf[4:].split('@@')[0]; c='::'.join(reversed(c.split('@')))
            tx=f"// {c}::`scalar deleting dtor'(unsigned int) -- the compiler's own function of the class: it runs the destructor and frees the object when bit 0 of the flags is set\n// Leaf: {lf}\n// Unit: Option S thin row (owner ruling 2026-11-24) of 0x{k.upper()}, whose file writes the class table and with it this function; it has no code of its own.\n// Retail: Fable.exe (TLC, VC7.1) @ 0x{a.upper()}; the callees are named by the unit.\n#include \"../src/{src}\"\n"
            pickle.dump(dict(ok=True,text=tx,of=k),open(R+f'fix4/{a}.pkl','wb')); print(a,'THIN of',k,flush=True); break
        why='constructor %s: %s %s'%(k,z['own'] or z['msg'],' '.join(x+' '+v for x,v in z['tabs'].items() if not v.startswith(('right','not')))[:150])
    else: print(a,'NO',why[:250],flush=True)
