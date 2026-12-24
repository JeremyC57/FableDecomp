"""neqnew.py KIT...: early look before a build: q/ROW.n.obj against q/ROW.h.obj with pk_all.py; prints each pick-any copy that is NEQ in the new object and not in HEAD's (the builder would leave the row out)"""
import sys,os,subprocess
L=os.environ['L']; os.chdir('/tmp/claude-0/s/912842151751/scratchpad/wt_cb4_t'); PK=os.environ['LT']+'/pk_all/pk_all.py'
self={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t'); self.setdefault(c[0],c[1])
def pk(a,w,leaf):
    o=f'{L}/q/{a}.{w}.obj'
    if not os.path.exists(o): return None
    r=subprocess.run(['nice','python3','-I','-B',PK,o,a,'--leaf='+leaf,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables','--class-tables'],capture_output=True,text=True)
    if not r.stdout.strip(): return 'FAIL '+r.stderr.strip()[-160:]
    return [l.split('\t') for l in r.stdout.splitlines() if not l.startswith('#')]
for K in sys.argv[1:]:
    I=f'{L}/in/{K}/'; nm={}
    for l in open(I+'names.txt'):
        c=l.strip().split('=',1)
        if len(c)>1: nm.setdefault(c[0],c[1])
    n=miss=0
    for a in open(I+'rows.txt').read().split():
        N=pk(a,'n',nm.get(a) or self.get(a,'')); 
        if N is None: miss+=1; continue
        if isinstance(N,str): print(K,a,N); continue
        n+=1
        bad=[x for x in N if any('NEQ' in y for y in x)]
        if not bad: continue
        H=pk(a,'h',self.get(a,'')); hb=set() if not isinstance(H,list) else {'\t'.join(x) for x in H if any('NEQ' in y for y in x)}
        hs={s for x in hb for s in x.split('\t') if s.startswith('?')}
        for x in bad:
            s=[y for y in x if y.startswith('?')]
            print(K,a,'NEW-NEQ' if not (set(s)&hs) else 'as HEAD',' '.join(x)[:260])
    print('##',K,'rows',n,'no object',miss,flush=True)
