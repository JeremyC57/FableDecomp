# tpiwit.py : R11d TPI anchor test for the t3 / sibling rows. Uses shiftcount's rows (exec) for per-slot deltas.
import csv, re, collections
exec(open('shiftcount.py').read().split('byc=collections')[0])
r11b=set(l.split('\t')[0] for l in open(S+'/p4a/r11b1/cfg/rows.tsv'))|{'00759900'}
bycls=collections.defaultdict(list)
for r in rows: bycls[r[0]].append(r)
sc={r['a']:r for r in csv.DictReader(open('SLOT_COUNT.tsv'),delimiter='\t')}
fl={t.split('\t')[0]:t.rstrip('\n').split('\t') for t in open('pass_flags.tsv')}
out=open('TPI_WIT.tsv','w'); C=collections.Counter()
for a,r in sc.items():
    if r['verdict'] not in ('t3','PASS'): continue
    kind='t3' if r['verdict']=='t3' else fl.get(a,['','','?'])[2]
    if kind not in ('t3','sibling','derived'): continue
    cls=r['cls']; N=int(r['slot']); meth=re.match(r'^\?([^@]+)@',r['hint']).group(1)
    e=tslots(E,cls,meth); w=tslots(F,cls,meth)
    own = N in e and N in w
    rs=[x for x in bycls.get(cls,[]) if x[2]!=a and x[2] not in r11b]
    wit=[x for x in rs if x[1]>=N and x[4]==0]
    bad=[x for x in rs if x[1]<=N and x[4] not in (0,None)]
    v='TPI_ANCHOR' if own and wit and not bad else ('no_own_slot' if not own else ('no_witness' if not wit else 'shifted_below'))
    C[(kind,v)]+=1
    ws=max(wit,key=lambda x:x[1]) if wit else None
    out.write('\t'.join([a,kind,cls,str(N),meth,'R:%s F:%s'%(sorted(e),sorted(w)),v,('%s@%d %s'%(ws[2],ws[1],ws[3][:70])) if ws else '', ';'.join('%s@%d(+%s)'%(x[2],x[1],x[4]) for x in bad[:3])])+'\n')
for k,v in sorted(C.items()): print(v,k)
