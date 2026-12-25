import pickle,glob,os,re,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
x=pickle.load(open(sorted(glob.glob(L+'r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb')); print(type(x),[type(y) for y in x][:3]); P=x[0]
