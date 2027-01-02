# control: the 300 units outside the December list: do their new objects hold strong functions that another unit has too, and did their strong names change against December
import sys,os; exec(open('w/J/dbltab.py').read().split("D=collections.defaultdict(set); no=[]")[0].replace("A=sys.argv[1:]","A=['x']"))
import glob; N={}; 
for u in ROWS:
    k,p=op(u)
    if p:
        for n in strong(p): N.setdefault(n,set()).add(u)
R=open('w/J/hd_sample.txt').read().split(); same=ch=0; dbl=[]; new=[]
for a in R:
    d=S+'/lanes/LK2/lp5/obj/%s.obj'%a; x=set(strong('w/J/hdobj/%s.obj'%a)); y=set(strong(d)) if os.path.exists(d) else None
    if y is None: new.append(a)
    elif x==y: same+=1
    else: ch+=1; print('  strong names changed',a,sorted(x-y)[:2],'was',sorted(y-x)[:2])
    for n in x:
        if len(N[n])>1: dbl.append((a,n,sorted(N[n])))
print(len(R),'sample: same strong names',same,'changed',ch,'without an old object',len(new)); print('double:',dbl)
