"""trial.py : cures of the eight units, as texts only (nothing in the worktree): each compiled with the row's flags; row's own functions against the landed object, the wrong copy against its home, names without an address that stay undefined"""
import os,sys,shutil; sys.path.insert(0,os.environ['KEEP']+'/used2'); from names import *
Q=O+'try/'; os.makedirs(Q,exist_ok=True); T={l.split('\t')[3]:(l.split('\t')[2],l.rstrip('\n').split('\t')[11]) for l in open(os.environ['L']+'/helpers/diff.tsv')}
def cut(t,a,b,new,end=True):
    i=t.index(a); j=t.index(b,i)+(len(b) if end else 0); return t[:i]+new+t[j:]
def rep(t,*p):
    for a,b in p: assert t.count(a)>=1,a; t=t.replace(a,b,1)
    return t
def syms(o):
    raw=open(o,'rb').read(); secs,y=coff(o); F={}; U=set()
    for x in y.values():
        if x['sec']>0 and secs[x['sec']-1]['ch']&0x20 and x['name'][0] in '?_@' and not x['name'].startswith(('.','@comp','@feat')):
            s=secs[x['sec']-1]; F[H(x['name'])]=(bytes(s['raw']),tuple((v,t,H(y[i]['name']) if not y[i]['name'].startswith('$') else '$') for v,i,t in s['rel']))
        if x['sec']==0 and x['cls']==2: U.add(x['name'])
    return F,U
def go(a,t,tag=''):
    h,n=T[a]; p=Q+os.path.basename(src(a)); open(p,'w').write(t); f=re.search(r"CompilerFlags = '([^']+)'",CAT[a]); f=[x for x in (f[1].split() if f else []) if x not in('/O2','/Oy','/W3')]; o=Q+a+'.obj'
    if os.path.exists(o): os.remove(o)
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',p,o]+f,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]),capture_output=True,text=True)
    if not os.path.exists(o) or r.returncode: print(a,tag,'COMPILE',r.stdout[-700:]); return
    A,ua=syms(obj(a)); B,ub=syms(o); G,_=syms(obj(h)); k=H(n); me=S1[a] if a in S1 else None
    print(a,tag,'| own function','none' if not me else 'EQUAL' if A.get(H(me))==B.get(H(me)) else 'DIFFERS %s->%s'%(len(A[H(me)][0]),len(B.get(H(me),[b''])[0])),'| copy', 'gone' if k not in B else 'EQUAL to home' if B[k]==G[k] else 'differs','| nobody',[u[:70] for u in ub if not ADDR(u) and not u.startswith(('__','??_C'))])
    for z in sorted(set(A)|set(B)):
        if A.get(z)!=B.get(z) and z!=k and z!=H(me or ''): print('     ','new' if z not in A else 'gone' if z not in B else 'changed',z[:110],ADDR(z))
S1={}
for l in open(W+'rebuild/oracles/self_symbols.tsv'):
    q=l.split('\t'); S1[q[0]]=q[1]
L_=lambda a:re.search(r'// Leaf: (\S+)',open(src(a),errors='replace').read())
R=lambda a:open(src(a),errors='replace').read()
