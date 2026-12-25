"""callers.py KITDIR ADDR... : who calls ADDR (census), by which name; row's plan evidence"""
import pickle,glob,sys,os,csv
KD=sys.argv[1]; P,m=pickle.load(open(sorted(glob.glob(os.environ['L']+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb')); csv.field_size_limit(10**8)
for h in sys.argv[2:]:
    print('==',h,'HEAD:',(P.get(h+'#self') or '')[:150]); c={}
    for k,v in P.items():
        if not k.endswith('#self'):
            for q in v:
                if q[1]==h: c.setdefault(q[0],[]).append(k+'='+(P.get(k+'#self') or '')[:90])
    for n,v in c.items(): print('   ',n[:160],'<-',len(v),v[:3])
