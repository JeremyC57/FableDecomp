import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
for p in A:
    o=Ob(p); print(p[-30:]); 
    for a in ('00c92ca0','00c92e20','00c92f10','00c93080','00c93e30'):
        f=LEAF.get(a); print('  ',a,f,compare(o,f,a) if f in o.fn else 'not under that name: '+' '.join(x for x in o.fn if x.split('@')[0]==(f or '').split('@')[0]))
