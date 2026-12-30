"""gent.py: writes the tests of C_NSOUND_3: tst.py (first seven), gent3.py, gent4.py; each links the object of its row"""
import sys,os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import tst,gent3,gent4,gent5
T,D=tst.T,tst.D
for r,x in T.items(): open('SCRATCH/lanes/CD2/n3/x15/new/'+r+'.cpp','w').write(x)
print(len(T),'tests')
