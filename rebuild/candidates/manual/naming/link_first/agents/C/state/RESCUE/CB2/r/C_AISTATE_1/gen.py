import re,sys,glob,os
sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/AIS/'); import genthin as T
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; R=L+'r/C_AISTATE_1/'
hand=[];nn=[]
for a in open(L+'tmp/Arows.txt').read().split():
    T.thin('C_AISTATE_1',a); p=R+'e/%s.cpp'%a; X=open(p).read().split('\n'); out=[]; skip=False; name=[x for x in X if x.startswith('// Leaf:')][0].split()[-1]
    for x in X:
        if re.match(r'// NF47[12] ',x): skip=True; continue
        if skip and x.startswith('//   '): continue
        skip=False
        if x.startswith('// Layout:') and 'none is modelled' in x: continue
        if a=='008fdb55' and x.startswith('// CAIStateGroup_CleanHouse::'): x=x.replace('base CInterestingToVillagersDef()','base CAIStateGroup_Clean()')
        out.append(x)
    open(p,'w').write('\n'.join(out))
    old=open(glob.glob(S+'wt_cb2_g/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin-1').read(); m=re.search(r'^// Leaf:\s*(\S+)',old,re.M); o=m[1] if m else ''
    nn.append((a,name))
    if o!=name: hand.append((a,o,name,a))
open(R+'new_names.tsv','w').write(''.join('%s\t%s\n'%x for x in nn)); open(R+'HAND0.tsv','w').write(''.join('\t'.join(x)+'\n' for x in hand)); print('rows',len(nn),'other leaf at HEAD',len(hand),hand[:4])
