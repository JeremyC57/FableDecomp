"""dis.py VA [VA..] : Fable.exe's function, calls with their names"""
import sys,os; V=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); from show import *
for v in V:
    print('##',v,nm(v)[:150])
    for p,m,t in side_exe(int(v,16)): print('  %x %s %s'%(p,m,t[:120]))
