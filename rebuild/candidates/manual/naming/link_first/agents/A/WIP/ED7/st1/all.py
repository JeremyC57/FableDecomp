"""all.py OBJ.. : every function of the stage objects that has an address, compared with Fable.exe"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
for a in A:
    o=Ob(os.environ['L']+'/kit_C_STRONG_1/st/on/%s.obj'%a); print(a,[(f[:40],h,compare(o,f,h)) for f in o.fn for h in T.get(f,()) if compare(o,f,h)[0]!='equal'] or 'all equal',len(o.fn),[h for f in o.fn for h in T.get(f,())])
