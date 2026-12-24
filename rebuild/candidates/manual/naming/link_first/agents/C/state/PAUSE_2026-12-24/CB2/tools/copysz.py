"""copysz.py OBJ REGEX : functions of an object with their size"""
import sys,os,re
L=os.environ['L']; exec(open(L+'/ba/c.py').read().split("X=fn(")[0])
for k,v in fn(sys.argv[1]).items():
    if re.search(sys.argv[2],k): print('   ',k[:90],len(v[0]))
