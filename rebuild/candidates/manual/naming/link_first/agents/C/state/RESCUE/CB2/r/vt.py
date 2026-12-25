# vt.py ADDR N : class table of Fable.exe with landed names
import os,sys,re,struct,collections,pickle,glob
S='/tmp/claude-0/s/912842151751/scratchpad'
src=open(S+'/lanes/CB2/tools/tabcmp.py').read(); exec(src[src.index('d=open('):src.index("T0=")])
import pickle; home,own=pickle.load(open(S+'/lanes/CB2/tabcmp.pkl','rb'))
a,n=int(sys.argv[1],16),int(sys.argv[2])
for i in range(n): v=rd(a+4*i); print(i,'%08x'%v,str(own.get(v))[:110])
