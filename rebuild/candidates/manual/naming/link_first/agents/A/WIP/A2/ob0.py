"""ob0.py [-n MAX] ROW... : where is a landed function inline in Fable.exe, shown with the compiler. A place counts (INLINE) when
 1. the landed row at the place does not call the home, in its normal object and in Fable.exe (the row is byte-equal to retail), and
 2. the same source compiled with inlining switched off (/Ob0) reaches the home from its own function, by a path whose steps the normal own function does not call either.
So its source uses the home and the matching code holds it inline. Candidates: the rows that hold a differing copy (COPIES_CAUSES), at most MAX per home (default 5). Control: CALLED = the normal own function calls the home."""
import sys,os,subprocess,collections,csv
sys.path.insert(0,os.environ['KEEP']);import prove2 as P
import census_pairs as CP
sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit');import inline_places as I
DC=P.DC;N=P.N;L=os.environ['L'];W=os.environ['W'];LT=W+'/tools/decomp_pipeline/linux_lane/lane_tools';O=L+'/ob0';os.makedirs(O,exist_ok=True)
a_=sys.argv[1:];MX=5
if a_[0]=='-n': MX=int(a_[1]);a_=a_[2:]
ent=CP.catalog(W);e=I.Exe(os.environ['S']+'/dl/game/Fable The Lost Chapters/Fable.exe',I.rows())
cp=collections.defaultdict(list)
for r in csv.DictReader(open(os.environ['S']+'/research/RS4/COPIES_CAUSES.tsv'),delimiter='\t',quoting=3): cp[r['retail_address']].append((r['used_in_the_object']!='no',r['row_with_the_copy']))
def cc(a,ob0):
    o='%s/%s%s.obj'%(O,a,'.0' if ob0 else '')
    if not os.path.exists(o):
        fl=[f for f in ent[a].get('CompilerFlags','').split() if f not in('/O2','/Oy','/W3')]+(['/Ob0'] if ob0 else [])
        subprocess.run(['timeout','300','nice','-n','10','python3','-I',LT+'/c32x/fx/cc.py','rebuild/src/compiled/'+ent[a]['Source'],o]+fl,capture_output=True)
    return o if os.path.exists(o) else None
def graph(o):
    s,y=DC.read(o);g=collections.defaultdict(set)
    for i,sc in enumerate(s):
        if sc['name'].startswith('.debug') or not sc['ch']&0x20: continue
        own=sorted((z['value'],N(z['name'])) for z in y.values() if z['sec']==i+1 and z['cls'] in(2,3) and z['name'][:1]=='?')
        for q,x,t in sc['rel']:
            c=[n for v,n in own if v<=q]
            if c: g[c[-1]].add(N(y[x]['name']))
    return g
def path(g,s,h,ban):
    pr={s:None};Q=[s]
    for u in Q:
        for v in sorted(g.get(u,())):
            if v in pr or v in ban: continue
            pr[v]=u
            if v==h:
                p=[v]
                while pr[p[-1]]: p.append(pr[p[-1]])
                return p[::-1]
            Q.append(v)
extra=[r for r in a_]
S_=P.selfs(a_)
for h in a_:
    H=N(S_[h]);out=[];cd=[r for u,r in sorted(set(cp[h]))][:60];n=0
    for r in cd:
        if n>=MX: break
        if r not in ent or r not in S_: continue
        o,o0=cc(r,0),cc(r,1); n+=1
        if not(o and o0): out.append(r+':no object'); continue
        me=N(S_[r]);g=graph(o);called=g.get(me,set())
        if H in called or int(h,16) in e.refs(int(r,16))[0]: out.append(r+':CALLED'); continue
        p=path(graph(o0),me,H,called); out.append(r+(':INLINE'+('' if len(p)==2 else ' via '+' > '.join(x[1:40] for x in p[1:-1])) if p else ':not reached'))
    print(h,H[:60],len(cp[h]),' | '.join(out),sep='\t',flush=True)
