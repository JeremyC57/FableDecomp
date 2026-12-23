"""res3b.py KDIR : gate step 3b before a build. Every HAND.tsv old name (old != new) with a table line at HEAD old -> target, or that is a row's own name: landed sources and tests outside the kit
that spell its Class::member (the gate's pattern; one pass over the tree), and landed objects outside the kit that refer to it (orphan cache)."""
import os,re,subprocess,sys,collections
S='LANEROOT/'; K=sys.argv[1]; W=os.environ['W']; NA=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
A=set(f[:8] for f in os.listdir(K+'/thin')); tab=collections.defaultdict(set)
for l in open(W+'/rebuild/oracles/reloc_bindings.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: tab[NA(q[0])].add(q[1].lower())
T={}
for l in open(K+'/HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)>3 and q[1]!=q[2] and q[1] and (q[0]==q[3] or q[3].lower() in tab[NA(q[1])]): T[q[1]]=(q[3],q[0]==q[3])
def pat(old):
    dm=(subprocess.run(['llvm-undname',old],capture_output=True,text=True).stdout.strip().splitlines() or [old])[-1]
    m=re.search(r'(\w+)::(~?\w+)\(',dm) or re.search(r'(\w+)::(\w+)$',dm); return (m[1]+'::'+m[2]) if m else old
P={o:pat(o) for o in T}; f=K+'/res3b.pats'; open(f,'w').write('\n'.join(sorted(set(P.values())))+'\n'); H=collections.defaultdict(set)
for l in subprocess.run(['git','-C',W,'grep','-oFf',os.path.abspath(f),'HEAD','--','rebuild/src/compiled','rebuild/tests'],capture_output=True,text=True,errors='replace').stdout.split('\n'):
    m=re.match(r'HEAD:([^:]*):(.*)',l)
    if m: H[m[2]].add(m[1])
U=collections.defaultdict(set); new={}
for e in os.scandir(S+'orphan_cache'):
    if e.name.endswith('.tsv'):
        a=e.name[:8]; t=e.stat().st_mtime
        if a not in new or t>new[a][0]: new[a]=(t,e.path)
want={NA(o) for o in T}
for a,(t,p) in new.items():
    if a in A: continue
    for l in open(p,encoding='utf-8',errors='replace'):
        c,_,s=l.rstrip('\n').partition('\t')
        if NA(s) in want: U[NA(s)].add(a+c)
n=0
for o,(t,own) in sorted(T.items()):
    p=P[o]; h=[]
    for x in H.get(p,()):
        a=re.search(r'([0-9a-f]{8})(_test)?\.cpp$',x)
        if a and a[1] in A: continue
        if re.search(r'\b%s\b'%re.escape(p),open(W+'/'+x,encoding='utf-8',errors='replace').read()) or p==o: h.append(a[0] if a else x)
    u=U.get(NA(o),())
    if h or u: n+=1; print('LOOK',t,'own' if own else 'binding',o[:130],'| pattern',p[:60],'| text',sorted(h)[:8],'| objects',sorted(u)[:8])
print('res3b:',len(T),'names,',n,'to look at')
