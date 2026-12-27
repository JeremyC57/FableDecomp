"""inwhich.py ADDR...: every class table of Fable.exe that has the address in a slot"""
import sys,os
A=[int(x,16) for x in sys.argv[1:]]; sys.path.insert(0,os.environ['L']+'/v12/tb'); import slots as Z
for a in A:
    print('%08x'%a,'; '.join('%08x %s slot %d'%(t,k,i) for k,v in Z.cls.items() for o,t in v.items() for i,s in enumerate(Z.slots(t)) if s==a)[:400])
