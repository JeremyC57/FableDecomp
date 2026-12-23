"""addhadd.py: takes the constructors that failed rows asked for (work/fix2, work/fn) into hadd.pkl and their header definitions into hextra.pkl, writes the overlay again"""
import pickle,os,glob,collections,re,edit,virt
V=virt.V()
S=os.environ['S']; W=S+'/wt_gen/'; R=S+'/research/RS2/work/'
h=pickle.load(open(R+'hadd.pkl','rb')); ix=pickle.load(open(R+'hidx.pkl','rb')); hx=set(map(tuple,pickle.load(open(R+'hextra.pkl','rb')))); hs=pickle.load(open(R+'hsites.pkl','rb'))
BIG=('CResource','CDefPointeeBase','CTCInventoryBase','CTCBase','CCreatureActionBase','CActionParam','CCharString','CBaseClassNonCopyable')
INCL=pickle.load(open(R+'incl.pkl','rb'))
for p in glob.glob(R+'fix2/*.pkl'):
    z=pickle.load(open(p,'rb'))
    if z['ok']: continue
    for k,v in (z.get('hadd') or {}).items():
        if k.split('::')[-1] in BIG: continue
        h[k]=set(h.get(k,()))|{x for x in v if 'const %s &)'%k not in x[2]}
have={(f,c) for f,l,c in hx}|{(f,c) for f,l,c in hs}
for k in h:
    if any(c==k for f,c in have): continue
    for f in ix.get(k.split('::')[-1],[]):
        if len(INCL.get(f,()))>400: continue
        t=open(W+'rebuild/include/'+f,errors='replace').read(); s=edit.strip(t)
        for m in re.finditer(r'\b(class|struct)\s+'+k.split('::')[-1]+r'\s*(:[^;{(]*)?\{',s):
            a,o,e=edit.find(t,k.split('::')[-1],s.count('\n',0,m.end()-1)+1)
            if '__vftable' in t[o:e] or (V.rec(k) or [[]])[0] and ':' not in re.sub('::','',s[a:o]): continue
            hx.add(('rebuild/include/'+f,s.count('\n',0,m.end()-1)+1,k)); print(k,f)
pickle.dump(h,open(R+'hadd.pkl','wb')); pickle.dump(sorted(hx),open(R+'hextra.pkl','wb'))
