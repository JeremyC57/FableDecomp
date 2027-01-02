"""plan.py : for each row with a plain helper that nothing uses: the kind of the row's own function, whether the helper's name is in another object too, and the landed files of the same PDB object that hold the row's
function without a helper of their own -> plan.tsv"""
import os,pickle,collections,re; W=os.environ['W'].rstrip('/')+'/'; O=os.environ['L']+'/helpers/'; D,cat,S1=pickle.load(open(O+'d.pkl','rb')); S=[l.rstrip('\n').split('\t') for l in open(O+'sorted.tsv')]
names={}; 
for l in open(O+'helpers.tsv'): a,n,*_=l.split('\t'); names.setdefault(a,[]).append(n)
U=[(a,f,d) for a,f,k,u,d in S if k=='plain, used by nothing']; rows={a for a,_,_ in U}; allh=set(names)
ob=collections.defaultdict(set)
for f in ('fablewin_obj_functions.tsv','egor_obj_functions.tsv'):
    for l in open(W+'ghidra_out/'+f,encoding='latin1'):
        q=l.rstrip('\r\n').split('\t')
        if len(q)>6: ob[q[6]].add(f[0]+':'+q[0].split('\\')[-1].lower())
by=collections.defaultdict(list)
for a,d in D.items():
    for n in d: by[n].append(a)
dup=collections.Counter(n for a in rows for n in names[a]); print('helpers',len(U),'rows',len(rows),'| helper names in more than one object',sum(v>1 for v in dup.values()),'covering',sum(v for v in dup.values() if v>1),'objects')
def kind(n):
    for p,k in ((r'\?\?_G','deleting destructor'),(r'\?\?_E','vector deleting destructor'),(r'\?\?1','destructor'),(r'\?\?0','constructor'),(r'\?\?\$|.*\?\$','template member or function'),(r'\?\?4','assignment')):
        if re.match(p,n): return k
    return 'other'
K=collections.Counter(); T=collections.Counter(); out=[]; notown=[]
for a in sorted(rows):
    me=S1.get(a,''); k=kind(me) if me else 'no table line'
    if me and me not in D[a]: notown.append(a)
    c=[b for b in by.get(me,()) if b!=a and b not in allh] if me else []
    mo=ob.get(me,set()); same=[b for b in c if mo&ob.get(S1.get(b,''),set())]; h='same object' if same else 'landed elsewhere' if c else 'nowhere else'
    K[k]+=1; T[(k,h)]+=1; out.append('\t'.join((a,me,k,h,','.join(same[:6]) or ','.join(c[:6]),';'.join(names[a]))))
open(O+'plan.tsv','w').write('\n'.join(out)+'\n'); print('own name not in the object:',len(notown),notown[:20])
for k,v in K.most_common(): print('%4d %-30s'%(v,k),{h:T[(k,h)] for h in('same object','landed elsewhere','nowhere else') if T[(k,h)]})
print(collections.Counter(x.split('\t')[3] for x in out))
# rows of the whole tree whose own name is not in their object
bad=[a for a in D if S1.get(a) and S1[a] not in D[a]]; print('whole tree: rows with a table line whose name their object does not define',len(bad),bad[:12])
