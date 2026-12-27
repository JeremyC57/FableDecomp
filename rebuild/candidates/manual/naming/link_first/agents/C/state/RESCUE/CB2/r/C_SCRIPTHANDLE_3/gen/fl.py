# fl.py FLAGS.. : each text of var/ again for each flag word (first line of the text)
import sys,glob,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/var/'
for p in glob.glob(R+'*.cpp'):
    t=open(p).read().split('\n',1)
    for f in sys.argv[1:]: open(p[:-4]+'_'+f+'.cpp','w').write(t[0].rstrip()+' '+' '.join('/d2inl'+x for x in f.split(','))+'\n'+t[1])
    os.remove(p)
