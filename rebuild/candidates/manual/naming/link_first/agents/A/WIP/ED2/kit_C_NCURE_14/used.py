"""used.py OBJDIR(new.obj/head.obj) KITDIR OUT.tsv : copies whose bytes or targets differ from their home (lostcopies.allc), new object against HEAD's, with who uses them in the object: own function, a class table, nobody."""
import os,sys,re,subprocess,collections,glob
O,K,out=sys.argv[1:4]; sys.argv[1:]=[]; sys.path.insert(0,os.environ['KEEP']); import lostcopies as LC
leaf={}
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.split('\t'); leaf[q[0]]=q[1]
new=dict(leaf)
for l in open(K+'/SELF_SYMBOLS.tsv'):
    q=l.split('\t'); new[q[0]]=q[1]
A=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
OK=lambda v: v=='SAME' or all(re.match(r'\+[0-9a-f]+ \$L\d+, retail',x.strip()) for x in v.split(' ; '))   # only the labels of its own jump table have no address
def graph(o):
    t=subprocess.run(['llvm-objdump','-t','-r',o],capture_output=True,text=True).stdout; sec={}; names=collections.defaultdict(list); rel=collections.defaultdict(set); idx=[]
    cur=None
    t2=subprocess.run(['llvm-readobj','--symbols','--relocations','--sections',o],capture_output=True,text=True).stdout
    # relocations by section number
    for m in re.finditer(r'Section \((\d+)\) \S+ \{(.*?)\n  \}',t2,re.S):
        for r in re.finditer(r'0x[0-9A-F]+ \S+ (\S+) \(\d+\)',m[2]): rel[int(m[1])].add(r[1])
    for m in re.finditer(r'Symbol \{\s+Name: (\S*)\s+Value: \S+\s+Section: \S+ \((-?\d+)\)',t2):
        if int(m[2])>0: sec[m[1]]=int(m[2]); names[int(m[2])].append(m[1])
    return sec,names,rel
def reach(g,start):
    sec,names,rel=g; seen=set(); st=[sec[x] for x in start if x in sec]
    while st:
        s=st.pop()
        if s in seen: continue
        seen.add(s); st+=[sec[y] for r in rel[s] for y in (r,r.replace('??_E','??_G',1)) if y in sec][:9999]
    return seen
WH=RN=RH=0; rows=sorted(os.path.basename(f)[:8] for f in glob.glob(O+'/*.new.obj')); res=[]
for a in rows:
    n,h=LC.allc(O+'/%s.new.obj'%a),LC.allc(O+'/%s.head.obj'%a)
    bad=[s for s in n if not OK(n[s][1])]
    WH+=sum(not OK(v[1]) for v in h.values()); RH+=sum(OK(v[1]) for v in h.values()); RN+=len(n)-len(bad)
    if not bad: continue
    g=graph(O+'/%s.new.obj'%a); lf=[x for x in g[0] if A(x)==A(new.get(a,''))]; r1=reach(g,lf); r2=reach(g,[x for x in g[0] if x.startswith('??_7')])
    for s in sorted(bad): res.append((a,'%08x'%n[s][0],s,'own function' if g[0].get(s) in r1 else 'class table' if g[0].get(s) in r2 else 'nobody','as at HEAD' if s in h and not OK(h[s][1]) else 'NEW'))
open(out,'w').write('row\thome\tsymbol\tused by\tat HEAD\n'+''.join('\t'.join(x)+'\n' for x in res)); c=collections.Counter((x[3],x[4]) for x in res); print(dict(c),'wrong at HEAD',WH,'right now',RN,'right at HEAD',RH); print(len({x[0] for x in res if x[3]!='nobody'}),'rows with a used one')
