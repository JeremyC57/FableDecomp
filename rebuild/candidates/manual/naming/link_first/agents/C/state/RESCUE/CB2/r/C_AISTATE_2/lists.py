# lists.py : HAND0.tsv, new_names.tsv, gthin.tsv rows, HOME_CHANGE of C_AISTATE_2
import re,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; R=L+'r/C_AISTATE_2/'
SS={l.split('\t')[0]:l.split('\t')[1] for l in open(S+'wt_cb2_g/rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')>1}
h=[];n=[]
for a in open(R+'in.txt').read().split():
    new=re.search(r'(?m)^// Leaf:\s*(\S+)',open(R+'e/%s.cpp'%a).read())[1]
    m=re.search(r'(?m)^// Leaf:\s*(\S+)',open(glob.glob(S+'wt_cb2_g/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin-1').read()); old=SS.get(a) or (m[1] if m else '')
    n.append('%s\t%s\n'%(a,new)); leaf=m[1] if m else ''
    if leaf!=new: h.append('%s\t%s\t%s\t%s\n'%(a,'' if old==new else old,new,a))
open(R+'HAND0.tsv','w').write(''.join(h)); open(R+'new_names.tsv','w').write(''.join(n)); print(''.join(h))
W='default constructor, compiler-generated in Ego_r.pdb and FableWin.pdb (class records); '
R1=W+'the class has an Alloc factory, so it is implicit by rule R1 (home_change.py MAY list)'
B=W[:-2]+', so the class declares none (home_change.py MAY list)'
x=['address\tfrom\tto\trule\n']
for a in '008fe65c 00901a18 00902873 009030b9 0090143e 00902b74 008ffad0 00901310 008ff98e 008ff9c0 009019ea 0090233c 00902c55'.split(): x.append('%s\tNODUPLICATES\tANY\t%s\n'%(a,R1))
HAVE='008ff247 008ff94e 008ff98e 008ff9c0 009019aa 009019ea 0090233c 00902b74 00902c55'.split()   # pick-any at HEAD already (E2_HOME_4): no line
for a in '008fe616 009009ea 008ff247 008ff94e 009019aa'.split(): x.append('%s\tNODUPLICATES\tANY\t%s\n'%(a,B))
x.append('008fe477\tNODUPLICATES\tANY\tdestructor, compiler-generated in Ego_r.pdb and FableWin.pdb (class records), implicit in the class (home_change.py MAY list)\n')
for a in '00901596 00901635 00927be0'.split(): x.append('%s\tNODUPLICATES\tANY\tdestructor, compiler-generated in Ego_r.pdb and FableWin.pdb (class records), implicit in the class (home_change.py MAY list)\n'%a)
x=x[:1]+[l for l in x[1:] if l[:8] not in HAVE]; os.makedirs(L+'extra/C_AISTATE_2',exist_ok=True); open(L+'extra/C_AISTATE_2/HOME_CHANGE.tsv','w').write(x[0]+''.join(sorted(x[1:])))
