"""places.py ROW... : for each home, the rows of Fable.exe where it may be inline: they hold every reference of the home and do not call it (coordinator/kit/inline_places.py, same reading). Marks * the rows whose landed
object at the census holds or calls a copy of the home's name. Prints verdict counts and the FOUND places; nothing FOUND = say so."""
import os,sys
os.chdir(os.environ['W']);sys.path[:0]=['tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit',os.environ['KEEP']]
import inline_places as I, csv, collections
e=I.Exe(os.environ['S']+'/dl/game/Fable The Lost Chapters/Fable.exe',I.rows());e.tally()
cp=collections.defaultdict(set)
for r in csv.DictReader(open(os.environ['S']+'/research/RS4/COPIES_CAUSES.tsv'),delimiter='\t',quoting=3): cp[r['retail_address']].add(int(r['row_with_the_copy'],16))
T=[a for a in e.starts if e.t0<=a<e.t0+len(e.t)]
for h in sys.argv[1:]:
    H=int(h,16);f,g=e.refs(H);callers=sum(H in e.refs(a)[0] for a in T);rare=[x for x in f|g if e.count[x]<=I.RARE];o=[]
    if rare:
        x0=min(rare,key=lambda x:e.count[x])
        for a in T:
            if a==H: continue
            F,G=e.refs(a)
            if H in F: continue
            if x0 not in F|G and x0 not in e.set: continue
            v,w=I.judge(e,H,a)
            if v=='FOUND': o.append('%08x%s'%(a,'*' if a in cp[h] else ''))
    print(h,'size %d'%len(e.body(H)),'callers %d'%callers,'rare %s'%['%08x:%d'%(x,e.count[x]) for x in sorted(rare)][:4],'FOUND %d: %s'%(len(o),' '.join(sorted(o,key=lambda s:'*' not in s)[:12])),sep='\t',flush=True)
