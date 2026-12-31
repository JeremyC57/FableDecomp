# names1, 29 Dec: the hand-made tables of the kit (no tool reads TABLE_ADD.tsv): delete lines into TABLE_CHANGES.tsv, reasons behind RESIDUAL_OK.tsv, measured moves into EXPECTED_MOVES.tsv, measurements into logs/
python3 - $S/swarm/names1/in/C_ONE_03 $KITS/$N <<'P'
import os,sys,shutil,glob
I,O=sys.argv[1]+'/',sys.argv[2]+'/'
p=O+'TABLE_CHANGES.tsv'; L=open(p).read().splitlines(); have={tuple(x.split('\t')[:3]) for x in L}; n=0
for x in open(I+'TABLE_ADD.tsv').read().splitlines():
    q=x.split('\t')
    if q[0]=='delete' and tuple(q[:3]) not in have: L.append(x); n+=1
open(p,'w').write('\n'.join(L)+'\n'); print('TABLE_ADD lines put in',n)
p=O+'RESIDUAL_OK.tsv'; t=open(p).read() if os.path.exists(p) else 'symbol\treason\n'; h={x.split('\t')[0] for x in t.splitlines()}; m=0
for x in (open(I+'RESIDUAL_ADD.txt').read() if os.path.exists(I+'RESIDUAL_ADD.txt') else '').splitlines():
    if x.split('\t')[0] not in h: t=t.rstrip('\n')+'\n'+x+'\n'; m+=1
open(p,'w').write(t); print('RESIDUAL_ADD lines put in',m)
p=O+'EXPECTED_MOVES.tsv'; r=open(p).read().splitlines()[1:] if os.path.exists(p) else []; e={x.split('\t')[0]:x for x in r}; a={x.split('\t')[0]:x for x in open(I+'EXPECTED_ADD.tsv').read().splitlines()[1:]}
print('EXPECTED: by the packer',len(e),'by hand',len(a),'differ',[k for k in e if k in a and e[k]!=a[k]]); e.update(a); open(p,'w').write('address\tfrom\tto\n'+''.join(e[k]+'\n' for k in sorted(e)))
os.makedirs(O+'logs',exist_ok=True)
for f in('COPY_ROWS.tsv','COPY_NOHOME.tsv'): shutil.copyfile(I+'logs/'+f,O+'logs/'+f)
P
