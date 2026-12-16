#!/usr/bin/env python3
# probe.py ADDR PORT.cpp [NEWSELF] : compile HEAD's row and the port (at the row's own path, catalog flags), then leafeq HEAD self -> NEWSELF
# (default: R7_VARIANTS canonical) and list the port object's function COMDATs. Run from the clean worktree root.
import os, sys, re, subprocess, shutil
R=os.getcwd(); LT='tools/decomp_pipeline/linux_lane/lane_tools'; KT=LT+'/coordinator/kit'; S=os.environ['S']
sys.path.insert(0, os.path.join(R, LT, 'pk_all')); sys.dont_write_bytecode=True
import pk_all as P
a, port = sys.argv[1].lower(), sys.argv[2]
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); ent={}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()]=kv
kv=ent[a]; src='rebuild/src/compiled/'+kv['Source']
fl=[f for f in kv.get('CompilerFlags','').split() if f not in ('/O2','/Oy','/W3')]
var={l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(S+'/p4b/r7/R7_VARIANTS.tsv')}
new=sys.argv[3] if len(sys.argv)>3 else var[a][2]
old=([l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if l.startswith(a+'\t')] or [None])[0]
OD=S+'/p4b/stl4/obj'; ho=f'{OD}/{a}.head.obj'; no=f'{OD}/{a}.port.obj'
def cc(s,o):
    if os.path.exists(o): os.remove(o)
    r=subprocess.run([sys.executable,'-I',LT+'/c32x/fx/cc.py',s,o]+fl,capture_output=True,text=True)
    return r.returncode==0 and os.path.exists(o), (r.stdout+r.stderr)[-1500:]
if not os.path.exists(ho):
    ok,log=cc(src,ho)
    if not ok: print('HEAD COMPILE FAIL',log); sys.exit(2)
bak=open(src,'rb').read(); shutil.copy(port,src)
try: ok,log=cc(src,no)
finally: open(src,'wb').write(bak)
if not ok: print('PORT COMPILE FAIL', log); sys.exit(3)
if old is None:
    lf=re.search(r'^// Leaf:\s*(\S+)',bak.decode('utf-8','replace'),re.M).group(1)
    hs,hsec,_,_=P.coff(ho); c=[f for f in P.functions(hs,hsec) if f.startswith(lf)]
    old=c[0] if len(c)==1 else None; print('old self from Leaf prefix:', old if old else c)
syms,secs,raw,relocs=P.coff(no); fn=sorted(P.functions(syms,secs))
if new=='AUTO':
    lf=re.search(r'^// Leaf:\s*(\S+)',bak.decode('utf-8','replace'),re.M).group(1)
    c=[f for f in fn if f.startswith(lf)]
    if len(c)!=1:
        c2=[f for f in c if f==old]; c=c2 or c
    if not c and '@std@@' in lf and '@@Q' in lf:
        c=[f for f in fn if f.startswith(lf[:lf.find('@std@@')]) and f.endswith(lf[lf.rfind('@@Q'):])]
    print('AUTO new self candidates', len(c)); new=c[0] if len(c)==1 else new
open(f'{OD}/{a}.new','w').write(new)
print('flags', ' '.join(fl) or '-'); print('new self in port:', new in fn)
if os.environ.get('V'): [print('  F', f[:200]) for f in fn]
# AUTOMAP=1: map each relocation target the two leaves differ in, pairwise by offset (the callee pairs a respell would carry)
args=[sys.executable,KT+'/leafeq.py',ho,no,old,new]
if os.environ.get('AUTOMAP'):
    sys.path.insert(0, os.path.join(R, LT, 'coordinator')); from objeq_rename import coff as C2
    def rl(o,leaf):
        secs,syms=C2(o); d=[s for s in syms.values() if s['name']==leaf and s['sec']>0][0]; s=secs[d['sec']-1]
        return {off:syms[i]['name'] for off,i,ty in s['rel']}
    a1,b1=rl(ho,old),rl(no,new); pairs=sorted({(a1[k],b1[k]) for k in a1 if k in b1 and a1[k]!=b1[k] and a1[k]!=old})
    mf=f'{OD}/{a}.map'; open(mf,'w').write('old\tnew\n'+''.join(f'{x}\t{y}\n' for x,y in pairs)); args.append(mf)
    print('callee pairs', len(pairs)); [print('  CP', x[:150], '->', y[:150]) for x,y in pairs]
r=subprocess.run(args,capture_output=True,text=True); print(r.stdout[-1200:], r.stderr[-600:])
