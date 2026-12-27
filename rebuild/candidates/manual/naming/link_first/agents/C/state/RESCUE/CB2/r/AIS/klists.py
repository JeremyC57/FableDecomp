# lists.py : HAND0.tsv, new_names.tsv, gthin.tsv rows, HOME_CHANGE KIT (R1 kits: classes.tsv holds ctor row, Alloc row, slot-0 row, table, state, class)
import re,glob,os,sys
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB2/'; K=sys.argv[1]; R=L+'r/'+K+'/'
SS={l.split('\t')[0]:l.split('\t')[1] for l in open(S+'wt_cb2_g/rebuild/oracles/self_symbols.tsv',errors='replace') if l.count('\t')>1}
h=[];n=[]
for a in open(R+'in.txt').read().split():
    new=re.search(r'(?m)^// Leaf:\s*(\S+)',open(R+'e/%s.cpp'%a).read())[1]
    m=re.search(r'(?m)^// Leaf:\s*(\S+)',open(glob.glob(S+'wt_cb2_g/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin-1').read()); old=SS.get(a) or (m[1] if m else '')
    n.append('%s\t%s\n'%(a,new)); leaf=m[1] if m else ''
    if leaf!=new: h.append('%s\t%s\t%s\t%s\n'%(a,'' if old==new else old,new,a))
open(R+'HAND0.tsv','w').write(''.join(h)); open(R+'new_names.tsv','w').write(''.join(n)); print(''.join(h))
C=[l.rstrip('\n').split('\t') for l in open(R+'classes.tsv')]
x=['address\tfrom\tto\trule\n']+['%s\tNODUPLICATES\tANY\tdefault constructor, compiler-generated in Ego_r.pdb and FableWin.pdb (class records); the class has an Alloc factory, so it is implicit by rule R1 (home_change.py MAY list)\n'%c[0] for c in sorted(C)]
os.makedirs(L+'extra/'+K,exist_ok=True); open(L+'extra/'+K+'/HOME_CHANGE.tsv','w').write(''.join(x))
