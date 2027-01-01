"""dis.py ADDR.. | ROW:namepart : plain listing of a Fable.exe function, or of a function in today's object of a row"""
import sys,os; PA=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); import show; from show import *
for a in PA:
    if ':' in a:
        r,q=a.split(':',1); o=Ob(L7+'w/used/obj/%s.obj'%r)
        names=list(o.fn)
        for n in names:
            if q in n: print('##',r,n[:150]); [print('  %x %s %s'%x) for x in side_obj(o,n)]
    else: print('##',a,nm(a)); [print('  %x %s %s'%x) for x in side_exe(int(a,16))]
