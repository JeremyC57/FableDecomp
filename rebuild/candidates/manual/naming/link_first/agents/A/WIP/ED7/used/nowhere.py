"""callees of every remaining copy that have no address: {own} defined in the same object, {NOWHERE} undefined and without an address in any table"""
import sys,os,csv; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); import show; from show import *
RR=[r for r in csv.DictReader(open(K7+'used/SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['state'] not in('equal','gone')]
for r in sorted(RR,key=lambda r:(r['home'],r['row'])):
    o=Ob(L7+'w/used/obj/%s.obj'%r['row']); n=ah(r['function_RS4']) if r['name_now']=='same' else r['name_now']; d,R,sc,v=o.code(n)
    own=sorted({y[0] for p,y,t in R if not T.get(ah(y[0])) and y[0] in o.def_ and ah(y[0]) in o.fn}); no=sorted({y[0] for p,y,t in R if not T.get(ah(y[0])) and y[0] not in o.def_ and not y[0].startswith(('__real','??_C','$','__fltused'))})
    if no or own: print(r['home'],r['row'],r['used_now'][:6],'| NOWHERE:',' '.join(x[:110] for x in no),'| own:',' '.join(x[:90] for x in own))
