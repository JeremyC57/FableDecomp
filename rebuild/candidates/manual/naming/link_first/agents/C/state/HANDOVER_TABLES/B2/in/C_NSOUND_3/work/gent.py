"""gent.py: writes the tests of C_NSOUND_3: tst.py (first seven), gent3.py, gent4.py; each links the object of its row"""
import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import tst,gent3,gent4,gent5
T,D=tst.T,tst.D
for r in ('00c355e0','00c35510'): T.pop(r,None)   # both are in C_NSOUND_2 now
_f='static void Fill() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; }'
for r,x in T.items():
    if _f in x: T[r]=x.replace(_f,'static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*Fill)() = FillStack;')
for r,x in T.items(): open(D+r+'.cpp','w').write(x)
print(len(T),'tests')
