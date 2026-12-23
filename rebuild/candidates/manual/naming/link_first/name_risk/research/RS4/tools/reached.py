"""reached.py: which function names can landed code reach at all (all rows are roots, start-up pointers too; a name goes to its landed row, else to the first
object that defines it)? work/reached.pkl: {name: [first user object, second...]} (up to 5 users; user = object whose reached section refers to it from another section)."""
import os,sys,pickle,collections as C
S=os.environ['S'];H=S+'/research/RS4/'; sys.path.insert(0,H+'tools'); import copies2 as K
obs=sorted(x[:-4] for x in os.listdir(K.D) if x.endswith('.obj'))
need,home,self_,par=K.load()
edges={}; defs={}; roots=[]
own=C.defaultdict(set)
for l in open(S+'/lanes/LK2/lp4/self.tsv',errors='replace'):
    a,n=l.rstrip('\n').split('\t')[:2]; own[n].add(a)
for ob in obs:
    o=K.Ob(K.D+ob+'.obj'); 
    for m,(sc,v) in o.ext.items():
        defs.setdefault(m,(ob,sc))
    for k in range(1,len(o.sec)+1):
        nm=o.sec[k-1][0]
        if nm[:6] in(b'.debug',b'.drect'): continue
        e=set(('s',x) for x in o.assoc.get(k,()))
        for a,si,ty in o.rel(k):
            q=o.N[si]
            if q[3] in(3,6) or (q[1]>0 and q[3]!=2): e.add(('s',q[1]))
            else: e.add(('n',q[0]))
        if e: edges[(ob,k)]=e
        if nm[:4]==b'.CRT': roots.append((ob,k))
    for r in self_.get(ob,()):
        r=r.encode('latin1')
        if r in o.ext: roots.append((ob,o.ext[r][0]))
        else: 
            if r.startswith(b'_$') or True: roots+= [(ob,k) for k in range(1,len(o.sec)+1) if o.sec[k-1][0][:7]==b'.text$y'] 
pickle.dump({k.decode('latin1'):v[0] for k,v in defs.items()},open(H+'work/defs.pkl','wb'))
seen=set(); use=C.defaultdict(list); todo=list(dict.fromkeys(roots)); seen.update(todo)
homeb={n.encode('latin1'):h for n,h in home.items()}
hsec={}
def go(n):
    if n in homeb:
        h=homeb[n]
        if (n) not in hsec: hsec[n]=K.Ob(K.D+h+'.obj').ext.get(n,(0,0))[0] if os.path.exists(K.D+h+'.obj') else 0
        return (h,hsec[n])
    return defs.get(n)
while todo:
    ob,k=todo.pop()
    for t,x in edges.get((ob,k),()):
        if t=='s': y=(ob,x)
        else:
            u=use[x]
            if len(u)<5 and ob not in u: u.append(ob)
            y=go(x)
        if y and y not in seen: seen.add(y); todo.append(y)
pickle.dump({k.decode('latin1'):v for k,v in use.items()},open(H+'work/reached.pkl','wb'))
R,fl=pickle.load(open(H+'work/copy.pkl','rb')); X=[r for r in R if r[3]!='equal']
U={k.decode('latin1') for k in use}
print('roots',len(roots),'reached sections',len(seen),'names used',len(U))
print('functions with a differing copy:',len({r[0] for r in X}),'whose name reached code uses:',len({r[0] for r in X}&U))
print('copies',len(X),'of names nobody uses:',sum(r[0] not in U for r in X))
print('copy object before the row (address order)',sum(r[2]<r[1] for r in X),'of used names',sum(r[2]<r[1] and r[0] in U for r in X))
