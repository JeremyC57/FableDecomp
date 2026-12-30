import sys
from genh import *
import genh
def load(*f):
    for x in f: exec(open(B+x+'.py').read(),genh.__dict__)
if __name__=='__main__':
    import glob,os
    load(*sorted(os.path.basename(f)[:-3] for f in glob.glob(B+'gen[A-Z].py')))
    for r in sys.argv[1:] or genh.T:
        if r in genh.T: open(B+f'tests/{r}.cpp','w').write(genh.T[r])
        else: print('no test for',r)
