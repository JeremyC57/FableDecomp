"""cmp.py OBJ.. : every addressed function of the objects against Fable.exe"""
import sys,os; AR=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path[:0]=[os.environ['KEEP']+'/used',os.environ['L']+'/kit_C_STRONG_1/tool/sd']; from scan import *; import strong_doubles as SD
for p in AR:
    o=Ob(p); K=SD.Obj(p).functions(); print('##',os.path.basename(p))
    for f in o.fn:
        for h in sorted(T.get(f,())) or ['-']:
            r=compare(o,f,h) if h!='-' else ('no address',''); print('  %-9s %-8s %-10s %4d %s %s'%(K.get(f,'static'),h,r[0],len(o.code(f)[0]),f[:95],r[1][:260]))
