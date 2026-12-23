# post6.py KDIR OUT KIT: after respell_batch build and handown.py: tests of the hand-staged rows, their table lines, the side tables
import sys,os,json,hashlib,re,glob,subprocess,collections
K,out,kit=sys.argv[1:4]; sha=lambda b: hashlib.sha1(b).hexdigest()
def rd(p): return [l.rstrip('\n').split('\t') for l in open(p,encoding='utf-8',errors='replace') if l.strip()] if os.path.exists(p) else []
own=rd(K+'/HANDOWN.in'); hrows={q[0] for q in own}
F=open(out+'/FILES.tsv','a')
for a in sorted(hrows):
    for t in glob.glob(K+'/src/%s_test.cpp'%a):
        p=glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]; hb=subprocess.run(['git','show','HEAD:'+p],capture_output=True).stdout; d=open(t,'rb').read()
        if d==hb: continue
        dst=out+'/stage/'+p; os.makedirs(os.path.dirname(dst),exist_ok=True); open(dst,'wb').write(d)
        F.write('\t'.join([p,sha(d),str(d.count(b'\n')+(0 if d.endswith(b'\n') else 1)),'stage/'+p,'replace',sha(hb)])+'\n'); print('test staged',p)
for f in (open(K+'/newfiles.txt').read().split() if os.path.exists(K+'/newfiles.txt') else []):
    d=open(K+'/new/'+f,'rb').read(); dst=out+'/stage/'+f; os.makedirs(os.path.dirname(dst),exist_ok=True); open(dst,'wb').write(d)
    F.write('\t'.join([f,sha(d),str(d.count(b'\n')+(0 if d.endswith(b'\n') else 1)),'stage/'+f,'new',''])+'\n'); print('new file staged',f)
F.close()
P=json.load(open(K+'/_work/head_pairs.json'))['pairs']; B=collections.defaultdict(set)
for r,v in P.items():
    if isinstance(v,list):
        for s,t in v: B[(s,t)].add(r)
tab={(q[0],q[1]):q[2] for q in rd('rebuild/oracles/reloc_bindings.tsv')[1:]}
gone=collections.defaultdict(set)   # (old name, target) -> rows of the kit that give it up
for q in rd(K+'/HAND.tsv')[1:]:
    if len(q)>3 and len(q[3])==8: gone[(q[1],q[3])].add(q[0])
adds=[]
for q in own:
    if len(q)>5 and len(q[5])==8: gone[(q[3],q[5])].add(q[0]); adds.append((q[4],q[5],q[0]))
    if q[1]!=q[2]: gone[(q[1],q[0])].add(q[0]); adds.append((q[2],q[0],q[0]))
T=rd(out+'/TABLE_CHANGES.tsv')[1:]; have={tuple(q[:3]) for q in T}; new=[]; LFT=[]
for (s,t),rows in sorted(gone.items()):
    if (s,t) not in tab or ('delete',s,t) in have: continue
    fun={r for r in B[(s,t)] if r.startswith('0121') or r.startswith('0122')}; rem=B[(s,t)]-rows-{t}
    keep=set()
    for r in rem:   # a row that only includes a source of the kit follows it
        f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%r); x=open(f[0]).read() if f else ''; m=re.search(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',x)
        if not(m and m[1] in rows): keep.add(r)
    if keep: LFT.append((s,t,sorted(keep))); continue
    if any(q[1]==s and q[2]==t for q in T): T=[q for q in T if not(q[1]==s and q[2]==t)]
    new.append(['delete',s,t,tab[(s,t)],'%s: every row that used this name is respelt (%s)'%(kit,','.join(sorted(rows)))])
for p,t,r in adds:
    if p.startswith('_$E') : continue
    if (p,t) not in tab and ('add',p,t) not in have and not any(n[:3]==['add',p,t] for n in new): new.append(['add',p,t,r,'%s: bound by %s'%(kit,r)])
T+=new+[q for q in rd(K+'/TABLE_ADD.tsv') if tuple(q[:3]) not in {tuple(x[:3]) for x in T+new}]
fu={q[0]:q for q in rd(K+'/FUNCLETS.in')}   # unwind rows: the self is the parent's name (the builder has no census self for them)
T=[q for q in T if not(q[0]=='add' and q[2] in fu)]
if fu:
    def edit(f,g):
        p=out+'/'+f; l=open(p).read().splitlines() if os.path.exists(p) else []; open(p,'w').write(''.join(x+'\n' for x in g(l)))
    edit('OWNERS.tsv',lambda l:[x.split('\t')[0]+'\t'+fu[x.split('\t')[0]][2] if x.split('\t')[0] in fu else x for x in l])
    edit('SELF_SYMBOLS.tsv',lambda l:[x for x in l if x.split('\t')[0] not in fu]+['%s\t%s\tRELOCATION_MATCH\tUnwind@%s'%(a,q[2],a) for a,q in sorted(fu.items()) if q[1]!=q[2]])
    edit('RENAMED.tsv',lambda l:[x for x in l if x.split('\t')[-1] not in fu]); print('unwind rows',sorted(fu))
open(out+'/TABLE_CHANGES.tsv','w').write('action\tsymbol\ttarget\twitness\tnote\n'+''.join('\t'.join(q)+'\n' for q in T)); print(len(new),'table lines by hand'); [print('  KEPT',x) for x in LFT]
for f,h in (('DESCRIPTIVE','action\taddress\tsymbol\tbasis\tnote'),('NOHOME_BOOK','symbol\tshape\tsource\tnote'),('SELF_MULTI_OK','symbol\taddress\treason'),('VT_ACCEPT','address\tverdict'),('RESIDUAL_OK','symbol\treason'),('CATALOG_EDITS','address\tfield\told\tnew')):
    s=K+'/%s.in'%f
    if os.path.exists(s):
        d=out+'/%s.tsv'%f
        if not os.path.exists(d) or not os.path.getsize(d): open(d,'w').write(h+'\n')
        open(d,'a').write(open(s).read()); print(f,len(rd(s)))
m=rd(K+'/MOVES_ADD.tsv')   # tracker moves read from a pre-check and checked by hand
if m:
    p=out+'/EXPECTED_MOVES.tsv'; have={x[0] for x in m}; l=[x for x in open(p).read().splitlines() if x.split('\t')[0] not in have]; open(p,'w').write('\n'.join(l+['\t'.join(x[:3]) for x in m])+'\n'); print('moves by hand',len(m))
os_=[]
for a in sorted(hrows):
    m=re.search(r'#include "\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"',open(K+'/src/%s.cpp'%a).read())
    if m: os_.append((a,m[1]))
if os_: open(out+'/OPTION_S.tsv','a').write(''.join('%s\t%s\n'%x for x in os_)); print('option s',os_)
