# fin.py : compile e/*.cpp of the kit; own function against HEAD's object by its catalog address (homes list), every other copy against its home (homes.py)
import sys,os,subprocess
sys.argv=['x','']; sys.path.insert(0,os.environ['L']+'/r/C_ANIMENTRY_1'); import tri
from concurrent.futures import ThreadPoolExecutor
A=tri.A
def one(a): return a,tri.cc(A+'e/%s.cpp'%a,A+'e/%s.obj'%a,a)
with ThreadPoolExecutor(2) as ex:
    for a,e in ex.map(one,open(A+'in_all.txt').read().split()):
        if e: print(a,'ERROR',e)
print('done')
