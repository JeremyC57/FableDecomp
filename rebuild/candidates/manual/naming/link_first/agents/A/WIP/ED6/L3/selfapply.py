"""selfapply.py : the kit's own-name lines (SELF_SYMBOLS.tsv of the built kit) into self_symbols.tsv of the tree in the current folder, as the landing does; pk_all.py needs the new name of 0x0051C110 to find its address"""
import os
p='rebuild/oracles/self_symbols.tsv'; k=os.environ['S']+'/codex_review/kits/C_ONE_LEFT3/SELF_SYMBOLS.tsv'; L=open(p,encoding='latin1',newline='').read().split('\n'); N={l.split('\t')[0]:l.rstrip('\r') for l in open(k,encoding='latin1').read().split('\n')[1:] if '\t' in l}; n=0
for i,l in enumerate(L):
    a=l.split('\t')[0]
    if a in N: L[i]=N.pop(a)+('\r' if l.endswith('\r') else ''); n+=1
open(p,'w',encoding='latin1',newline='').write('\n'.join(L)+''.join(v+'\n' for v in N.values())); print('own names of the kit in the table:',n,'changed,',len(N),'new')
