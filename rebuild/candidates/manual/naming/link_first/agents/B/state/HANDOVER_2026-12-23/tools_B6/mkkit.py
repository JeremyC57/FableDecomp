"""mkkit.py LINES.tsv SRCDIR kNN [ADDR,..]: start a kit folder from a researcher's lines table (row kind address old new note): thin/, tests/ (texts that changed), HAND.tsv, KIT.tsv, CATEDITS.tsv (flags that appear)"""
import sys,os,shutil
P='LANEROOT/p9_b6/'; lt,sd,k=sys.argv[1:4]; K=P+k+'/'; L=[l.split('\t') for l in open(lt,encoding='utf-8').read().split('\n')[1:] if l]
for d in ('thin','tests','src0','hdr'): os.makedirs(K+d,exist_ok=True)
S={l.split('\t')[0]:l.split('\t')[1] for l in open(P+'wt3/rebuild/oracles/self_symbols.tsv',encoding='utf-8') if '\t' in l}
H=[];C=[]
for q in L:
    r,kd,a,o,n=q[:5]
    if kd=='source': shutil.copy2(f'{sd}/{r}.cpp' if not n.startswith('/') else n,K+f'thin/{r}.cpp')
    elif kd=='test' and n!='unchanged': shutil.copy2(n,K+f'tests/{r}_test.cpp')
    elif kd in('self','call'):
        if o=='(no line)': o=S.get(r) or n
        H.append((r,o,n,a))
    elif kd=='flags': print('flags',r,o,'->',n); (C.append(f'{r}\tCompilerFlags\t-\t/O2 /Oy /W3 {n}') if n.startswith('/G') and o=='(default)' else None)
    elif kd not in('move','source','test'): print(kd,q)
open(K+'HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(h)+'\n' for h in H))
o=[f'{t}\tB6\t{x}\t{x}\thand_port\t{b}\t{r}\t' for r,a,b,t in H if a!=b for x in ['self' if r==t else 'binder']]
open(K+'KIT.tsv','w').write(open(P+'k78/KIT.tsv').readline()+'\n'.join(sorted(o))+'\n')
if C: open(K+'CATEDITS.tsv','w').write('\n'.join(C)+'\n'); open(K+'CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\tevidence\n'+''.join(c+'\tREADME\n' for c in C))
for r,a,b,t in H: print(r,t,'SAME' if a==b else a[:80],'->',b[:130])
