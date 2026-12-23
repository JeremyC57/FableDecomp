"""prove_header.py <header, e.g. engine/CSpawnedFuncBase.h> <folder with the changed header at that path> <out.tsv>: compiles every row that includes the header, directly or
through other headers, against the changed one, and compares every function of the object with the present object: own function, copies that equal their landed row now,
copies that differed less before. PASS = compiles, own function equal, nothing changed except copies that equal their landed row now, no open name without a landed row."""
import sys,re,os,glob,collections as C; import batch as B
h,ov,out=sys.argv[1:4]; I=B.tc.SN+'/rebuild/include/'; B.OVERLAY.append(os.path.abspath(ov))
inc=re.compile(r'^\s*#\s*include\s*[<"]([^">]+)[">]',re.M); users=C.defaultdict(set)
for p in glob.glob(I+'**/*',recursive=True):
    if os.path.isfile(p):
        for x in inc.findall(open(p,errors='replace').read()):
            for q in(x,os.path.normpath(os.path.join(os.path.dirname(os.path.relpath(p,I)),x))): users[q].add(os.path.relpath(p,I))
H_={h}; todo=[h]
while todo:
    for y in users[todo.pop()]:
        if y not in H_: H_.add(y); todo.append(y)
def uses(a):
    t=B.tc.text(a); return any(x in H_ for x in inc.findall(t))
mark=os.environ.get('MARK')                       # only rows whose preprocessed or raw text names this
rows=sorted(a for a in B.tc.src if B.tc.fl.get(a,['','row'])[1]=='row' and uses(a)); print(len(H_),'headers,',len(rows),'rows')
O=B.compile_all({a:(a,B.tc.text(a)) for a in rows},lambda s:None); n=C.Counter(); f=open(out,'w'); f.write('row\tverdict\tcompiled\town_function\tcopies_that_equal_their_row_now\tremark\n')
for a in rows:
    o=O[a]
    if not os.path.exists(o): f.write('%s\tFAIL\tno\t\t\t%s\n'%(a,o)); n['no compile']+=1; continue
    r=B.tc.cmpobj(B.K.D+a+'.obj',o); F=B.tc.funcs(o); own=[x for x in B.OWN[a] if r.get(x)!='equal']; good=[k for k,v in r.items() if v in('other bytes','other names') and B.same_home(k,F)]
    ob=B.K.Ob(o); und={q[0].decode('latin1') for q in ob.N.values() if q[1]==0 and q[3]==2}
    lost=[k for k,v in r.items() if v=='gone' and k in und and k not in B.LANDED]; ch=[k for k,v in r.items() if v in('other bytes','other names','new') and k not in good and k not in own]
    v='FAIL' if own or lost else 'CHECK' if ch else 'PASS' if good or 'gone' in r.values() else 'UNCHANGED'
    n[v]+=1; n['copies equal now']+=len(good); f.write('\t'.join((a,v,'yes','changed' if own else 'equal',str(len(good)),' '.join(['open: '+x[:60] for x in lost[:2]]+['changed: '+x[:60] for x in ch[:3]])))+'\n')
print(n)
