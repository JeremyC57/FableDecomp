# C_VORBIS_1: each unit, the rows it holds equal, their flags, and who defines each of these functions strongly after the change
import sys,os; sys.argv=['x']; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
U='''c8bb20 c89c10 c89c80 c89cb0 c89d70 c89e80 c8a0a0 c8a1d0 c8a4b0 c8a520 c8a540 c8a8b0 c8ab70 c8ae90 c8b490 c8bee0 c8c8c0 c8c9a0 c8ca90 c8cae0 c8cb20
c8c240 c8c1d0 c8c200
c8b770 c8aaf0
c8bf90 c8bab0 c8c3e0 c8c580
c8d690 c8ccf0 c8cd00 c8cd10 c8cd20 c8cd30 c8cdc0 c8cde0
c8d9d0 c8db10 c8db20
c8f960 c8fa60
c91ab0 c92660
c95a10 c95c60 c95c80
c9beb0 c9bf30
c9c000 c9c400
c9cc60 c9cff0 c9da80
c9dd60 c9e280
ca02b0 ca0620
ca0890 ca1310
ca1e80 ca3420
ca36e0 ca39c0'''
def sel(a):
    b=open(S+'/lanes/LK2/lp5/obj/%s.obj'%a,'rb').read(); ps,nn=struct.unpack_from('<II',b,8); r={}; i=0
    while i<nn:
        q=ps+18*i; v,sc,ty,c,ax=struct.unpack_from('<IhHBB',b,q+8)
        if c==3 and ax and v==0 and sc>0 and sc not in r: r[sc]=b[q+32]
        i+=1+ax
    return r
P={x[-12:-4]:x for x in open('w/J/cpps.txt').read().split()}; K=C(); tot=0; rows=[]
for l in U.split('\n'):
    R=['00'+x for x in l.split()]; u=R[0]; o=Ob(S+'/lanes/LK2/lp5/obj/%s.obj'%u); print('UNIT',u,P.get(u,'?').split('/')[-1],'flags',flags(u),K[u].get('Compiler',''),'functions',len(o.fn))
    for a in R:
        if a not in P: print('   ',a,'NO FILE'); continue
        t=open(W+P[a],encoding='latin1').read(); th=re.search(r'#include "\.\./src/compiled/[^"]*_(\w{8})\.cpp"',t)
        f=[x for x in o.fn if a in T.get(x,())]; v=[compare(o,x,a)[0] for x in f]; fl=flags(a)
        ok='equal' in v and fl==flags(u) and not th
        bad='' if ok else ' <<< '+' '.join(filter(None,('' if 'equal' in v else 'not equal: %s'%v,'' if fl==flags(u) else 'flags %s'%fl,'thin of '+th[1] if th else '')))
        if a!=u: rows.append((a,u,ok)); 
        print('   ',a,LEAF.get(a,'?')[:44],'bytes',len(t),bad)
    # functions of the unit still strong in other rows that stay
print(len(rows),'rows',sum(x[2] for x in rows),'usable'); open('w/J/VLIST.tsv','w').write(''.join('%s\t%s\t%s\n'%x for x in rows))
