"""users.py ADDR.. : census pairs of HEAD: landed rows whose object refers to one of the addresses, with the name they bind"""
import sys,os,glob,pickle
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2'; f=sorted(glob.glob(L+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1]; P=pickle.load(open(f,'rb'))[0]
A={a.lower() for a in sys.argv[1:]}; print('#',os.path.basename(f),'self:',{a:P.get(a+'#self') for a in A if P.get(a+'#self')})
for k,v in sorted(P.items()):
    if '#' in k: continue
    for s,t in v:
        if t in A: print(t,k,s)
