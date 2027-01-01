"""lay.py [drop ROW..]: puts the kit texts into the worktree $W on its present head (line endings of the head's file kept; headers that the head changed are joined)."""
import os,sys,re,subprocess,glob
S=os.environ['S']; W=S+'/wt_gen'; os.chdir(W); D=W+'/rebuild/candidates/manual/naming/link_first/agents/C/state/WINDDOWN_2026-12-31/C_NCURE_14'; B='355139f4fb'
OV=S+'/lanes/ED7/nc/ov'   # my own changed texts: e/ et/ inc/ win over C's
N=S+'/lanes/ED7/nc'
def put(p,t):
    h=open(p,'rb').read(); t=t.replace(b'\r\n',b'\n')
    if h.count(b'\r\n')>h.count(b'\n')//2: t=t.replace(b'\n',b'\r\n')
    if h!=t: open(p,'wb').write(t); return 1
    return 0
drop=set(sys.argv[1:]); n=m=0
src={};tst={}
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",ps,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",blk))
    if 'Address' in kv:
        a=kv['Address'].lower(); src[a]=['rebuild/src/compiled/'+kv['Source']]; tst[a]=['rebuild/tests/'+kv.get('TestSource','-')]
for a in open(D+'/in.txt').read().split():
    if a in drop: continue
    for d,ix in(('e',src),('et',tst)):
        q=[p for p in(OV+'/%s/%s.cpp'%(d,a),D+'/%s/%s.cpp'%(d,a)) if os.path.exists(p)]
        if not q: continue
        assert len(ix[a])==1,(a,ix[a]); n+=put(ix[a][0],open(q[0],'rb').read())
sh=lambda r,f: subprocess.run(['git','show',r+':'+f],capture_output=True).stdout.replace(b'\r\n',b'\n')
for r,_,fs in os.walk(D+'/inc'):
    for f in fs:
        rel=os.path.join(r,f).split('/inc/')[1]; p='rebuild/include/'+rel; k=open(os.path.join(r,f),'rb').read().replace(b'\r\n',b'\n')
        o=OV+'/inc/'+rel
        if os.path.exists(o): k=open(o,'rb').read()
        elif sh(B,p)!=sh('HEAD',p):
            for nm,t in(('k',k),('b',sh(B,p)),('h',sh('HEAD',p))): open(N+'/m_'+nm,'wb').write(t)
            g=subprocess.run(['git','merge-file','-p','-L','kit','-L','base','-L','head',N+'/m_k',N+'/m_b',N+'/m_h'],capture_output=True); print('joined',rel,'conflicts',g.returncode); k=g.stdout
        m+=put(p,k)
print(n,'row files',m,'headers')
