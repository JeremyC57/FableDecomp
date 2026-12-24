# expdesc.py KITDIR : EXPECTED_MOVES.tsv: an address for which the kit itself adds a descriptive_names line ends as agree_descriptive (respell_batch.py predicts agree_std for an STL name and does not look at DESCRIPTIVE.tsv)
import sys
X=sys.argv[1]; D={l.split('\t')[1] for l in open(X+'/DESCRIPTIVE.tsv') if l.startswith('add\t')}; o=[];n=0
for l in open(X+'/EXPECTED_MOVES.tsv'):
    r=l.rstrip('\n').split('\t')
    if r[0] in D and len(r)>2 and r[2] in('agree_std','agree_unverified'): r[2]='agree_descriptive'; n+=1
    o.append('\t'.join(r)+'\n')
open(X+'/EXPECTED_MOVES.tsv','w').writelines(o); print('expected moves to agree_descriptive:',n)
