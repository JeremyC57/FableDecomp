import sys,os; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); import show,sem; from show import *; from sem import tok
import re
for h,a in [x.split(':') for x in '007f5d20:007f5ae0 007f70d0:007f67c0 007f7340:007f68b0 008e3bb0:008dcb60 009147e0:00914650 0094b490:00947eb0 00959380:00959800 009595c0:00959800'.split()]:
    R=next(r for r in csv.DictReader(open(K7+'used/SCAN.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if (r['home'],r['row'])==(h,a)); n=ah(R['function_RS4']) if R['name_now']=='same' else R['name_now']
    def m(L): 
        t=[x for _,x in tok(L)]; return [t[i:i+3] for i in range(len(t)) if re.match(r'mov r, \[r \+ 0x6c\]',t[i]) and t[i+1].startswith('and')]
    print(h,a,'| Fable',m(side_exe(int(h,16))),'| head',m(side_obj(Ob(L7+'w/used/obj/%s.obj'%a),n)),'| trial',m(side_obj(Ob(L7+'w/used/trialobj/%s.obj'%a),n)))
for q in('obj','trialobj'):
    o=Ob(L7+'w/used/%s/0075e4c0.obj'%q); n=next(x for x in o.fn if x.startswith('??$Transfer@VC3DVector') and x.endswith('ABV1@@Z')); d,R,sc,v=o.code(n); t=[(hex(p),hex(y[1]-v)) for p,y,ty in R if ty==6 and y[0].startswith('$L')]; print(q,len(d),t,[y[0][:60] for p,y,ty in R if ty==20])
