"""plant.py DIR : six faults put into copies of six stored objects (and one into a copy of the link order); the lists must show each of them, and nothing else may be new"""
import sys,subprocess,shutil; B=sys.argv[1:]; sys.argv=['x']; exec(open('w/M/m1.py').read().split("if __name__=='__main__'")[0].replace("A=sys.argv[1:]; ","")); import random,pickle; DR=B[0]; os.makedirs(DR,exist_ok=False); random.seed(3)
D,REF,_,_=pickle.load(open('w/M/h1.def.pkl','rb')); pos={l.strip():i for i,l in enumerate(open(W+'rebuild/oracles/link_order.txt'))}; P=lambda u:pos.get(u,10**9); H=[u for u in UN if '/lp5/' in UN[u]]; random.shuffle(H); use=set(); pl=[]
def hdr(b,sc): return 20+40*(sc-1)
def raw(o,b,f): sc,v,c=o.fn[f]; return struct.unpack_from('<I',b,hdr(b,sc)+20)[0]+v
def const(o,b,f):   # a byte of an 8/32 bit constant or any byte that is no relocation, in the middle of the function
    d,R,_,_=o.code(f); mk={p+i for p,_,_ in R for i in range(4)}; L=[i for i in range(len(d)) if i not in mk]; i=L[len(L)//2]; b[raw(o,b,f)+i]^=1; return 'byte %x of %s'%(i,f[:80])
def put(kind,u,b,t,n): open(DR+'/%s.obj'%u,'wb').write(b); use.add(u); pl.append((kind,u,n,t))
def pick(test):
    for u in H:
        if u in use: continue
        o=Obj(UN[u]); r=test(u,o)
        if r: return u,o,bytearray(open(UN[u],'rb').read()),r
def used(u,o,kind): 
    f0=LEAF.get(u)
    if f0 not in o.fn: return []
    s,_=o.reach([f0]); return [f for f in sorted(o.fn) if f!=f0 and homes(f) and o.kind(f)==kind and o.fn[f][0] in s and compare(o,f,homes(f)[0])[0]=='equal' and len(o.code(f)[0])>12]
u,o,b,f=pick(lambda u,o:next((f for f in used(u,o,'pick-any') if min(P(x[0]) for x in D[f])<P(u)),None)); put('copy, constant, link takes another body',u,b,const(o,b,f),f)
u,o,b,f=pick(lambda u,o:next((f for f in used(u,o,'pick-any') if min((x[0] for x in D[f]),key=P)==u and len(D[f])>1),None)); put('copy, constant, first in the link order',u,b,const(o,b,f),f)
def tg(u,o):
    for f in used(u,o,'pick-any'):
        C=[(p,y) for p,y,t in o.code(f)[1] if t==20 and T.get(ah(y[0]))]
        for p,y in C:
            for i,(n,v,sc,c) in o.sy.items():
                if n!=y[0] and homes(ah(n)) and not set(homes(ah(n)))&set(homes(ah(y[0]))) and n[0]=='?' and n[:3]!='??_': return f,p,i
u,o,b,(f,p,i)=pick(tg); sc,v,c=o.fn[f]; q=hdr(b,sc); rr=struct.unpack_from('<I',b,q+24)[0]; nr=struct.unpack_from('<H',b,q+32)[0]
for j in range(nr):
    if struct.unpack_from('<I',b,rr+10*j)[0]==v+p: struct.pack_into('<I',b,rr+10*j+4,i)
put('copy, call target',u,b,'call at %x of %s to %s'%(p,f[:80],o.sy[i][0][:60]),f)
u,o,b,f=pick(lambda u,o:next(iter(used(u,o,'strong')),None)); put('strong function, constant',u,b,const(o,b,f),f)
tb=lambda o:[(n,v,sc) for n,v,sc,c in o.sy.values() if n.startswith('??_7') and sc>0 and len(T.get(ah(n),()))==1 and (len(o.sec[sc][1])-v)>=16]
u,o,b,(n,v,sc)=pick(lambda u,o:next(iter(tb(o)),None)); q=hdr(b,sc); rr=struct.unpack_from('<I',b,q+24)[0]; nr=struct.unpack_from('<H',b,q+32)[0]; L=[struct.unpack_from('<II',b,rr+10*j)+(j,) for j in range(nr)]; L=[x for x in L if x[0]>=v]; x=L[1]; y=next(z for z in L[2:]+L[:1] if homes(ah(o.sy[z[1]][0])) and homes(ah(o.sy[z[1]][0]))!=homes(ah(o.sy[x[1]][0]))); struct.pack_into('<I',b,rr+10*x[2]+4,y[1]); put('table, slot %d'%((x[0]-v)//4),u,b,'%s for %s'%(o.sy[y[1]][0][:60],o.sy[x[1]][0][:60]),n)
u,o,b,(n,v,sc)=pick(lambda u,o:next(iter(tb(o)),None)); q=hdr(b,sc); z=struct.unpack_from('<I',b,q+16)[0]; nr=struct.unpack_from('<H',b,q+32)[0]; struct.pack_into('<I',b,q+16,z-4); struct.pack_into('<H',b,q+32,nr-1); put('table, last slot gone',u,b,'',n)
# the link order: a used differing copy that stands behind an equal body today goes to the top
C=[l.split('\t') for l in open('w/M/h1.copies.tsv',encoding='latin1') if '\tdiffers\tused\t' in l and '\tpick-any\t' in l]; c=next(c for c in C if c[1] not in use and min((x for x in D[c[9]]),key=lambda x:P(x[0]))[2]=='equal'); open(DR+'/order.txt','w').write(c[1]+'\n'+''.join(l for l in open(W+'rebuild/oracles/link_order.txt') if l.strip()!=c[1])); pl.append(('order: a differing copy placed first',c[1],c[9],''))
open(DR+'/units.tsv','w').write(''.join((l if l.split('\t')[0] not in use else '%s\thave\t%s\n'%(l.split('\t')[0],DR+'/%s.obj'%l.split('\t')[0])) for l in open('w/M/units.tsv'))); open(DR+'/PLANTED.tsv','w',encoding='latin1').write(''.join('\t'.join(x)+'\n' for x in pl)); [print('\t'.join(x)[:260]) for x in pl]
