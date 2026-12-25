exec(open('SDIR/lanes/CB3/d1/leaf.py').read().split("V=S+'/lanes")[0])
import collections
O=S+'/lanes/CB3/b/C_SCRIPTSLOTS_1/_work/obj/'; I=S+'/lanes/CB3/in/C_SCRIPTSLOTS_1/'
def sec(f):
    sy,SC=load(f); d={}
    for y in filter(None,sy):
        if y[2]>0 and y[3]==2 and not y[0].startswith(('.debug','??_C@','__real')): c=SC[y[2]]; d[y[0]]=(bytes(c[0]),tuple((a,n) for a,n,t in c[1]))
    return d
ch,came,gone=(collections.defaultdict(set) for _ in range(3))
for r in open(I+'rows.txt').read().split():
    h,n=sec(O+r+'.head.obj'),sec(O+r+'.new.obj')
    for k in h.keys()|n.keys():
        if k not in h: came[k].add(r)
        elif k not in n: gone[k].add(r)
        elif h[k]!=n[k]: ch[k].add(r)
for t,d in(('changed',ch),('came',came),('went',gone)):
    print(t,len(d),collections.Counter('table' if k.startswith('??_7') else '??_G' if k.startswith(('??_G','??_E')) else 'ctor/dtor' if k.startswith(('??0','??1')) else 'fn' for k in d))
print('changed not table:',[ (k[:90],len(v)) for k,v in ch.items() if not k.startswith('??_7')][:60])
