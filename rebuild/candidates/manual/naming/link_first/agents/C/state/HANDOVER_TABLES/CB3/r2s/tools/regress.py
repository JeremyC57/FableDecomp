"""regress.py: includers without an own edit: a class table that is right at the fixed commit and wrong with the changed headers"""
import pickle,glob,os,clp
T=clp.DB['tables']; n=0; bad=[]; left={}
for f in glob.glob(clp.R+'inc/*.pkl'):
    a=os.path.basename(f)[:8]; z=pickle.load(open(f,'rb'))
    for t,v in z['tabs'].items():
        n+=1
        if v.startswith('right'): continue
        o=T.get(t,{'verdict':{}})['verdict'].get(a); (bad.append((a,t,v[:120])) if o and o[0]=='right' else left.setdefault(a,[]).append((t,v[:100],o and o[0])))
print('tables seen',n,'made wrong',len(bad)); print(*bad,sep='\n'); print('wrong before and after',len(left)); print(*list(left.items())[:25],sep='\n')
