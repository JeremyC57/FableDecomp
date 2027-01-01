"""gone.py : for the pairs "gone": functions of the object that the own function reaches and that have no address, beside those of ... -> GONE_CHECK.tsv"""
import sys,os,csv,collections,re; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
RR=[r for r in csv.DictReader(open(K7+'used/SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['state']=='gone']; by=collections.defaultdict(list); [by[r['row']].append(r) for r in RR]; out=[]; noown=[]
for a,rs in sorted(by.items()):
    o=Ob(OD+'/%s.obj'%a); own=LEAF.get(a)
    if own not in o.fn: own=next((x for x,(k,v,c) in o.fn.items() if c==2 and len(o.code(x)[0])>=5 and compare(o,x,a)[0]!='differs'),None)
    if own not in o.fn: noown.append(a); continue
    s=o.reach(own); hl=sorted({f for f,(k,v,c) in o.fn.items() if k in s and not T.get(f) and f!=own}); ext=sorted({n for k in s for p,i,t in o.sec[k][2] for n,v,sc,c in [o.sy[i]] if sc<=0 and not T.get(ah(n)) and ah(n) not in o.fn and not n.startswith(('__','??_C','.'))})
    for r in rs: out.append((r['home'],a,r['function_RS4'],' '.join(hl),' '.join(ext)))
open(K7+'used/GONE_CHECK.tsv','w').write('home\trow\tfunction\treached_without_address\tundefined_without_address\n'+''.join('\t'.join(x)+'\n' for x in out)); print(len(RR),'pairs',len(by),'rows; no own',noown)
c=[x for x in out if x[3] or x[4]]; print('pairs in rows with such names',len(c),'rows',len({x[1] for x in c}))
# candidates: a name sharing the leading identifier of the function, or undefined
key=lambda n:set(re.findall(r'[A-Za-z_]{5,}',n))-{'allocator','vector','YAXPAX'}
for h,a,f,x,y in c:
    k=key(f); z=[n for n in x.split()+['!!'+n for n in y.split()] if len(k&key(n))>=2 or n.startswith('!!')]
    if z: print(h,a,f[:70],'|',' '.join(n[:80] for n in z[:5]))
