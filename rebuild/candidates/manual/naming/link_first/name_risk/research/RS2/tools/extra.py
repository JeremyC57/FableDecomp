"""extra.py: base classes without a complete shared definition: which definition the landed rows see; adds them to work/hextra.pkl and makes the overlay again"""
import pickle,os,collections,sites,ct,sys
S=os.environ['S']; W=S+'/wt_gen/'; R=S+'/research/RS2/work/'
rc=pickle.load(open(R+'recipes.pkl','rb')); inc=pickle.load(open(R+'incl.pkl','rb')); ex=set()
if os.path.exists(R+'hextra.pkl'): ex=set(pickle.load(open(R+'hextra.pkl','rb')))
for B,(l,h) in rc.items():
    if l or not isinstance(h,list): continue
    c=collections.Counter()
    for f in h:
        if '_quarantine' in f or 'candidates' in f: continue
        for a in sorted(inc.get(f,()))[:25]:
            D=sites.defs(sites.pp(a))
            if B in D and D[B]['file']!='<stdin>': c[(D[B]['file'].replace(W,''),D[B]['line'],B)]+=1
    print(B,dict(c)); ex|=set(c)
pickle.dump(sorted(ex),open(R+'hextra.pkl','wb'))
