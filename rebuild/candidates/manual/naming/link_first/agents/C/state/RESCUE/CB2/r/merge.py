# merge.py KIT : the newest block of each row of tryN.out -> try.out
import sys,re,glob,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/'%sys.argv[1]; D={}
for f in sorted(glob.glob(R+'try[0-9]*.out'),key=lambda x:int(re.search(r'try(\d+)',x)[1])):
    a=None
    for l in open(f,errors='replace'):
        m=re.match(r'([0-9a-f]{8}) ',l)
        if m: a=m[1]; D[a]=[]
        elif l.startswith('T_DONE'): a=None
        if a: D[a].append(l)
ks=open(R+'in.txt').read().split()
open(R+'try.out','w').write(''.join(''.join(D.get(a,[a+' MISSING\n'])) for a in ks)+'T_DONE\n')
print(len(ks),'not equal:',[a for a in ks if ' EQUAL' not in ''.join(D.get(a,['x'])[:1])])
