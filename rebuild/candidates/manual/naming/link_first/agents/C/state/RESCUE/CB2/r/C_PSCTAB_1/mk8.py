import re,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_PSCTAB_1/'
rows=sorted(os.path.basename(f)[:-4] for f in glob.glob(R+'e/*.cpp')); open(R+'in.txt','w').write('\n'.join(rows)+'\n')
old={}
for l in open(S+'wt_coord/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t'); old[q[0]]=q[1]
h=[];n=[]
for a in rows:
    leaf=re.search(r'^// Leaf:\s*(\S.*)$',open(R+'e/%s.cpp'%a).read(),re.M).group(1).strip(); o=old.get(a)
    if o==leaf: continue
    if o is None: print('no self line, leaf',a,leaf); continue
    h.append('%s\t%s\t%s\t%s\n'%(a,o,leaf,a)); n.append('%s\t%s\n'%(a,leaf))
open(R+'HAND0.tsv','w').write(''.join(h)); open(R+'new_names.tsv','w').write(''.join(n)); print(len(rows),len(h)); print(''.join(h))
