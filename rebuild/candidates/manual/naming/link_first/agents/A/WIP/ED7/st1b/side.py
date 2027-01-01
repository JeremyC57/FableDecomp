"""side.py HEADOBJ NEWOBJ : every function with an address of both objects side by side against Fable.exe"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path[:0]=[os.environ['KEEP']+'/used',os.environ['L']+'/kit_C_STRONG_1/tool/sd']; from scan import *; import strong_doubles as SD
R={}
for k,p in enumerate(A):
    o=Ob(p); L_=SD.Obj(p).functions()
    for f in o.fn:
        for h in T.get(f,()): R.setdefault((h,f),['-','-'])[k]='%s %s %d'%(L_.get(f,'static'),compare(o,f,h)[0],len(o.code(f)[0]))
print('address\thead\tkit\tfunction')
for (h,f),(x,y) in sorted(R.items()): print('\t'.join((h,x,y,f[:110])))
